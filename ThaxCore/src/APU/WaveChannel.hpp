#pragma once
#include <array>

#include "Channel.hpp"
#include "../CPU/Registers/ByteRegister.hpp"

namespace dmg
{
    class WaveChannel : public Channel
    {
    public:
        WaveChannel() = default;
        ~WaveChannel() override = default;

        void Step() override;
        float Mix() override;
        void Reset() override;
        void ResetRegisters() override;
        [[nodiscard]] bool IsEnabled() const override;

        void TickLength() override;

        void WriteWaveRAM(uint8_t index, uint8_t value);
        void WriteAUDLEN(uint16_t value);
        void WriteAUDLEVEL(uint16_t value);
        void WriteAUDENA(uint16_t value);
        void WriteAUDLOW(uint16_t value);
        void WriteAUDHIGH(uint16_t value);

        [[nodiscard]] const std::array<uint8_t, globals::WAVE_PATTERN_RAM.m_size>& ReadWaveRAM() const;
        [[nodiscard]] uint8_t ReadAUDLEN() const;
        [[nodiscard]] uint8_t ReadAUDLEVEL() const;
        [[nodiscard]] uint8_t ReadAUDENA() const;
        [[nodiscard]] uint8_t ReadAUDLOW() const;
        [[nodiscard]] uint8_t ReadAUDHIGH() const;
    private:
        [[nodiscard]] uint16_t GetChannel3Period() const;
        [[nodiscard]] bool IsChannel3DACEnabled() const;
        [[nodiscard]] bool IsChannel3Enabled() const;

        ByteRegister AUD3ENA {};
        ByteRegister AUD3LEN {};
        ByteRegister AUD3LEVEL {};
        ByteRegister AUD3LOW {};
        ByteRegister AUD3HIGH {};
        bool m_channel3_enabled = false;
        unsigned int m_channel3_length = 0;
unsigned int m_channel3_counter = 0;
        unsigned int m_sample_index = 0;
        uint8_t m_channel3_buffer = 0;

        std::array<uint8_t, globals::WAVE_PATTERN_RAM.m_size> m_wave_pattern_ram {};
    };
}
