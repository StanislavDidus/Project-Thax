#pragma once

#include "ExternalGlobals.hpp"
#include "Info.hpp"
#include "Input.hpp"
#include "Utils/Log.hpp"

#include <string>
#include <memory>
#include <filesystem>

namespace dmg
{
    class StateLoader;
    constexpr uint32_t T_CYCLES_PER_SECOND = 4'194'304;
    constexpr uint32_t M_CYCLES_PER_SECOND = 1'048'576;
    constexpr uint32_t T_CYCLES_PER_FRAME = 70'221;
    constexpr uint32_t M_CYCLES_PER_FRAME = 17'555;
    constexpr float FRAMES_PER_SECOND = 59.73f;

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

        void Reset();

        void StepInstruction();
        void StepFrame();
        void StepCycles(uint32_t target_cycles);

        void KeyPressed(JoypadButton button);
        void KeyReleased(JoypadButton button);

        void SetState(PlayState state);

        [[nodiscard]] PlayState GetState() const { return m_play_state; }

        // Saving and loading states
        void LoadState(const std::filesystem::path& state_path);
        void SaveStateFast() const;

        // Screen rendering and tile data
        [[nodiscard]] const globals::LCD_BUFFER& GetLCDBuffer() const;
        [[nodiscard]] globals::TILE_DATA_BUFFER GetTileDataBuffer() const;
        [[nodiscard]] globals::TILEMAP_BUFFER GetBGTilemapBuffer() const;
        [[nodiscard]] globals::TILEMAP_BUFFER GetWindowTilemapBuffer() const;

        // General info about registers
        void SetRegisters(const CPUInfo& register_info) const;
        [[nodiscard]] DMGInfo GetDMGInfo() const;

        // Logger
        [[nodiscard]] Logger& GetLogger();
        [[nodiscard]] const Logger& GetLogger() const;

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
        void StartFrame();
        void EndFrame();

        void UpdateSystem();

        void LoadStateImpl(const std::filesystem::path& path);
        void SaveStateImpl(const std::filesystem::path& path) const;

        std::unique_ptr<Cartridge> m_cartridge {};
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

        uint32_t m_cycles = 0;

        mutable Logger m_logger {};

        friend Bus;
    };
}
