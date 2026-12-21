#include "imgui.h"
#include "UI.hpp"

namespace dmg
{
    void DrawControlWindow(UIContext& ui_context)
    {
        auto& dmg = *ui_context.dmg;
        auto& config = *ui_context.config;

        if (ui_context.show_control_menu)
        {
            if (ImGui::Begin("Control", &ui_context.show_control_menu))
            {
                DisableIf(dmg.GetState() != DMG::PlayState::PAUSE,[&dmg]
                {
                    static int instruction_skip = 1;
                    char label[128];
                    sprintf(label, "Step Instructions");
                    if (ImGui::Button(label))
                    {
                        for (int i = 0; i < instruction_skip; ++i)
                            dmg.StepInstruction();
                    }

                    ImGui::SameLine();
                    ImGui::PushItemWidth(150.0f);
                    if (ImGui::InputInt("##anything1", &instruction_skip))
                    {
                        if (instruction_skip < 0) instruction_skip = 0;
                    }

                    static int frame_skip = 1;
                    char label_1[128];
                    sprintf(label_1, "Step Frames");
                    if (ImGui::Button(label_1))
                    {
                        dmg.StepFrame();
                    }

                    ImGui::SameLine();
                    ImGui::PushItemWidth(150.0f);
                    if (ImGui::InputInt("##anything2", &frame_skip))
                    {
                        if (frame_skip < 0) frame_skip = 0;
                    }
                });
            }
            ImGui::End();
        }
    }
}