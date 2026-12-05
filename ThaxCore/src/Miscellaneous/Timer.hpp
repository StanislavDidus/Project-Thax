#pragma once

#include <cstdint>

#include "InterruptController.hpp"
#include "Utils/Math.hpp"

namespace dmg
{
    class Timer
    {
    public:
        explicit Timer(Logger& logger, InterruptController& interrupt_controller);
        ~Timer() = default;

        void Update();

        void Reset();

        [[nodiscard]] uint8_t ReadDIV() const { return (m_div >> 8) & 0xFF; }
        void WriteDIV(const uint8_t) { m_div = 0; UpdateSignal(); }

        [[nodiscard]] uint8_t ReadTIMA() const { return m_tima; }
        void WriteTIMA(uint8_t value);

        [[nodiscard]] uint8_t ReadTMA() const { return m_tma; }
        void WriteTMA(uint8_t value);

        [[nodiscard]] uint8_t ReadTAC() const { return m_tac; }
        void WriteTAC(const uint8_t value) { m_tac = value & 0b111; UpdateSignal(); }

    private:
        static constexpr uint32_t DIV_CLOCK_FREQUENCY = 256;

        [[nodiscard]] bool IsClockEnabled() const { return GetBit(m_tac, 2); }
        [[nodiscard]] uint8_t GetSelectedBit() const;
        void IncrementTima();
        void UpdateSignal();

        uint16_t m_div = 0xABCC;
        uint8_t m_tima = 0;
        uint8_t m_tma = 0;
        uint8_t m_tac = 0;

        bool m_and_result = false;
        bool m_overflow = false;
        bool m_reload = false;

        Logger& m_logger;
        InterruptController& m_interrupt_controller;
    };
}
