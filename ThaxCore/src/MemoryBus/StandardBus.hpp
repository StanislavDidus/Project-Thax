#pragma once
#include <array>

#include "Bus.hpp"
#include "InternalGlobals.hpp"

namespace dmg
{
    class Cartridge;
    class InterruptController;
    class Timer;
    class SerialPort;
    class Joypad;
    class PPU;
    class DMAController;

    class StandardBus : public Bus
    {
    public:
        StandardBus(
            Logger& logger,
            Cartridge& cartridge,
            InterruptController& interrupt_controller,
            Timer& timer,
            SerialPort& serial_port,
            Joypad& joypad,
            PPU& ppu,
            DMAController& dma_controller
            );
        ~StandardBus() override = default;

        void Reset() override;

        [[nodiscard]] uint8_t Read(uint16_t address) const override;
        void Write(uint16_t address, uint8_t value) override;

        [[nodiscard]] bool IsDmaActive() const override;
    private:
        Logger& m_logger;
        Cartridge& m_cartridge;
        InterruptController& m_interrupt_controller;
        Timer& m_timer;
        SerialPort& m_serial_port;
        Joypad& m_joypad;
        PPU& m_ppu;
        DMAController& m_dma_controller;

        std::array<uint8_t, globals::EXTERNAL_RAM.m_size> RAM_N {};
        std::array<uint8_t, globals::WRAM.m_size> WRAM   {};
        std::array<uint8_t, globals::IO.m_size> IO       {};
        std::array<uint8_t, globals::HRAM.m_size> HRAM   {};
    };
}
