#include "Timer.hpp"

#include "Precompiled.hpp"

namespace dmg
{
    Timer::Timer(Logger& logger, InterruptController& interrupt_controller)
        : m_logger(logger)
        , m_interrupt_controller(interrupt_controller)
    {
        Reset();
    }

    void Timer::Update()
    {
        m_reload = false;

        if (m_overflow)
        {
            m_tima = m_tma;
            m_interrupt_controller.SetIF(InterruptController::Timer);
            m_overflow = false;
            m_reload = true;
        }

        for (int i = 0; i < 4; ++i)
        {
            m_div++;
            UpdateSignal();
        }
    }

    void Timer::Reset()
    {
        m_div = 0xABCC;
        m_tima = 0;
        m_tma = 0;
        m_tac = 0xF8;
        m_and_result = false;
        m_overflow = false;
        m_reload = false;
    }

    void Timer::WriteTIMA(const uint8_t value)
    {
        if (m_reload) return;

        m_tima = value;
        m_overflow = false;
    }

    void Timer::WriteTMA(const uint8_t value)
    {
        m_tma = value;

        if (m_reload) m_tima = m_tma;
    }

    uint8_t Timer::GetSelectedBit() const
    {
        switch (m_tac & 0b11)
        {
        case 0b00: return 9;
        case 0b01: return 3;
        case 0b10: return 5;
        case 0b11: return 7;
        default:
            DMG_ERROR("Program should never reach this point. Timer frequency selection.");
        }

        return 0;
    }

    void Timer::IncrementTima()
    {
        ++m_tima;

        if (m_tima == 0)
        {
            m_overflow = true;
        }
    }

    void Timer::UpdateSignal()
    {
        const bool new_and_result = GetBit(m_div, GetSelectedBit()) & static_cast<int>(IsClockEnabled());
        if (m_and_result && !new_and_result)
        {
            IncrementTima();
        }
        m_and_result = new_and_result;
    }
}
