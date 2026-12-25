#include "Timer.hpp"

#include "Precompiled.hpp"

namespace dmg
{
    Timer::Timer(
        Logger& logger,
        InterruptController& interrupt_controller,
        const std::function<void()>& DIV_APU_tick_function
        )
        : m_logger(logger)
        , m_interrupt_controller(interrupt_controller)
        , m_DIV_APU_tick_function(DIV_APU_tick_function)
    {
        Reset();
    }

    void Timer::Update()
    {
        m_reload = false;

        if (m_overflow)
        {
            TIMA = TMA;
            m_interrupt_controller.SetIF(InterruptController::Timer);
            m_overflow = false;
            m_reload = true;
        }

        for (int i = 0; i < 4; ++i)
        {
            // Check if we need to increment DIV-APU
            if (GetBit(DIV, 12) && !GetBit(DIV + 1, 12))
            {
                m_DIV_APU_tick_function();
            }

            DIV++;

            UpdateSignal();
        }
    }

    void Timer::Reset()
    {
        DIV = 0xABCC;
        TIMA = 0;
        TMA = 0;
        TAC = 0xF8;
        m_and_result = false;
        m_overflow = false;
        m_reload = false;
    }

    void Timer::WriteTIMA(const uint8_t value)
    {
        if (m_reload) return;

        TIMA = value;
        m_overflow = false;
    }

    void Timer::WriteTMA(const uint8_t value)
    {
        TMA = value;

        if (m_reload) TIMA = TMA;
    }

    TimerInfo Timer::GetTimerInfo() const
    {
        return TimerInfo
        {
            .DIV = ReadDIV(),
            .TIMA = ReadTIMA(),
            .TMA = ReadTMA(),
            .TAC = ReadTAC(),
        };
    }

    uint8_t Timer::GetSelectedBit() const
    {
        switch (TAC & 0b11)
        {
        case 0b00: return 9;
        case 0b01: return 3;
        case 0b10: return 5;
        case 0b11: return 7;
        default:
            m_logger.Error("Program should never reach this point. Timer frequency selection.");
        }

        return 0;
    }

    void Timer::IncrementTima()
    {
        ++TIMA;

        if (TIMA == 0)
        {
            m_overflow = true;
        }
    }

    void Timer::UpdateSignal()
    {
        const bool new_and_result = GetBit(DIV, GetSelectedBit()) & static_cast<int>(IsClockEnabled());
        if (m_and_result && !new_and_result)
        {
            IncrementTima();
        }
        m_and_result = new_and_result;
    }
}
