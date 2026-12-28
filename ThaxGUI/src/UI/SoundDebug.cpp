#include "imgui.h"
#include "UI.hpp"

namespace dmg
{
    void DrawSoundDebugWindow(UIContext& ui_context)
    {
        if (ui_context.show_sound_debug)
        {
            if (ImGui::Begin("Sound", &ui_context.show_sound_debug))
            {
                auto& config = *ui_context.config;
                ImGui::Checkbox("Channel 1", &config.channel1);
                ImGui::Checkbox("Channel 2", &config.channel2);
                ImGui::Checkbox("Channel 3", &config.channel3);
                ImGui::Checkbox("Channel 4", &config.channel4);
            }
            ImGui::End();
        }
    }
}