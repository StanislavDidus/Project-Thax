#pragma once
#include <cstdint>

namespace dmg
{
    class Bus;
    class PPU;

    class DMAController
    {
    public:
        explicit DMAController(Logger& logger);
        ~DMAController() = default;

        void Reset();

        [[nodiscard]] bool IsActive() const;
        void Initialize(const std::shared_ptr<Bus>& bus);
        void Update();

        void Write(uint8_t value);
        void WriteDontStartTransfer(uint8_t value);
        [[nodiscard]] uint8_t Read() const;
    private:
        void StartDMATransfer();

        Logger& m_logger;

        uint8_t m_data = 0;
        bool m_active = false;
        bool m_delay = false;
        bool m_start = false;
        uint8_t m_progress = 0;
        uint8_t m_source = 0;

        std::weak_ptr<Bus> m_bus {};
    };
}
