#pragma once
#include "Channel.hpp"
#include "CPU/Registers/ByteRegister.hpp"
#include "CPU/Registers/TwoByteRegister.hpp"

namespace dmg
{
    class PulseChannel : public Channel
    {
    public:
        PulseChannel() = default;
        ~PulseChannel() override = default;

        void Step() override;
        float Mix() override;
        void Reset() override;
        void ResetRegisters() override;
        [[nodiscard]] bool IsEnabled() const override;

        void TickSweep() override;
        void TickEnvelope() override;
        void TickLength() override;

        void WriteAUDSWEEP(uint16_t value);
        void WriteAUDLEN(uint16_t value);
        void WriteAUDENV(uint16_t value);
        void WriteAUDLOW(uint16_t value);
        void WriteAUDHIGH(uint16_t value);

        [[nodiscard]] uint8_t ReadAUDSWEEP() const;
        [[nodiscard]] uint8_t ReadAUDLEN() const;
        [[nodiscard]] uint8_t ReadAUDENV() const;
        [[nodiscard]] uint8_t ReadAUDLOW() const;
        [[nodiscard]] uint8_t ReadAUDHIGH() const;
    private:
        void Trigger();
        [[nodiscard]] unsigned int GetPeriod() const;
        [[nodiscard]] unsigned int GetSweepPace() const;
        [[nodiscard]] unsigned int GetSweepIndividualStep() const;
        [[nodiscard]] unsigned int GetWaveDuty() const;
        [[nodiscard]] bool IsChannel1DACEnabled() const;
        [[nodiscard]] unsigned int GetEnvelopePace() const;

        ByteRegister AUDSWEEP {};
        ByteRegister AUDLEN {};
        ByteRegister AUDENV {};
        ByteRegister AUDLOW {};
        ByteRegister AUDHIGH {};
        unsigned int m_length = 0;
        bool m_enabled = false;
        unsigned int m_period_divider = 0;
        unsigned int m_volume = 0;
        unsigned int m_shadow_register = 0;
        unsigned int m_envelope_timer = 0;
        unsigned int m_sweep_timer = 0;
        bool m_sweep_enabled = false;
        unsigned int m_sweep_pace = 0;
        unsigned int m_counter = 0;
        uint8_t m_buffer = 0;
        unsigned int m_duty_counter = 0;

        static constexpr uint8_t WAVEFORMS[4][16] {
            {1,1,1,1,1,1,1,0},
            {0,1,1,1,1,1,1,0},
            {0,1,1,1,1,0,0,0},
            {1,0,0,0,0,0,0,1}
        };
    };
}
