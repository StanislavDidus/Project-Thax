#include "DMG/DMG.hpp"

#include "Precompiled.hpp"

#include "CPU/CPU.hpp"
#include "PPU/PPU.hpp"
#include "DMG/Utils/Log.hpp"
#include "MemoryBus/StandardBus.hpp"
#include "MemoryBus/TestBus.hpp"
#include "Miscellaneous/Cartridge.hpp"
#include "Miscellaneous/Timer.hpp"
#include "Miscellaneous/SerialPort.hpp"
#include "Miscellaneous/Joypad.hpp"
#include "Miscellaneous/DMAController.hpp"

dmg::DMG::DMG(const InitState init_state)
    : m_init_state(init_state)
{
    if (init_state == InitState::STANDARD)
    {
        m_cartridge = std::make_unique<Cartridge>(m_logger);
        m_interrupt_controller = std::make_unique<InterruptController>();
        m_timer = std::make_unique<Timer>(m_logger, *m_interrupt_controller);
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
            *m_dma_controller
            );
        m_dma_controller->Initialize(m_bus);
        m_cpu = std::make_unique<CPU>(m_logger, *m_bus, *m_interrupt_controller, [this]{UpdateSystem();});
    }
    else if (init_state == InitState::TEST)
    {
        m_interrupt_controller = std::make_unique<InterruptController>();
        m_bus = std::make_unique<TestBus>();
        m_cpu = std::make_unique<CPU>(m_logger, *m_bus, *m_interrupt_controller, [this]{UpdateSystem();});
    }

    SetState(PlayState::IDLE);

    DMG_INFO("Game Boy was initialized.");
}

dmg::DMG::~DMG() = default;

void dmg::DMG::LoadROM(const std::filesystem::path& path)
{
    if (m_cartridge)
        m_cartridge->Load(path);
    else
        DMG_ERROR("Trying to load ROM when cartridge is not existed.");
}

void dmg::DMG::LoadBootrom(const std::filesystem::path& path)
{
    if (m_cartridge)
    {
        m_cartridge->LoadBootrom(path);
        m_cpu->StartFromBootrom();
    }
    else
        DMG_ERROR("Trying to load Bootrom when cartridge is not existed.");
}

void dmg::DMG::StartFrame()
{
    cycle_target = T_CYCLES_PER_FRAME - cycle_accumulator;
    total_cycles = 0;
}

void dmg::DMG::Update()
{
    if (m_play_state == PlayState::PLAY)
    {
        StartFrame();

        while (total_cycles < cycle_target)
        {
            StepInstruction();
        }

        EndFrame();
    }
    else if (m_play_state == PlayState::PAUSE)
    {
        if (total_cycles >= cycle_target)
        {
            EndFrame();
            StartFrame();
        }
    }
}

void dmg::DMG::Reset()
{
    SetState(PlayState::IDLE);
}

void dmg::DMG::EndFrame()
{
    if (total_cycles > cycle_target)
    {
        cycle_accumulator = total_cycles - cycle_target;
    }
    else if (total_cycles == cycle_target)
    {
        cycle_accumulator = 0;
    }
}

void dmg::DMG::UpdateSystem()
{
    if (m_timer)
        m_timer->Update();
    if (m_serial_port)
        m_serial_port->Update();
    if (m_ppu)
        m_ppu->Update();
    if (m_dma_controller)
        m_dma_controller->Update();
}

void dmg::DMG::StepInstruction()
{
    if (m_cpu->IsStopped())
    {
        m_cpu->Idle();
        total_cycles += 4;
        return;
    };

    m_cpu->ResetCycles();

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

    total_cycles += m_cpu->GetCycles();
}

void dmg::DMG::StepFrame()
{
    while (total_cycles < cycle_target)
    {
        StepInstruction();
    }
}

void dmg::DMG::StepCycles(const uint32_t target_cycles)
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

        // NOTE: Should I add interrupt handling here as well?!
        // This is only used for testing so I am not sure
        m_cpu->Step();
        current_cycles += m_cpu->GetCycles();
    }
}

void dmg::DMG::KeyPressed(JoypadButton button)
{
    if (m_joypad)
        m_joypad->KeyPressed(button);
}

void dmg::DMG::KeyReleased(JoypadButton button)
{
    if (m_joypad)
        m_joypad->KeyReleased(button);
}

void dmg::DMG::SetState(PlayState state)
{
    m_play_state = state;

    // Do actions when entering certain states
    switch (m_play_state)
    {
    case PlayState::NONE:
        break;
    case PlayState::IDLE:
        if (m_cpu) m_cpu->Reset();
        if (m_ppu) m_ppu->Reset();
        if (m_timer) m_timer->Reset();
        if (m_serial_port) m_serial_port->Reset();
        if (m_joypad) m_joypad->Reset();
        if (m_interrupt_controller) m_interrupt_controller->Reset();
        if (m_dma_controller) m_dma_controller->Reset();
        if (m_cartridge) m_cartridge->Reset();
        if (m_bus) m_bus->Reset();
        break;
    case PlayState::PLAY:
        break;
    case PlayState::PAUSE:
        break;
    default:
        break;
    }
}

const dmg::globals::LCD_BUFFER& dmg::DMG::GetLCDBuffer() const
{
    if (m_ppu)
        return m_ppu->GetLCDBuffer();

    throw std::runtime_error{"Trying to get LCD Buffer without an existing PPU."};
}

dmg::globals::TILE_DATA_BUFFER dmg::DMG::GetTileDataBuffer() const
{
    if (m_ppu)
        return std::move(m_ppu->GetTileDataBuffer());

    throw std::runtime_error{"Trying to get LCD Buffer without an existing PPU."};
}

dmg::globals::TILEMAP_BUFFER dmg::DMG::GetBGTilemapBuffer() const
{
    if (m_ppu)
        return std::move(m_ppu->GetBGTilemapBuffer());

    throw std::runtime_error{"Trying to get LCD Buffer without an existing PPU."};
}

dmg::globals::TILEMAP_BUFFER dmg::DMG::GetWindowTilemapBuffer() const
{
    if (m_ppu)
        return std::move(m_ppu->GetWindowTilemapBuffer());

    throw std::runtime_error{"Trying to get LCD Buffer without an existing PPU."};
}

std::string dmg::DMG::GetGameName() const
{
    if (m_cartridge)
        return m_cartridge->GetGameName();
    return {};
}

void dmg::DMG::SetRegisters(const CPUInfo& register_info) const
{
    m_cpu->SetRegisters(register_info);
}

dmg::DMGInfo dmg::DMG::GetDMGInfo() const
{
    const CPUInfo cpu_info = m_cpu ? m_cpu->GetCPUInfo() : CPUInfo{};
    const PPUInfo ppu_info = m_ppu ? m_ppu->GetPPUInfo() : PPUInfo{};
    return DMGInfo
    {
        .cpu_info = cpu_info,
        .IF = m_interrupt_controller ? m_interrupt_controller->ReadIF() : static_cast<uint8_t>(0x00),
        .IE = m_interrupt_controller ? m_interrupt_controller->ReadIE() : static_cast<uint8_t>(0x00),
        .DIV = m_timer ? m_timer->ReadDIV() : static_cast<uint8_t>(0x00),
        .TIMA = m_timer ? m_timer->ReadTIMA() : static_cast<uint8_t>(0x00),
        .TMA = m_timer ? m_timer->ReadTMA() : static_cast<uint8_t>(0x00),
        .TAC = m_timer ? m_timer->ReadTAC() : static_cast<uint8_t>(0x00),
        .P1 = m_joypad ? m_joypad->Read() : static_cast<uint8_t>(0x00),
        .SB = m_serial_port ? m_serial_port->ReadSB() : static_cast<uint8_t>(0x00),
        .SC = m_serial_port ? m_serial_port->ReadSC() : static_cast<uint8_t>(0x00),
        .ppu_info = ppu_info
    };
}

dmg::Logger& dmg::DMG::GetLogger()
{
    return m_logger;
}

const dmg::Logger& dmg::DMG::GetLogger() const
{
    return m_logger;
}

void dmg::DMG::CaptureSerialOutput(const bool value)
{
    if (m_serial_port)
        m_serial_port->CaptureSerialOutput(value);

    DMG_ERROR("Trying to capture serial output without a serial port.");
}

std::string dmg::DMG::GetSerialOutput() const
{
    if (m_serial_port)
        return m_serial_port->GetSerialOutput();

    DMG_ERROR("Trying to get serial output without a serial port");
    return {};
}

void dmg::DMG::ClearMemory()
{
    m_bus->Reset();
}

uint8_t dmg::DMG::ReadMemory(const uint16_t address) const
{
    return m_bus->Read(address);
}

void dmg::DMG::WriteMemory(const uint16_t address, const uint8_t value)
{
    m_bus->Write(address, value);
}

void dmg::DMG::SetBusEventsCapture(const bool value)
{
    return m_cpu->SetMemoryEventsCapture(value);
}

const std::vector<dmg::MemoryEvent>& dmg::DMG::GetBusEventsDebug() const
{
    return m_cpu->GetMemoryEvents();
}
