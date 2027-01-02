#include "DMG/DMG.hpp"

#include <ranges>

#include "Precompiled.hpp"

#include "CPU/CPU.hpp"
#include "DMG/Utils/DMGError.hpp"
#include "PPU/PPU.hpp"
#include "DMG/Utils/Logger.hpp"
#include "MemoryBus/StandardBus.hpp"
#include "MemoryBus/TestBus.hpp"
#include "Miscellaneous/Cartridge.hpp"
#include "Miscellaneous/Timer.hpp"
#include "Miscellaneous/SerialPort.hpp"
#include "Miscellaneous/Joypad.hpp"
#include "Miscellaneous/DMAController.hpp"
#include "StateLoader/StateLoader.hpp"
#include "../include/DMG/Utils/Paths.hpp"
#include "APU/APU.hpp"

namespace dmg
{
    DMG::DMG(const InitState init_state)
        : m_init_state(init_state)
    {
        if (init_state == InitState::STANDARD)
        {
            m_cartridge = std::make_unique<Cartridge>(m_logger);
            m_apu = std::make_unique<APU>();
            m_interrupt_controller = std::make_unique<InterruptController>();
            m_timer = std::make_unique<Timer>(m_logger, *m_interrupt_controller, [&]{m_apu->TickDIV();});
            m_serial_port = std::make_unique<SerialPort>(*m_interrupt_controller);
            m_joypad = std::make_unique<Joypad>(*m_interrupt_controller);
            m_dma_controller = std::make_unique<DMAController>(m_logger);
            m_ppu = std::make_unique<PPU>(m_logger, *m_interrupt_controller, *m_dma_controller);
            m_bus = std::make_shared<StandardBus>(
                m_logger,
                *m_cartridge,
                *m_interrupt_controller,
                *m_timer,
                *m_serial_port,
                *m_joypad,
                *m_ppu,
                *m_dma_controller,
                *m_apu
                );
            m_dma_controller->Initialize(m_bus);
            m_cpu = std::make_unique<CPU>(m_logger, *m_bus, *m_interrupt_controller, [this]{UpdateSystem();});

            m_state_loader = std::make_unique<StateLoader>(*this, *m_cartridge, *m_dma_controller);
        }
        else if (init_state == InitState::TEST)
        {
            m_interrupt_controller = std::make_unique<InterruptController>();
            m_bus = std::make_unique<TestBus>();
            m_cpu = std::make_unique<CPU>(m_logger, *m_bus, *m_interrupt_controller, [this]{UpdateSystem();});
        }

        SetState(PlayState::IDLE);

        m_logger.Info("Game Boy was initialized.");
    }

    DMG::~DMG() = default;

    void DMG::LoadROM(const std::filesystem::path& path)
    {
        if (m_cartridge)
        {
            m_cartridge->Load(path);
            LoadGameSave();

            DMG_TRACE(m_logger, "DMG::LoadROM({})", path.string());
        }
        else
            m_logger.Error("Trying to load ROM when cartridge is not existed.");
    }

    void DMG::LoadBootrom(const std::filesystem::path& path)
    {
        if (m_cartridge)
        {
            m_cartridge->LoadBootrom(path);
            m_cpu->StartFromBootrom();

            DMG_TRACE(m_logger, "DMG::LoadBootrom({})", path.string());
        }
        else
        {
            throw DMGError{"Trying to load Bootrom when cartridge is not existed."};
        }
    }

    static std::ofstream sout {"sout.txt"};
    void DMG::Update()
    {
        m_cycles_counter = 0;
        if (m_play_state == PlayState::PLAY)
        {
            while (m_cycles < globals::T_CYCLES_PER_FRAME)
            {
                StepInstruction();
                m_cycles_counter += m_cpu->GetCycles();
            }
            m_cycles -= globals::T_CYCLES_PER_FRAME;
        }
        else if (m_play_state == PlayState::PAUSE)
        {
            if (m_cycles >= globals::T_CYCLES_PER_FRAME)
            {
                m_cycles -= globals::T_CYCLES_PER_FRAME;
            }
        }

        sout << m_cycles_counter << "\n";
    }

    double DMG::GetFrameRate() const
    {
        if (m_cycles_counter == 0)
            return static_cast<double>(globals::T_CYCLES_PER_SECOND) / globals::T_CYCLES_LCD_REFRESH_RATE;
        return static_cast<double>(globals::T_CYCLES_PER_SECOND) / m_cycles_counter;
    }

    void DMG::Reset()
    {
        SaveGame();

        m_cycles = 0;

        if (m_cpu) m_cpu->Reset();
        if (m_ppu) m_ppu->Reset();
        if (m_timer) m_timer->Reset();
        if (m_serial_port) m_serial_port->Reset();
        if (m_apu) m_apu->Reset();
        if (m_joypad) m_joypad->Reset();
        if (m_interrupt_controller) m_interrupt_controller->Reset();
        if (m_dma_controller) m_dma_controller->Reset();
        if (m_cartridge) m_cartridge->Reset();
        if (m_bus) m_bus->Reset();

        SetState(PlayState::IDLE);

        DMG_TRACE(m_logger, "DMG::Reset()");
    }

    void DMG::UpdateSystem()
    {
        if (m_timer) m_timer->Update();
        if (m_serial_port) m_serial_port->Update();
        if (m_ppu) m_ppu->Update();
        if (m_dma_controller) m_dma_controller->Update();
        if (m_apu) m_apu->Update();
    }

    void DMG::StepInstruction()
    {
        m_cpu->ResetCycles();

        if (m_cpu->IsStopped())
        {
            m_cpu->Idle();
            m_cycles += m_cpu->GetCycles();
            return;
        }

        if (m_cpu->IsHalted() && m_interrupt_controller->IsInterruptPending())
        {
            m_cpu->UnHalt();
        }

        if (m_cpu->HandleInterrupts())
        {

        }
        else if (m_cpu->IsHalted())
        {
            m_cpu->Idle();
        }
        else
        {
            m_cpu->Step();
        }

        m_cycles += m_cpu->GetCycles();
    }

    void DMG::StepFrame()
    {
        while (m_cycles < globals::T_CYCLES_PER_FRAME)
        {
            StepInstruction();
        }
    }

    void DMG::StepCycles(const uint32_t target_cycles)
    {
        uint32_t current_cycles = 0;
        while (current_cycles < target_cycles)
        {
            m_cpu->ResetCycles();

            if (m_cpu->IsStopped() || m_cpu->IsHalted())
            {
                m_cpu->Idle();
                current_cycles += m_cpu->GetCycles();
                continue;
            }

            m_cpu->Step();
            current_cycles += m_cpu->GetCycles();
        }
    }

    void DMG::KeyPressed(const JoypadButton button)
    {
        if (m_joypad)
            m_joypad->KeyPressed(button);
    }

    void DMG::KeyReleased(const JoypadButton button)
    {
        if (m_joypad)
            m_joypad->KeyReleased(button);
    }

    void DMG::SetState(const PlayState state)
    {
        m_play_state = state;

        // Do actions when entering certain states
        switch (m_play_state)
        {
        case PlayState::NONE:
        case PlayState::IDLE:
        case PlayState::PLAY:
        case PlayState::PAUSE:
        default:
            break;
        }
    }

    void DMG::SetAudioMixer(const std::shared_ptr<Mixer>& mixer)
    {
        if (m_apu)
            m_apu->SetMixer(mixer);
        else
            throw DMGError{"Trying to set audio mixer without APU."};
    }

    std::vector<std::pair<float, float>> DMG::PopAudioSamples(unsigned int count)
    {
        if (m_apu)
            return m_apu->PopAudioSamples(count);
        throw DMGError{"Trying to get audio samples without APU."};
    }

    void DMG::EnableCSoundChannel(const uint8_t mask)
    {
        if (m_apu)
            m_apu->EnableChannel(mask);
        else
            throw DMGError{"Trying to enable a sound channel without APU."};
    }

    void DMG::LoadState(const std::filesystem::path& state_path)
    {
        if (m_state_loader)
        {
            m_state_loader->LoadState(state_path);
            DMG_TRACE(m_logger, "DMG::LoadState()");
        }
        else
            throw DMGError{"Trying to load state without a state loader."};
    }

    void DMG::SaveState(const std::filesystem::path& folder_path)
    {
        if (m_state_loader && m_play_state != PlayState::IDLE)
        {
            const std::filesystem::path path = folder_path / GetCurrentGameFormatedIdentificator(m_cartridge->GetGameName(), m_cartridge->GetChecksum(), ".sna");

            m_state_loader->SaveState(path);
        }

        DMG_TRACE(m_logger, "DMG::SaveState()");
    }

    void DMG::SaveStateFast() const
    {
        if (m_state_loader)
        {
            if (m_play_state == PlayState::IDLE)
            {
                return;
            }

            const std::filesystem::path path = get_states_path(GetCurrentGameFormatedIdentificator(m_cartridge->GetGameName(), m_cartridge->GetChecksum(), ".sna"));

            m_state_loader->SaveState(path);

            DMG_TRACE(m_logger, "DMG::SaveStateFast()");
        }
        else
            throw DMGError{"Trying to save a state without a state loader."};
    }

    void DMG::LoadGameSave()
    {
        if (m_state_loader)
        {
            const std::filesystem::path path = get_saves_path(GetCurrentGameFormatedIdentificator(m_cartridge->GetGameName(), m_cartridge->GetChecksum(), ".sav"));

            if (!std::filesystem::exists(path))
            {
                return;
            }

            m_state_loader->LoadGameSave(path);

            DMG_TRACE(m_logger, "DMG::LoadGameSave()");
        }
        else
            throw DMGError{"Trying to load game save without a state loader."};
    }

    void DMG::SaveGame() const
    {
        if (m_state_loader && m_play_state != PlayState::IDLE)
        {
            const std::filesystem::path path = get_saves_path(GetCurrentGameFormatedIdentificator(m_cartridge->GetGameName(), m_cartridge->GetChecksum(), ".sav"));

            m_state_loader->SaveGame(path);
        }

        DMG_TRACE(m_logger, "DMG::SaveGame()");
    }

    const globals::FrameBuffer& DMG::GetFrameBuffer() const
    {
        if (m_ppu)
            return m_ppu->GetFrameBuffer();

        throw DMGError{"Trying to get Frame Buffer without an existing PPU."};
    }

    globals::PPUDataBuffer DMG::GetTileDataBuffer() const
    {
        if (m_ppu)
            return std::move(m_ppu->GetTileDataBuffer());

        throw DMGError{"Trying to get Tile Data Buffer without an existing PPU."};
    }

    globals::PPUDataBuffer DMG::GetBGTilemapBuffer() const
    {
        if (m_ppu)
            return std::move(m_ppu->GetBGTilemapBuffer());

        throw DMGError{"Trying to get Background Tilemap Buffer without an existing PPU."};
    }

    globals::PPUDataBuffer DMG::GetWindowTilemapBuffer() const
    {
        if (m_ppu)
            return std::move(m_ppu->GetWindowTilemapBuffer());

        throw DMGError{"Trying to get Window Tilemap Buffer without an existing PPU."};
    }

    void DMG::SetRegisters(const CPUInfo& register_info) const
    {
        m_cpu->SetRegisters(register_info);
    }

    DMGInfo DMG::GetDMGInfo() const
    {
        return DMGInfo
        {
            .cpu_info                  = m_cpu->GetCPUInfo(),
            .interrupt_controller_info = m_interrupt_controller->GetInterruptControllerInfo(),

            .timer_info                = m_timer       ? m_timer->GetTimerInfo()            : std::optional<TimerInfo>{},
            .joypad_info               = m_joypad      ? m_joypad->GetJoypadInfo()          : std::optional<JoypadInfo>{},
            .serial_port_info          = m_serial_port ? m_serial_port->GetSerialPortInfo() : std::optional<SerialPortInfo>{},
            .ppu_info                  = m_ppu         ? m_ppu->GetPPUInfo()                : std::optional<PPUInfo>{},
            .cartridge_info            = m_cartridge   ? m_cartridge->GetCartridgeInfo()    : std::optional<CartridgeInfo>{},
            .apu_info                  = m_apu         ? m_apu->GetAPUInfo()                : std::optional<APUInfo>{}
        };
    }

    CPUInfo DMG::GetCPUInfo() const
    {
        return m_cpu->GetCPUInfo();
    }

    void DMG::SetLoggerSink(const std::shared_ptr<Sink>& sink)
    {
        m_logger.SetSink(sink);
    }

    void DMG::RemoveSink()
    {
        m_logger.RemoveSink();
    }

    void DMG::CaptureSerialOutput(const bool value)
    {
        if (m_serial_port)
            m_serial_port->CaptureSerialOutput(value);

        m_logger.Error("Trying to capture serial output without a serial port.");
    }

    std::string DMG::GetSerialOutput() const
    {
        if (m_serial_port)
            return m_serial_port->GetSerialOutput();

        m_logger.Error("Trying to get serial output without a serial port");
        return {};
    }

    void DMG::ClearMemory()
    {
        m_bus->Reset();
    }

    uint8_t DMG::ReadMemory(const uint16_t address) const
    {
        return m_bus->Read(address);
    }

    void DMG::WriteMemory(const uint16_t address, const uint8_t value)
    {
        m_bus->Write(address, value);
    }

    void DMG::SetBusEventsCapture(const bool value)
    {
        return m_cpu->SetMemoryEventsCapture(value);
    }

    const std::vector<MemoryEvent>& DMG::GetBusEventsDebug() const
    {
        return m_cpu->GetMemoryEvents();
    }
}
