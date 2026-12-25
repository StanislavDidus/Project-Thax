#include "APU.hpp"
#include "../Precompiled.hpp"

#include <mutex>

namespace dmg
{
    void APU::Reset()
    {
        DIV_APU = 0;
        m_sample_counter = 0.0;

        m_channel3_enabled = false;
        m_channel3_length = 0;
        m_sample_index = 0;
        m_channel3_buffer = 0;

        AUDENA.WriteWord(0);
        AUD3LEN.WriteWord(0);

        ClearRegisters();

        m_accumulator = {0.0f, 0.0f};
        m_wave_pattern_ram.fill(0);
    }

    void APU::Update()
    {
        if (!IsAudioOn()) return;

        for (int i = 0; i < 4; ++i)
        {
            StepChannel3();

            auto [l, r] = MixChannels();
            m_accumulator.first += l;
            m_accumulator.second += r;
            m_accumulator_count++;

            m_sample_counter++;
            if (m_sample_counter >= globals::T_CYCLES_PER_SAMPLE)
            {
                m_sample_counter -= globals::T_CYCLES_PER_SAMPLE;

                float output_l = m_accumulator.first / static_cast<float>(m_accumulator_count);
                float output_r = m_accumulator.second / static_cast<float>(m_accumulator_count);
                m_accumulator.first = 0.0f;
                m_accumulator.second = 0.0f;
                m_accumulator_count = 0;

                output_l *= GetLeftVolumeScale();
                output_r *= GetRightVolumeScale();

                // Convert values in range of -4..4 to -1..1
                output_l /= 4.0f;
                output_r /= 4.0f;

                // Push audio sample
                std::lock_guard lock{m};
                m_samples_buffer.emplace(HighPass(output_l), HighPass(output_r));
            }

        }
    }

    void APU::TickDIV()
    {
        const uint8_t old_div = DIV_APU;
        DIV_APU++;
        const uint8_t new_div = DIV_APU;

        // Tick every two ticks
        if (GetBit(old_div, 0) && !GetBit(new_div, 0))
        {
            // If Length Enable bit is set
            if (GetBit(AUD3HIGH.ReadWord(), 6))
            {
                // If Length isn't 0
                if (m_channel3_length < 256)
                {
                    m_channel3_length++;
                    if (m_channel3_length >= 256)
                        m_channel3_enabled = false;
                }
            }
        }
    }

    std::pair<float, float> APU::PopAudioSample()
    {
        std::lock_guard lock{m};

        if (m_samples_buffer.empty())
            return m_cached_sample;

        m_cached_sample = m_samples_buffer.front();
        m_samples_buffer.pop();
        return m_cached_sample;
    }

    void APU::Write(const uint16_t address, const uint8_t value)
    {
        if (globals::WAVE_PATTERN_RAM.Contains(address))
        {
            m_wave_pattern_ram[address - globals::WAVE_PATTERN_RAM.m_start] = value;
        }

        switch (address)
        {
        case 0x0A:
            AUD3ENA.WriteWord(value & 0x80);
            if (GetBit(value, 7) == 0)
                m_channel3_enabled = false;
            break;
        case 0x0B:
            AUD3LEN.WriteWord(value);
            m_channel3_length = value;
            break;
        case 0x0C: AUD3LEVEL.WriteWord(value & 0x60); break;
        case 0x0D: AUD3LOW.WriteWord(value); break;
        case 0x0E:
            if (GetBit(value, 7))
            {
                m_channel3_enabled = true;
                if (m_channel3_length >= 256)
                    m_channel3_length = AUD3LEN.ReadWord();
                m_sample_index = 0;
            }
            AUD3HIGH.WriteWord(value & 0xC7);
            break;
        case 0x14: AUDVOL.WriteWord(value); break;
        case 0x15: AUDTERM.WriteWord(value); break;
        case 0x16:
            {
                const uint8_t old = AUDENA.ReadWord();
                AUDENA.WriteWord(value & 0x80);
                if (GetBit(old, 7) && !IsAudioOn())
                    ClearRegisters();
            }
            break;
        default: ;
        }
    }

    uint8_t APU::Read(const uint16_t address) const
    {
        if (globals::WAVE_PATTERN_RAM.Contains(address))
        {
            return m_wave_pattern_ram[address - globals::WAVE_PATTERN_RAM.m_start];
        }

        switch (address)
        {
        case 0x0A:
            return AUD3ENA.ReadWord() | 0x7F | (m_channel3_enabled ? 0x4 : 0);
        case 0x0B: return AUD3LEN.ReadWord();
        case 0x0C: return AUD3LEVEL.ReadWord() | 0x9F;
        case 0x0D: return AUD3LOW.ReadWord();
        case 0x0E: return AUD3HIGH.ReadWord() | 0xBF;
        case 0x14: return AUDVOL.ReadWord();
        case 0x15: return AUDTERM.ReadWord();
        case 0x16: return AUDENA.ReadWord() | 0x70;
        default: return globals::GARBAGE;
        }
    }

    void APU::ClearRegisters()
    {
        AUDVOL.WriteWord(0);
        AUDTERM.WriteWord(0);
        AUD3ENA.WriteWord(0);
        AUD3LEVEL.WriteWord(0);
        AUD3LOW.WriteWord(0);
        AUD3HIGH.WriteWord(0);
    }

    uint16_t APU::GetChannel3Period() const
    {
        uint16_t period_value = AUD3LOW.ReadWord();
        period_value |= (AUD3HIGH.ReadWord() & 0x7) << 8;
        return (2048 - period_value) * 2;
    }

    void APU::StepChannel3()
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

    std::pair<float, float> APU::MixChannels() const
    {
        std::pair<float, float> lr {0.0f, 0.0f};

        // Channel 3
        float channel3 = 0.0f;
        if (IsChannel3DACEnabled())
        {
            if (IsChannel3Enabled())
            {
                int sample = m_channel3_buffer;

                // Reduce volume by shifting sample
                const uint8_t level = (AUD3LEVEL.ReadWord() >> 5) & 0x3;
                if (level == 0b00) sample = 0;
                if (level == 0b10) sample = sample >> 1;
                if (level == 0b11) sample = sample >> 2;

                // Range -1..1
                channel3 += static_cast<float>(sample) * (-2.0f / 15.0f) + 1.0f;
            }

        }

        if (GetBit(AUDTERM.ReadWord(), 6))
        {
            lr.first += channel3;
        }
        if (GetBit(AUDTERM.ReadWord(), 2))
        {
            lr.second += channel3;
        }

        return lr;
    }

    float APU::HighPass(const float in)
    {
        const float out = in - m_capacitor;
        m_capacitor = in - out * 0.999958f;
        return out;
    }

    bool APU::IsChannel3DACEnabled() const
    {
        return GetBit(AUD3ENA.ReadWord(), 7);
    }

    bool APU::IsChannel3Enabled() const
    {
        return m_channel3_enabled;
    }

    bool APU::IsAudioOn() const
    {
        return GetBit(AUDENA.ReadWord(), 7);
    }

    float APU::GetLeftVolumeScale() const
    {
        const uint8_t left = ((AUDVOL.ReadWord() >> 4) & 0x7) + 1;
        constexpr float scale = 1.0f / 8.0f;
        return static_cast<float>(left) * scale;
    }

    float APU::GetRightVolumeScale() const
    {
        const uint8_t right = (AUDVOL.ReadWord() & 0x7) + 1;
        constexpr float scale = 1.0f / 8.0f;
        return static_cast<float>(right) * scale;
    }
}
