#pragma once
#include <mutex>
#include <queue>

#include "../CPU/Registers/TwoByteRegister.hpp"

namespace dmg
{
    class APU
    {
    public:
        APU() = default;
        ~APU() = default;

        void Reset();

        void Update();
        void TickDIV();

        std::pair<float, float> PopAudioSample();

        void Write(uint16_t address, uint8_t value);
        [[nodiscard]] uint8_t Read(uint16_t address) const;
    private:
        void ClearRegisters();
        [[nodiscard]] uint16_t GetChannel3Period() const;

        void StepChannel3();
        [[nodiscard]] std::pair<float, float> MixChannels() const;
        [[nodiscard]] float HighPass(float in);

        [[nodiscard]] bool IsChannel3DACEnabled() const;
        [[nodiscard]] bool IsChannel3Enabled() const;
        [[nodiscard]] bool IsAudioOn() const;
        [[nodiscard]] float GetLeftVolumeScale() const;
        [[nodiscard]] float GetRightVolumeScale() const;

        uint8_t DIV_APU = 0;
        double m_sample_counter = 0;

        std::queue<std::pair<float,float>> m_samples_buffer {};

        std::pair<float, float> m_accumulator {};
        std::pair<float, float> m_cached_sample {};
        int m_accumulator_count = 0;
        float m_capacitor = 0.0;

        // General registers
        TwoByteRegister AUDVOL {};
        TwoByteRegister AUDTERM {};
        TwoByteRegister AUDENA {};

        // Channel 3
        TwoByteRegister AUD3ENA {};
        TwoByteRegister AUD3LEN {};
        TwoByteRegister AUD3LEVEL {};
        TwoByteRegister AUD3LOW {};
        TwoByteRegister AUD3HIGH {};
        bool m_channel3_enabled = false;
        unsigned int m_channel3_length = 0;
        unsigned int m_channel3_counter = 0;
        unsigned int m_sample_index = 0;
        uint8_t m_channel3_buffer = 0;

        std::array<uint8_t, globals::WAVE_PATTERN_RAM.m_size> m_wave_pattern_ram {};

        std::mutex m {};
    };
}
