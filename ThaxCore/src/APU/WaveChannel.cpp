#include "WaveChannel.hpp"
#include "Precompiled.hpp"
#include "Utils/Math.hpp"

namespace dmg
{
    void WaveChannel::Step()
    {
        const unsigned int period = GetChannel3Period();

        m_channel3_counter++;
        if (m_channel3_counter >= period)
        {
            m_channel3_counter -= period;
            m_sample_index++;

            uint8_t sample;
            unsigned int rounded_index = m_sample_index % 32;
            if (rounded_index % 2 == 0)
            {
                sample = m_wave_pattern_ram[rounded_index / 2] >> 4;
            }
            else
            {
                sample = m_wave_pattern_ram[rounded_index / 2] & 0xF;
            }

            m_channel3_buffer = sample;
        }
    }

    float WaveChannel::Mix()
    {
        if (IsChannel3DACEnabled())
        {
            if (IsChannel3Enabled())
            {
                int sample = m_channel3_buffer;

                // Reduce volume by shifting sample
                const uint8_t level = (AUD3LEVEL.Read() >> 5) & 0x3;
                if (level == 0b00) sample = 0;
                if (level == 0b10) sample = sample >> 1;
                if (level == 0b11) sample = sample >> 2;

                // Range -1..1
                return static_cast<float>(sample) * (-2.0f / 15.0f) + 1.0f;
            }

        }

        return 0.0f;
    }

    bool WaveChannel::IsEnabled() const
    {
        return m_channel3_enabled;
    }

    void WaveChannel::Reset()
    {
        m_channel3_enabled = false;
        m_channel3_length = 0;
        m_channel3_buffer = 0;
        m_channel3_counter = 0;
        m_sample_index = 0;
    }

    void WaveChannel::ResetRegisters()
    {
        AUD3ENA.Write(0);
        AUD3LEN.Write(0);
        AUD3LEVEL.Write(0);
        AUD3LOW.Write(0);
        AUD3HIGH.Write(0);
    }

    void WaveChannel::TickLength()
    {
        if (GetBit(AUD3HIGH.Read(), 6))
        {
            // If Length isn't 0
            if (m_channel3_length < 256)
                m_channel3_length++;
            if (m_channel3_length >= 256)
                m_channel3_enabled = false;
        }
    }

    void WaveChannel::WriteWaveRAM(uint8_t index, uint8_t value)
    {
        m_wave_pattern_ram[index] = value;
    }

    void WaveChannel::WriteAUDLEN(uint16_t value)
    {
        AUD3LEN.Write(value);
        m_channel3_length = value;
    }

    void WaveChannel::WriteAUDLEVEL(uint16_t value)
    {
        AUD3LEVEL.Write(value & 0x60);
    }

    void WaveChannel::WriteAUDENA(uint16_t value)
    {
        AUD3ENA.Write(value & 0x80);

        if (GetBit(value, 7) == 0)
            m_channel3_enabled = false;
    }

    void WaveChannel::WriteAUDLOW(uint16_t value)
    {
        AUD3LOW.Write(value);
    }

    void WaveChannel::WriteAUDHIGH(uint16_t value)
    {
        if (GetBit(value, 7))
        {
            m_channel3_enabled = true;
            if (m_channel3_length >= 256)
                m_channel3_length = AUD3LEN.Read();
            m_sample_index = 0;
        }

        AUD3HIGH.Write(value & 0xC7);

    }

    const std::array<uint8_t, globals::WAVE_PATTERN_RAM.m_size>& WaveChannel::ReadWaveRAM() const
    {
        return m_wave_pattern_ram;
    }

    uint8_t WaveChannel::ReadAUDLEN() const
    {
        return AUD3LEN.Read();
    }

    uint8_t WaveChannel::ReadAUDLEVEL() const
    {
        return AUD3LEVEL.Read() | 0x9F;
    }

    uint8_t WaveChannel::ReadAUDENA() const
    {
        return AUD3ENA.Read() | 0x7F;
    }

    uint8_t WaveChannel::ReadAUDLOW() const
    {
        return AUD3LOW.Read();
    }

    uint8_t WaveChannel::ReadAUDHIGH() const
    {
        return AUD3HIGH.Read() | 0xBF;
    }

    uint16_t WaveChannel::GetChannel3Period() const
    {
        uint16_t period_value = AUD3LOW.Read();
        period_value |= (AUD3HIGH.Read() & 0x7) << 8;
        return (2048 - period_value) * 2;
    }

    bool WaveChannel::IsChannel3DACEnabled() const
    {
        return GetBit(AUD3ENA.Read(), 7);
    }

    bool WaveChannel::IsChannel3Enabled() const
    {
        return m_channel3_enabled;
    }
}
