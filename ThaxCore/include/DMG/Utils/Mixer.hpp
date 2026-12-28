#pragma once

namespace dmg
{
    class Mixer
    {
    public:
        Mixer() = default;
        virtual ~Mixer() = 0;
        virtual void StartStream() = 0;
        virtual void EndStream() = 0;
    };

    inline Mixer::~Mixer() = default;
}
