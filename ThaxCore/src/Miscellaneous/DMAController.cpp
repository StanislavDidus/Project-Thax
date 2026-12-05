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
        m_data = 0;
        m_dma_active = false;
        m_dma_delay = false;
        m_dma_progress = 0;
    }

    bool DMAController::IsActive() const
    {
        return m_dma_active;
    }

    void DMAController::Write(const uint8_t value)
    {
        m_data = value;
        StartDMATransfer();
    }

    uint8_t DMAController::Read() const
    {
        return m_data;
    }

    void DMAController::StartDMATransfer()
    {
        m_dma_delay = true;
    }

    void DMAController::Update()
    {
        if (m_dma_delay)
        {
            m_dma_delay = false;
            m_dma_active = true;
            m_dma_progress = 0;
            m_dma_source = m_data;
            if (m_dma_source == 0xFE) m_dma_source = 0xDE;
            if (m_dma_source == 0xFF) m_dma_source = 0xDF;
            return;
        }

        if (!m_dma_active) return;

        constexpr uint16_t destination = 0xFE00;
        constexpr uint8_t size = 160;

        if (m_bus.expired()) return;
        const auto bus = m_bus.lock();

        const uint8_t data = bus->Read(m_dma_source * 0x100 + m_dma_progress);
        bus->Write(destination + m_dma_progress, data);
        m_dma_progress++;
        if(m_dma_progress == size) m_dma_active = false;
    }
}
