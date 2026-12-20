#pragma once
#include <cstdint>
#include <iostream>

#include "InterruptController.hpp"
#include "DMG/Info.hpp"

namespace dmg
{
    class SerialPort
    {
    public:
        explicit SerialPort(InterruptController& interrupt_controller);
        ~SerialPort() = default;

        void Update();

        void Reset();

        void CaptureSerialOutput(bool value);
        [[nodiscard]] const std::string& GetSerialOutput() const;

        void WriteSB(uint8_t value);
        [[nodiscard]] uint8_t ReadSB() const;

        void WriteSC(uint8_t value);
        [[nodiscard]] uint8_t ReadSC() const;

        [[nodiscard]] SerialPortInfo GetSerialPortInfo() const;
    private:
        [[nodiscard]] bool IsTransferEnabled() const;
        [[nodiscard]] bool IsInternalClock() const;
        void EndTransfer();

        static constexpr uint32_t TRANSFER_FREQUENCY = 512;

        uint8_t m_transfer_progress = 0;
        uint32_t m_serial_cycles = 0;

        uint8_t SB = 0;
        uint8_t SC = 0x7E;

        bool m_capture_serial_output = false;
        std::string m_serial_output {};

        InterruptController& m_interrupt_controller;
    };

}
