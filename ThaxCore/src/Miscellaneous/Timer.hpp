#pragma once

#include <cstdint>

#include "InterruptController.hpp"
#include "DMG/Info.hpp"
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

        [[nodiscard]] uint8_t ReadDIV() const { return (DIV >> 8) & 0xFF; }
        void WriteDIV(const uint8_t) { DIV = 0; UpdateSignal(); }

        [[nodiscard]] uint8_t ReadTIMA() const { return TIMA; }
        void WriteTIMA(uint8_t value);

        [[nodiscard]] uint8_t ReadTMA() const { return TMA; }
        void WriteTMA(uint8_t value);

        [[nodiscard]] uint8_t ReadTAC() const { return TAC; }
        void WriteTAC(const uint8_t value) { TAC = value & 0b111; UpdateSignal(); }

        [[nodiscard]] TimerInfo GetTimerInfo() const;

    private:
        static constexpr uint32_t DIV_CLOCK_FREQUENCY = 256;

        [[nodiscard]] bool IsClockEnabled() const { return GetBit(TAC, 2); }
        [[nodiscard]] uint8_t GetSelectedBit() const;
        void IncrementTima();
        void UpdateSignal();

        uint16_t DIV = 0xABCC;
        uint8_t TIMA = 0;
        uint8_t TMA = 0;
        uint8_t TAC = 0;

        bool m_and_result = false;
        bool m_overflow = false;
        bool m_reload = false;

        Logger& m_logger;
        InterruptController& m_interrupt_controller;
    };
}
