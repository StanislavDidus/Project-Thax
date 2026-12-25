#pragma once

#include <mutex>

#include "miniaudio.h"
#include "DMG/Utils/DMGError.hpp"
#include "DMG/DMG.hpp"

namespace dmg
{
    struct AudioContext
    {
        std::unique_ptr<ma_device> device {};
    };

    inline void DataCallback(ma_device* device, void* output, const void* /*input*/, ma_uint32 frame_count)
    {
        auto* dmg = static_cast<DMG*>(device->pUserData);
        auto stream = static_cast<float*>(output);
        for (ma_uint32 i = 0; i < frame_count; ++i)
        {
            auto [l, r] = dmg->PopAudioSample();

            stream[i * 2] = l;
            stream[i * 2 + 1] = r;
        }
    }

    inline AudioContext InitializeAudio(DMG& dmg)
    {
        ma_device_config config = ma_device_config_init(ma_device_type_playback);
        config.playback.format = ma_format_f32;
        config.playback.channels = 2;
        config.sampleRate = 44100;
        config.dataCallback = DataCallback;
        config.pUserData = &dmg;

        AudioContext audio_context {};
        audio_context.device = std::make_unique<ma_device>();

        if (ma_device_init(nullptr, &config, audio_context.device.get()) != MA_SUCCESS)
        {
            throw DMGError{"Could not initialize audio device."};
        }


        ma_device_start(audio_context.device.get());

        return audio_context;
    }

    inline void DestroyAudio(AudioContext& audio_context)
    {
        ma_device_uninit(audio_context.device.get());
    }
}
