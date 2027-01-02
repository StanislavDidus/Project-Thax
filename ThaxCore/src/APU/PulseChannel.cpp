#include "PulseChannel.hpp"
#include "Precompiled.hpp"

namespace dmg
{
    void PulseChannel::Step()
    {
        const unsigned int period = (2048 - GetPeriod()) * 4;

        m_counter++;
        if (m_counter >= period)
        {
            m_counter -= period;

            m_duty_counter = (m_duty_counter + 1) & 7;
        }
    }

    float PulseChannel::Mix()
    {
        if (IsChannel1DACEnabled() && m_enabled)
        {
            const unsigned int sample = WAVEFORMS[GetWaveDuty()][m_duty_counter] * m_volume;

            return static_cast<float>(sample) * (-2.0f / 15.0f) + 1.0f;
        }

        return 0.0f;
    }

    void PulseChannel::Reset()
    {
        m_counter = 0;
        m_duty_counter = 0;
        m_enabled = false;
        m_envelope_timer = 0;
        m_length = 0;
        m_period_divider = 0;
        m_shadow_register = 0;
        m_sweep_enabled = false;
        m_sweep_pace = 0;
        m_sweep_timer = 0;
        m_volume = 0;
    }

    void PulseChannel::ResetRegisters()
    {
        AUDENV.Write(0);
        AUDLEN.Write(0);
        AUDSWEEP.Write(0);
        AUDLOW.Write(0);
        AUDHIGH.Write(0);
    }

    bool PulseChannel::IsEnabled() const
    {
        return m_enabled;
    }

    void PulseChannel::TickSweep()
    {
        const unsigned int pace = GetSweepPace();
        const unsigned int individual_step = GetSweepIndividualStep();
        const int direction = (AUDSWEEP.Read() & 0x08) == 0 ? 1 : -1;

        if (m_sweep_enabled && pace != 0)
        {
            m_sweep_timer++;
            if (m_sweep_timer % pace == 0)
            {
                const unsigned int new_frequency = m_shadow_register + (static_cast<int>(m_shadow_register) >> individual_step) * direction;
                if (new_frequency <= 0x7FF && individual_step != 0)
                {
                    m_shadow_register = new_frequency;
                    AUDLOW.Write(new_frequency & 0xFF);
                    AUDHIGH.Write((AUDHIGH.Read() & 0xF8) | ((new_frequency & 0x700) >> 8));

                }
            }
        }

        // Channel can be turned off by Lt+1 being more than 0x7FF even if sweep is disabled
        const unsigned int new_frequency = m_shadow_register + (static_cast<int>(m_shadow_register) >> individual_step) * direction;
        if (new_frequency > 0x7FF)
        {
            m_enabled = false;
        }
    }

    void PulseChannel::TickEnvelope()
    {
        if (GetEnvelopePace() != 0)
        {
            m_envelope_timer++;
            if (m_envelope_timer % GetEnvelopePace() == 0)
            {
                const int direction = GetBit(AUDENV.Read(), 3) == 0 ? -1 : 1;
                if (direction == 1)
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

    void PulseChannel::TickLength()
    {
        if (GetBit(AUDHIGH.Read(), 6))
        {
            if (m_length < 64)
                m_length++;
            if (m_length >= 64)
                m_enabled = false;
        }
    }

    void PulseChannel::WriteAUDSWEEP(uint16_t value)
    {
        AUDSWEEP.Write(value & 0x7F);
    }

    void PulseChannel::WriteAUDLEN(uint16_t value)
    {
        AUDLEN.Write(value);
    }

    void PulseChannel::WriteAUDENV(uint16_t value)
    {
        const bool old_state = GetEnvelopePace() != 0;
        AUDENV.Write(value);
        const bool new_state = GetEnvelopePace() != 0;

        if (!old_state && new_state)
            m_envelope_timer = 0;

        if (m_enabled)
            Trigger();
    }

    void PulseChannel::WriteAUDLOW(uint16_t value)
    {
        AUDLOW.Write(value);
    }

    void PulseChannel::WriteAUDHIGH(uint16_t value)
    {
        if (GetBit(value, 7))
        {
            Trigger();
        }
        AUDHIGH.Write(value | 0x38);
    }

    uint8_t PulseChannel::ReadAUDSWEEP() const
    {
        return AUDSWEEP.Read() | 0x80;
    }

    uint8_t PulseChannel::ReadAUDLEN() const
    {
        return AUDLEN.Read() | 0x3F;
    }

    uint8_t PulseChannel::ReadAUDENV() const
    {
        return AUDENV.Read();
    }

    uint8_t PulseChannel::ReadAUDLOW() const
    {
        return AUDLOW.Read();
    }

    uint8_t PulseChannel::ReadAUDHIGH() const
    {
        return AUDHIGH.Read() | 0x07;
    }

    void PulseChannel::Trigger()
    {
        m_enabled = true;
        if (m_length >= 64)
        {
            m_length = AUDLEN.Read() & 0x3F;
        }
        m_period_divider = GetPeriod();
        m_volume = (AUDENV.Read() & 0xF0) >> 4;

        m_shadow_register = GetPeriod();
        m_sweep_timer = 0;

        const unsigned int pace = GetSweepPace();
        const unsigned int individual_step = GetSweepIndividualStep();
        m_sweep_enabled = pace || individual_step;

        if (individual_step != 0)
        {
            const int direction = (AUDSWEEP.Read() & 0x08) == 0 ? 1 : -1;
            m_shadow_register += (static_cast<int>(m_shadow_register) >> individual_step) * direction;
            if (m_shadow_register > 0x7FF)
            {
                m_enabled = false;
            }
        }
    }

    unsigned int PulseChannel::GetPeriod() const
    {
        return AUDLOW.Read() | ((AUDHIGH.Read() & 0x07) << 8);
    }

    unsigned int PulseChannel::GetSweepPace() const
    {
        return (AUDSWEEP.Read() & 0x70) >> 4;
    }

    unsigned int PulseChannel::GetSweepIndividualStep() const
    {
        return AUDSWEEP.Read() & 0x07;
    }

    unsigned int PulseChannel::GetWaveDuty() const
    {
        return (AUDLEN.Read() & 0x3F) >> 6;
    }

    bool PulseChannel::IsChannel1DACEnabled() const
    {
        return AUDENV.Read() & 0xF8;
    }

    unsigned int PulseChannel::GetEnvelopePace() const
    {
        return AUDENV.Read() & 0x07;
    }
}
