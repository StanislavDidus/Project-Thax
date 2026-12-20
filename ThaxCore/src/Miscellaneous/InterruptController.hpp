#pragma once

#include <cstdint>
#include <optional>

#include "DMG/Info.hpp"

namespace dmg
{
    class InterruptController
    {
    public:
        InterruptController();
        ~InterruptController() = default;

        void Reset();

        void WriteIF(uint8_t value);
        void WriteIE(uint8_t value);

        [[nodiscard]] uint8_t ReadIF() const;
        [[nodiscard]] uint8_t ReadIE() const;

        void SetIF(uint8_t value);

        void ResetIF(uint8_t value);

        [[nodiscard]] std::optional<uint8_t> GetPendingInterrupt() const;

        [[nodiscard]] bool IsInterruptPending() const;

        [[nodiscard]] InterruptControllerInfo GetInterruptControllerInfo() const;

        static constexpr uint8_t VBLANK = 0b1;
        static constexpr uint8_t LCD    = 0b10;
        static constexpr uint8_t Timer  = 0b100;
        static constexpr uint8_t Serial = 0b1000;
        static constexpr uint8_t Joypad = 0b10000;
    private:
        uint8_t IF = 0;
        uint8_t IE = 0;
    };
}
