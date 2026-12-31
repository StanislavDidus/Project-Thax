#pragma once
#include "Channel.hpp"
#include "../CPU/Registers/ByteRegister.hpp"

namespace dmg
{
    class NoiseChannel : public Channel
    {
    public:
        NoiseChannel() = default;
        ~NoiseChannel() override = default;

        void Step() override;
        float Mix() override;
        void Reset() override;
        void ResetRegisters() override;
        [[nodiscard]] bool IsEnabled() const override;

        void TickLength() override;
        void TickEnvelope() override;

        void WriteAUDLEN(uint8_t value);
        void WriteAUDENV(uint8_t value);
        void WriteAUDPOLY(uint8_t value);
        void WriteAUDGO(uint8_t value);

        [[nodiscard]] uint8_t ReadAUDLEN() const;
        [[nodiscard]] uint8_t ReadAUDENV() const;
        [[nodiscard]] uint8_t ReadAUDPOLY() const;
        [[nodiscard]] uint8_t ReadAUDGO() const;
    private:
        void Trigger();
        [[nodiscard]] unsigned int GetEnvelopePace() const;
        [[nodiscard]] bool IsDACEnabled() const;
        [[nodiscard]] unsigned int GetPeriod() const;
        [[nodiscard]] bool IsShortMode() const;

        ByteRegister AUDLEN {};
        ByteRegister AUDENV {};
        ByteRegister AUDPOLY {};
        ByteRegister AUDGO {};

        unsigned int m_length = 0;
        unsigned int m_envelope_timer = 0;
        unsigned int m_volume = 0;
        unsigned int m_buffer = 0;
        unsigned int m_counter = 0.0;
        unsigned int m_period = 0;
        bool m_enabled = false;
        uint16_t LFSR = 0;
    };
}
