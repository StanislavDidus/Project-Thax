#pragma once
#include <array>

#include "Bus.hpp"
#include "../InternalGlobals.hpp"

namespace dmg
{
    struct BusEvent
    {
        uint16_t address = 0;
        uint8_t data = 0;
        bool read = false;
        bool write = false;
    };

    class TestBus : public Bus
    {
    public:
        TestBus() = default;
        ~TestBus() override = default;

        void Clear() override;

        [[nodiscard]] uint8_t Read(uint16_t address) const override;
        void Write(uint16_t address, uint8_t value) override;
        void Idle() override;
    private:
        std::array<uint8_t, globals::RAM_SIZE> m_data {};
        std::vector<BusEvent> m_bus_events {};
    };
}
