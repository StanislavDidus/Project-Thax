#include "InterruptController.hpp"
#include "Precompiled.hpp"

namespace dmg
{
    InterruptController::InterruptController()
    {
        Reset();
    }

    void InterruptController::Reset()
    {
        IF = 0xE1;
        IE = 0;
    }

    void InterruptController::WriteIF(const uint8_t value)
    {
        IF = value;
    }

    void InterruptController::WriteIE(const uint8_t value)
    {
        IE = value;
    }

    uint8_t InterruptController::ReadIF() const
    {
        // Lower 5 bits represent interrupts, other 3 always return 1
        return IF | 0b11100000;
    }

    uint8_t InterruptController::ReadIE() const
    {
        return IE;
    }

    void InterruptController::SetIF(const uint8_t value)
    {
        IF |= value;
    }

    void InterruptController::ResetIF(const uint8_t value)
    {
        IF &= ~value;
    }

    std::optional<uint8_t> InterruptController::GetPendingInterrupt() const
    {
        for (int i = 0; i < 5; ++i)
        {
            if (GetBit(IF, i) && GetBit(IE, i))
            {
                return 1 << i;
            }
        }

        return std::nullopt;
    }

    bool InterruptController::IsInterruptPending() const
    {
        return IF & IE & 0x1F;
    }

    InterruptControllerInfo InterruptController::GetInterruptControllerInfo() const
    {
        return InterruptControllerInfo
        {
            .IF = IF,
            .IE = IE
        };
    }
}
