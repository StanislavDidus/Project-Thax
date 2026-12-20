#include "Precompiled.hpp"
#include "DMAController.hpp"

#include "MemoryBus/Bus.hpp"

namespace dmg
{
    DMAController::DMAController(Logger& logger)
        : m_logger(logger)
    {
        Reset();
    }

    void DMAController::Initialize(const std::shared_ptr<Bus>& bus)
    {
        m_bus = bus;
    }
    void DMAController::Reset()
    {
        m_data = 0xFF;
        m_active = false;
        m_delay = false;
        m_start = false;
        m_source = 0;
        m_progress = 0;
    }

    bool DMAController::IsActive() const
    {
        return m_active;
    }

    void DMAController::Write(const uint8_t value)
    {
        m_data = value;
        StartDMATransfer();
    }

    void DMAController::WriteDontStartTransfer(const uint8_t value)
    {
        m_data = value;
    }

    uint8_t DMAController::Read() const
    {
        return m_data;
    }

    void DMAController::StartDMATransfer()
    {
        m_delay = true;
    }

    void DMAController::Update()
    {
        if (m_active && m_progress == 160)
            m_active = false;

        if (m_delay)
        {
            m_delay = false;
            m_start = true;
        }
        else
        {
            if (m_start)
            {
                m_start = false;
                m_active = true;
                m_progress = 0;
                m_source = m_data;
                if (m_source == 0xFE) m_source = 0xDE;
                if (m_source == 0xFF) m_source = 0xDF;
            }
        }

        if (!m_active) return;

        constexpr uint16_t destination = 0xFE00;

        if (m_bus.expired()) return;
        const auto bus = m_bus.lock();

        const uint8_t data = bus->Read(m_source * 0x100 + m_progress);
        bus->Write(destination + m_progress, data);
        m_progress++;
    }
}
