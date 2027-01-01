#pragma once

#include "ExternalGlobals.hpp"
#include "Info.hpp"
#include "Input.hpp"
#include "Utils/Logger.hpp"

#include <string>
#include <memory>
#include <filesystem>

namespace dmg
{
    class Mixer;
    class APU;
    class StateLoader;
    class Cartridge;
    class Bus;
    class CPU;
    class PPU;
    class InterruptController;
    class Timer;
    class SerialPort;
    class Joypad;
    class DMAController;

    class DMG
    {
    public:
        enum class PlayState
        {
            NONE,
            IDLE,
            PLAY,
            PAUSE,
        };

        enum class InitState
        {
            STANDARD,
            TEST,
        };

        explicit DMG(InitState init_state = InitState::STANDARD);
        ~DMG();

        void LoadROM(const std::filesystem::path& path);
        void LoadBootrom(const std::filesystem::path& path);

        void Update();

        [[nodiscard]] double GetFrameRate() const;

        void Reset();

        void StepInstruction();
        void StepFrame();
        void StepCycles(uint32_t target_cycles);

        void KeyPressed(JoypadButton button);
        void KeyReleased(JoypadButton button);

        void SetState(PlayState state);

        [[nodiscard]] PlayState GetState() const { return m_play_state; }

        // Audio
        void SetAudioMixer(const std::shared_ptr<Mixer>& mixer);
        std::vector<std::pair<float, float>> PopAudioSamples(unsigned int count);
        void EnableCSoundChannel(uint8_t mask);

        // Saving and loading states
        void LoadState(const std::filesystem::path& state_path);
        void SaveState(const std::filesystem::path& folder_path);
        void SaveStateFast() const;
        void LoadGameSave();
        void SaveGame() const;

        // Screen rendering and tile data
        [[nodiscard]] const globals::FrameBuffer& GetFrameBuffer() const;
        [[nodiscard]] globals::PPUDataBuffer GetTileDataBuffer() const;
        [[nodiscard]] globals::PPUDataBuffer GetBGTilemapBuffer() const;
        [[nodiscard]] globals::PPUDataBuffer GetWindowTilemapBuffer() const;

        // General info about registers
        void SetRegisters(const CPUInfo& register_info) const;
        [[nodiscard]] DMGInfo GetDMGInfo() const;
        [[nodiscard]] CPUInfo GetCPUInfo() const;

        // Logger / Sink
        void SetLoggerSink(const std::shared_ptr<Sink>& sink);
        void RemoveSink();

        // Serial output
        void CaptureSerialOutput(bool value);
        [[nodiscard]] std::string GetSerialOutput() const;

        // General memory access functions
        void ClearMemory();
        [[nodiscard]] uint8_t ReadMemory(uint16_t address) const;
        void WriteMemory(uint16_t address, uint8_t value);

        // Debug info (Dangerous!)
        void SetBusEventsCapture(bool value);
        [[nodiscard]] const std::vector<MemoryEvent>& GetBusEventsDebug() const;
    private:
        void UpdateSystem();

        std::unique_ptr<Cartridge> m_cartridge {};
        std::unique_ptr<APU> m_apu {};
        std::unique_ptr<Timer> m_timer {};
        std::unique_ptr<SerialPort> m_serial_port {};
        std::unique_ptr<Joypad> m_joypad {};
        std::unique_ptr<InterruptController> m_interrupt_controller {};
        std::unique_ptr<DMAController> m_dma_controller {};
        std::shared_ptr<Bus> m_bus {};
        std::unique_ptr<CPU> m_cpu {};
        std::unique_ptr<PPU> m_ppu {};

        std::unique_ptr<StateLoader> m_state_loader {};

        PlayState m_play_state = PlayState::NONE;
        InitState m_init_state = InitState::STANDARD;

        unsigned int m_cycles_counter = 0;
        unsigned int m_cycles = 0;

        Logger m_logger {"DMG"};

        friend Bus;
    };
}
