#include "NoiseChannel.hpp"
#include "Precompiled.hpp"

namespace dmg
{
    void NoiseChannel::Step()
    {
        if (m_period != 0)
        {
            m_counter++;

            if (m_counter >= m_period)
            {
                m_counter -= m_period;

                const uint8_t first = GetBit(LFSR, 0);
                const uint8_t second = GetBit(LFSR, 1);
                const uint8_t result = first == second;

                SetBit(LFSR, 15, result);

                if (IsShortMode())
                    SetBit(LFSR, 7, result);

                LFSR = LFSR >> 1;

                m_buffer = GetBit(LFSR, 0);
            }
        }
    }

    float NoiseChannel::Mix()
    {
        if (IsDACEnabled() && m_enabled)
        {
            const unsigned int sample = m_buffer * m_volume;

            return static_cast<float>(sample) * (-2.0f / 15.0f) + 1.0f;
        }

        return 0.0f;
    }

    void NoiseChannel::Reset()
    {
        m_length = 0;
        m_envelope_timer = 0;
        m_volume = 0;
        m_buffer = 0;
        m_counter = 0;
        m_enabled = false;
        m_period = 0;
    }

    void NoiseChannel::ResetRegisters()
    {
        AUDENV.Write(0);
        AUDLEN.Write(0);
        AUDPOLY.Write(0);
        AUDGO.Write(0);
    }

    bool NoiseChannel::IsEnabled() const
    {
        return m_enabled;
    }

    void NoiseChannel::TickLength()
    {
        if (GetBit(AUDGO.Read(), 6))
        {
            if (m_length < 64)
                m_length++;
            if (m_length >= 64)
                m_enabled = false;
        }
    }

    void NoiseChannel::TickEnvelope()
    {
        if (GetEnvelopePace() != 0)
        {
            m_envelope_timer++;
            if (m_envelope_timer % GetEnvelopePace() == 0)
            {
                const int mult = GetBit(AUDENV.Read(), 3) == 0 ? -1 : 1;
                if (mult == 1)
                {
                    if (m_volume < 15)
                        m_volume++;
                }
                else
                {
                    if (m_volume > 0)
                        m_volume--;
                }
            }
        }
    }

    void NoiseChannel::WriteAUDLEN(uint8_t value)
    {
        AUDLEN.Write(value & 0x3F);
    }

    void NoiseChannel::WriteAUDENV(uint8_t value)
    {
        const bool old_state = GetEnvelopePace() != 0;
        AUDENV.Write(value);
        const bool new_state = GetEnvelopePace() != 0;

        if (!old_state && new_state)
            m_envelope_timer = 0;

        if (m_enabled)
            Trigger();
    }

    void NoiseChannel::WriteAUDPOLY(uint8_t value)
    {
        AUDPOLY.Write(value);
        m_period = GetPeriod();
    }

    void NoiseChannel::WriteAUDGO(uint8_t value)
    {
        if (GetBit(value, 7))
        {
            Trigger();
        }
        AUDGO.Write(value & 0xC0);
    }

    uint8_t NoiseChannel::ReadAUDLEN() const
    {
        return (AUDLEN.Read() | 0xC0) >> 6;
    }

    uint8_t NoiseChannel::ReadAUDENV() const
    {
        return AUDENV.Read();
    }

    uint8_t NoiseChannel::ReadAUDPOLY() const
    {
        return AUDPOLY.Read();
    }

    uint8_t NoiseChannel::ReadAUDGO() const
    {
        return AUDGO.Read() | 0x1F;
    }

    void NoiseChannel::Trigger()
    {
        m_enabled = true;
        LFSR = 0;
        if (m_length >= 64)
        {
            m_length = AUDLEN.Read() & 0x3F;
        }
        m_volume = (AUDENV.Read() & 0xF0) >> 4;
        m_counter = 0;
    }

    unsigned int NoiseChannel::GetEnvelopePace() const
    {
        return AUDENV.Read() & 0x07;
    }

    bool NoiseChannel::IsDACEnabled() const
    {
        return AUDENV.Read() & 0xF8;
    }

    unsigned int NoiseChannel::GetPeriod() const
    {
        const unsigned int divider = AUDPOLY.Read() & 0x7;
        const unsigned int divisor = (divider == 0) ? 8 : divider * 16;

        const unsigned int shift = (AUDPOLY.Read() & 0xF0) >> 4;

        if (shift == 14 || shift == 15)
            return 0.0;

        return divisor << shift;
    }

    bool NoiseChannel::IsShortMode() const
    {
        return GetBit(AUDPOLY.Read(), 3);
    }
}
