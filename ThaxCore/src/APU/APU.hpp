#pragma once
#include <mutex>
#include <queue>

#include "../CPU/Registers/TwoByteRegister.hpp"
#include "DMG/Info.hpp"

namespace dmg
{
    class NoiseChannel;
    class WaveChannel;
    class Mixer;
    class Channel;
    class PulseChannel;

    class APU
    {
    public:
        APU();
        ~APU();

        void Reset();

        void StartFrame();
        void EndFrame();
        void Update();
        void TickDIV();

        void SetMixer(const std::shared_ptr<Mixer>& mixer);
        std::pair<float, float> PopAudioSample();

        void EnableChannel(uint8_t mask);

        [[nodiscard]] APUInfo GetAPUInfo() const;

        void Write(uint16_t address, uint8_t value);
        [[nodiscard]] uint8_t Read(uint16_t address) const;
    private:
        void ClearRegisters();
        [[nodiscard]] uint16_t GetChannel3Period() const;

        [[nodiscard]] std::pair<float, float> MixChannels() const;
        [[nodiscard]] float HighPass(float in);

        [[nodiscard]] bool IsAudioOn() const;
        [[nodiscard]] float GetLeftVolumeScale() const;
        [[nodiscard]] float GetRightVolumeScale() const;

        //void Channel1Trigger();

        bool m_master_channel1_enabled = true;
        bool m_master_channel2_enabled = true;
        bool m_master_channel3_enabled = true;
        bool m_master_channel4_enabled = true;

        std::unique_ptr<PulseChannel> m_pulse_channel1 {};
        std::unique_ptr<PulseChannel> m_pulse_channel2 {};
        std::unique_ptr<WaveChannel> m_wave_channel {};
        std::unique_ptr<NoiseChannel> m_noise_channel {};

        uint8_t DIV_APU = 0;
        double m_sample_counter = 0;

        bool m_stream_started = false;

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

        std::mutex m {};

        std::shared_ptr<Mixer> m_mixer {};

        static constexpr uint8_t CHANNEL1 = 1 << 0;
        static constexpr uint8_t CHANNEL2 = 1 << 1;
        static constexpr uint8_t CHANNEL3 = 1 << 2;
        static constexpr uint8_t CHANNEL4 = 1 << 3;
    };
}
