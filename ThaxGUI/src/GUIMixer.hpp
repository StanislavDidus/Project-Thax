#pragma once
#include "miniaudio.h"
#include "DMG/Utils/Mixer.hpp"

namespace dmg
{
    class GUIMixer : public Mixer
    {
    public:
        explicit GUIMixer(ma_device& device)
            : m_device(device) {}
        ~GUIMixer() override = default;

        void StartStream() override
        {
            if (ma_device_is_started(&m_device)) return;

            const ma_result r = ma_device_start(&m_device);

            if (r != MA_SUCCESS)
                std::cerr << "Could not start device: " << ma_result_description(r) << std::endl;
        }
        void EndStream() override
        {
            if (!ma_device_is_started(&m_device)) return;

            const ma_result r = ma_device_stop(&m_device);

            if (r != MA_SUCCESS)
                std::cerr << "Could not stop device: " << ma_result_description(r) << std::endl;
        }
    private:
        ma_device& m_device;
    };
}