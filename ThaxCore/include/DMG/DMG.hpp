#pragma once

#include "ExternalGlobals.hpp"
#include "Info.hpp"
#include "Input.hpp"
#include "Utils/Log.hpp"

#include <string>
#include <memory>

namespace std::filesystem
{
    class path;
}

namespace dmg
{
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

        // Screen rendering and tile data
        [[nodiscard]] const globals::LCD_BUFFER& GetLCDBuffer() const;
        [[nodiscard]] globals::TILE_DATA_BUFFER GetTileDataBuffer() const;
        [[nodiscard]] globals::TILEMAP_BUFFER GetBGTilemapBuffer() const;
        [[nodiscard]] globals::TILEMAP_BUFFER GetWindowTilemapBuffer() const;

        // Game data
        [[nodiscard]] std::string GetGameName() const;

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

        std::unique_ptr<Cartridge> m_cartridge {};
        std::unique_ptr<Timer> m_timer {};
        std::unique_ptr<SerialPort> m_serial_port {};
        std::unique_ptr<Joypad> m_joypad {};
        std::unique_ptr<InterruptController> m_interrupt_controller {};
        std::unique_ptr<DMAController> m_dma_controller {};
        std::shared_ptr<Bus> m_bus {};
        std::unique_ptr<CPU> m_cpu {};
        std::unique_ptr<PPU> m_ppu {};

        PlayState m_play_state = PlayState::NONE;
        InitState m_init_state = InitState::STANDARD;

        uint32_t cycle_accumulator = 0;
        uint32_t cycle_target = T_CYCLES_PER_FRAME;
        uint32_t total_cycles = 0;

        mutable Logger m_logger {};

        friend Bus;
    };
}
