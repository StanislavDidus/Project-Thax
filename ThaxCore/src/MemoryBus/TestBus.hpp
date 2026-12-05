#pragma once
#include <array>

#include "Bus.hpp"

#include "../InternalGlobals.hpp"
#include "DMG/ExternalGlobals.hpp"

namespace dmg
{
    class TestBus : public Bus
    {
    public:
        TestBus() = default;
        ~TestBus() override = default;

        void Reset() override;

        [[nodiscard]] uint8_t Read(uint16_t address) const override;
        void Write(uint16_t address, uint8_t value) override;

        [[nodiscard]] bool IsDmaActive() const override;
    private:
        std::array<uint8_t, globals::RAM_SIZE> m_data {};
    };
}
