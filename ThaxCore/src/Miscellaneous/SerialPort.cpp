#include "SerialPort.hpp"
#include "Precompiled.hpp"

dmg::SerialPort::SerialPort(InterruptController& interrupt_controller)
    : m_interrupt_controller(interrupt_controller)
{
    Reset();
}

void dmg::SerialPort::Update()
{
    if (IsTransferEnabled() && IsInternalClock())
    {
        m_serial_cycles += 4;
        while (m_serial_cycles >= TRANSFER_FREQUENCY)
        {
            // When the transfer just started and debug mode is enabled we can print put the contents of the Serial Buffer
            if constexpr (PRINT_SERIAL_PORT)
            {
                if (m_transfer_progress == 0)
                    std::cout << SB;
            }

            if (m_capture_serial_output)
                if (m_transfer_progress == 0)
                    m_serial_output += static_cast<char>(SB);

            m_serial_cycles -= TRANSFER_FREQUENCY;
            constexpr uint8_t income_bit = 0;
            SB = SB << 1 | income_bit; // Shift out the first bit and add the income bit
            m_transfer_progress++;

            if (m_transfer_progress >= 8)
            {
                EndTransfer();
                m_transfer_progress = 0;
                m_interrupt_controller.SetIF(InterruptController::Serial);
            }
        }
    }
}

void dmg::SerialPort::Reset()
{
    SB = 0;
    SC = 0x7E;
}

void dmg::SerialPort::CaptureSerialOutput(const bool value)
{
    m_capture_serial_output = value;
}

const std::string& dmg::SerialPort::GetSerialOutput() const
{
    return m_serial_output;
}

void dmg::SerialPort::WriteSB(const uint8_t value)
{
    SB = value;
}

uint8_t dmg::SerialPort::ReadSB() const
{
    return SB;
}

void dmg::SerialPort::WriteSC(const uint8_t value)
{
    SC = value;
}

uint8_t dmg::SerialPort::ReadSC() const
{
    return SC;
}

dmg::SerialPortInfo dmg::SerialPort::GetSerialPortInfo() const
{
    return SerialPortInfo
    {
        .SB = ReadSB(),
        .SC = ReadSC()
    };
}

bool dmg::SerialPort::IsTransferEnabled() const
{
    return GetBit(SC, 7);
}

bool dmg::SerialPort::IsInternalClock() const
{
    return GetBit(SC, 0);
}

void dmg::SerialPort::EndTransfer()
{
    SetBit(SC, 7, 0);
}
