#pragma once

namespace dmg
{
    class Channel
    {
    public:
        Channel() = default;
        virtual ~Channel() = default;

        virtual void Step() = 0;
        virtual float Mix() = 0;
        virtual void Reset() = 0;
        virtual void ResetRegisters() = 0;
        [[nodiscard]] virtual bool IsEnabled() const = 0;

        virtual void TickSweep() {}
        virtual void TickEnvelope() {}
        virtual void TickLength() {}
    };
}
