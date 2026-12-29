#include "APU.hpp"
#include "../Precompiled.hpp"
#include "DMG/Utils/Mixer.hpp"
#include "PulseChannel.hpp"
#include "NoiseChannel.hpp"
#include "WaveChannel.hpp"

#include <mutex>

namespace dmg
{
    template<typename T>
    static void ClearQueue(std::queue<T>& q)
    {
        std::queue<T> empty {};
        q.swap(empty);
    }

    APU::APU()
    {
        m_pulse_channel1 = std::make_unique<PulseChannel>();
        m_pulse_channel2 = std::make_unique<PulseChannel>();
        m_wave_channel = std::make_unique<WaveChannel>();
        m_noise_channel = std::make_unique<NoiseChannel>();
    }

    APU::~APU() = default;

    void APU::Reset()
    {
        DIV_APU = 0;
        m_sample_counter = 0.0;

        ClearQueue(m_samples_buffer);
        m_accumulator = {0.0f, 0.0f};
        m_cached_sample = {0.0f, 0.0f};
        m_accumulator_count = 0;
        m_capacitor = 0.0f;

        AUDENA.WriteWord(0);
        m_pulse_channel1->Reset();
        m_pulse_channel2->Reset();
        m_wave_channel->Reset();
        m_noise_channel->Reset();

        ClearRegisters();

        if (m_mixer && m_stream_started)
            m_mixer->EndStream();
    }

    static int sample_count = 0;
    static int sample_count_out = 0;
    void APU::StartFrame()
    {
        sample_count = 0;
        sample_count_out = 0;
    }

    void APU::EndFrame()
    {
        /*
        std::cout << "Samples generated: " << sample_count << std::endl;
        std::cout << "Samples used: " << sample_count_out << std::endl;
        std::cout << "Samples left: " << m_samples_buffer.size() << std::endl;
    */
    }

    void APU::Update()
    {
        if (!IsAudioOn()) return;

        if (!m_stream_started && m_mixer)
        {
            if (m_samples_buffer.size() >= globals::SAMPLES_PER_FRAME * 4)
            {
                m_mixer->StartStream();
                m_stream_started = true;
            }
        }

        for (int i = 0; i < 4; ++i)
        {
            m_pulse_channel1->Step();
            m_pulse_channel2->Step();
            m_wave_channel->Step();
            m_noise_channel->Step();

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

                sample_count++;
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
            m_pulse_channel1->TickLength();
            m_pulse_channel2->TickLength();
            m_wave_channel->TickLength();
            m_noise_channel->TickLength();
        }
        // Tick every four ticks
        if (GetBit(old_div, 1) && !GetBit(new_div, 1))
        {
            m_pulse_channel1->TickSweep();
        }

        // Tick every eight ticks
        if (GetBit(old_div, 2) && !GetBit(new_div, 2))
        {
            m_pulse_channel1->TickEnvelope();
            m_pulse_channel2->TickEnvelope();
            m_noise_channel->TickEnvelope();
        }
    }

    void APU::SetMixer(const std::shared_ptr<Mixer>& mixer)
    {
        m_mixer = mixer;
    }

    std::pair<float, float> APU::PopAudioSample()
    {
        std::lock_guard lock{m};

        sample_count_out++;

        if (m_samples_buffer.empty())
        {
            return m_cached_sample;
        }

        m_cached_sample = m_samples_buffer.front();
        m_samples_buffer.pop();
        return m_cached_sample;
    }

    void APU::EnableChannel(const uint8_t mask)
    {
        m_master_channel1_enabled = mask & CHANNEL1;
        m_master_channel2_enabled = mask & CHANNEL2;
        m_master_channel3_enabled = mask & CHANNEL3;
        m_master_channel4_enabled = mask & CHANNEL4;
    }

    APUInfo APU::GetAPUInfo() const
    {
        return APUInfo
        {
            .AUDVOL = AUDVOL.ReadWord(),
            .AUDTERM = AUDTERM.ReadWord(),
            .AUDENA = AUDENA.ReadWord(),
            .AUD3ENA = m_wave_channel->ReadAUDENA(),
            .AUD3LEN = m_wave_channel->ReadAUDLEN(),
            .AUD3LEVEL = m_wave_channel->ReadAUDLEVEL(),
            .AUD3LOW = m_wave_channel->ReadAUDLOW(),
            .AUD3HIGH = m_wave_channel->ReadAUDHIGH(),
            .wave_ram = m_wave_channel->ReadWaveRAM()
        };
    }

    void APU::Write(const uint16_t address, const uint8_t value)
    {
        if (globals::WAVE_PATTERN_RAM.Contains(address))
        {
            m_wave_channel->WriteWaveRAM(address - globals::WAVE_PATTERN_RAM.m_start, value);
        }

        switch (address)
        {
        case 0x00: m_pulse_channel1->WriteAUDSWEEP(value); break;
        case 0x01: m_pulse_channel1->WriteAUDLEN(value); break;
        case 0x02: m_pulse_channel1->WriteAUDENV(value); break;
        case 0x03: m_pulse_channel1->WriteAUDLOW(value); break;
        case 0x04: m_pulse_channel1->WriteAUDHIGH(value); break;
        case 0x06: m_pulse_channel2->WriteAUDLEN(value); break;
        case 0x07: m_pulse_channel2->WriteAUDENV(value); break;
        case 0x08: m_pulse_channel2->WriteAUDLOW(value); break;
        case 0x09: m_pulse_channel2->WriteAUDHIGH(value); break;
        case 0x0A: m_wave_channel->WriteAUDENA(value); break;
        case 0x0B: m_wave_channel->WriteAUDLEN(value); break;
        case 0x0C: m_wave_channel->WriteAUDLEVEL(value & 0x60); break;
        case 0x0D: m_wave_channel->WriteAUDLOW(value); break;
        case 0x0E: m_wave_channel->WriteAUDHIGH(value); break;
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
        case 0x10: m_noise_channel->WriteAUDLEN(value); break;
        case 0x11: m_noise_channel->WriteAUDENV(value); break;
        case 0x12: m_noise_channel->WriteAUDPOLY(value); break;
        case 0x13: m_noise_channel->WriteAUDGO(value); break;
        default: ;
        }
    }

    uint8_t APU::Read(const uint16_t address) const
    {
        if (globals::WAVE_PATTERN_RAM.Contains(address))
        {
            return m_wave_channel->ReadWaveRAM()[address - globals::WAVE_PATTERN_RAM.m_start];
        }

        switch (address)
        {
        case 0x00: return m_pulse_channel1->ReadAUDSWEEP();
        case 0x01: return m_pulse_channel1->ReadAUDLEN();
        case 0x02: return m_pulse_channel1->ReadAUDENV();
        case 0x03: return m_pulse_channel1->ReadAUDLOW();
        case 0x04: return m_pulse_channel1->ReadAUDHIGH();
        case 0x06: return m_pulse_channel2->ReadAUDLEN();
        case 0x07: return m_pulse_channel2->ReadAUDENV();
        case 0x08: return m_pulse_channel2->ReadAUDLOW();
        case 0x09: return m_pulse_channel2->ReadAUDHIGH();
        case 0x0A: return m_wave_channel->ReadAUDENA();
        case 0x0B: return m_wave_channel->ReadAUDLEN();
        case 0x0C: return m_wave_channel->ReadAUDLEVEL();
        case 0x0D: return m_wave_channel->ReadAUDLOW();
        case 0x0E: return m_wave_channel->ReadAUDHIGH();
        case 0x14: return AUDVOL.ReadWord();
        case 0x15: return AUDTERM.ReadWord();
        case 0x16: return AUDENA.ReadWord() | 0x70 |
            (m_noise_channel->IsEnabled() ? 0x8 : 0) |
            (m_wave_channel->IsEnabled() ? 0x4 : 0) |
            (m_pulse_channel2->IsEnabled() ? 0x2 : 0) |
            (m_pulse_channel1->IsEnabled() ? 0x1 : 0);
        case 0x10: return m_noise_channel->ReadAUDLEN();
        case 0x11: return m_noise_channel->ReadAUDENV();
        case 0x12: return m_noise_channel->ReadAUDPOLY();
        case 0x13: return m_noise_channel->ReadAUDGO();
        default: return globals::GARBAGE;
        }
    }

    void APU::ClearRegisters()
    {
        AUDVOL.WriteWord(0);
        AUDTERM.WriteWord(0);

        m_pulse_channel1->ResetRegisters();
        m_pulse_channel2->ResetRegisters();
        m_wave_channel->ResetRegisters();
        m_noise_channel->ResetRegisters();
    }

    std::pair<float, float> APU::MixChannels() const
    {
        std::pair<float, float> lr {0.0f, 0.0f};

        float channel1 = 0.0f;
        if (m_master_channel1_enabled)
            channel1 = m_pulse_channel1->Mix();

        float channel2 = 0.0f;
        if (m_master_channel2_enabled)
            channel2 = m_pulse_channel2->Mix();

        float channel3 = 0.0f;
        if (m_master_channel3_enabled)
            channel3 = m_wave_channel->Mix();

        float channel4 = 0.0f;
        if (m_master_channel4_enabled)
            channel4 = m_noise_channel->Mix();

        if (GetBit(AUDTERM.ReadWord(), 4))
            lr.first += channel1;
        if (GetBit(AUDTERM.ReadWord(), 0))
            lr.second += channel1;
        if (GetBit(AUDTERM.ReadWord(), 5))
            lr.first += channel2;
        if (GetBit(AUDTERM.ReadWord(), 1))
            lr.second += channel2;
        if (GetBit(AUDTERM.ReadWord(), 6))
            lr.first += channel3;
        if (GetBit(AUDTERM.ReadWord(), 2))
            lr.second += channel3;
        if (GetBit(AUDTERM.ReadWord(), 7))
            lr.first += channel4;
        if (GetBit(AUDTERM.ReadWord(), 3))
            lr.second += channel4;

        return lr;
    }

    float APU::HighPass(const float in)
    {
        const float out = in - m_capacitor;
        m_capacitor = in - out * 0.999958f;
        return out;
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
