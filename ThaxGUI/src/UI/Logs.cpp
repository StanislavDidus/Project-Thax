#include "imgui.h"
#include "UI.hpp"

namespace dmg
{
    void DrawLogs(UIContext& ui_context)
    {
        if (ui_context.show_logs)
        {
            if (ImGui::Begin("Logs", &ui_context.show_logs))
            {
                /*if (ImGui::Button("Clear"))
                {
                    dmg.GetLogger().ClearLogs();
                }

                ImGui::SameLine();

                static bool log_all = false;
                static bool log_info = false;
                static bool log_warnings = true;
                static bool log_errors = true;
                if (ImGui::BeginPopup("Options"))
                {
                    ImGui::Checkbox("All", &log_all);
                    ImGui::Checkbox("Info", &log_info);
                    ImGui::Checkbox("Warnings", &log_warnings);
                    ImGui::Checkbox("Errors", &log_errors);
                    ImGui::EndPopup();
                }

                if (ImGui::Button("Options"))
                    ImGui::OpenPopup("Options");

                const auto& logs = dmg.GetLogger().GetLogs();
                for (const auto& log : logs)
                {
                    switch (log.GetType())
                    {
                    case Log::Type::INFO:
                        if (log_all || log_info)
                            ImGui::TextUnformatted(log.GetText().c_str());
                        break;
                    case Log::Type::WARN:
                        if (log_all || log_warnings)
                        {
                            ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(230, 175, 50, 100));
                            ImGui::TextUnformatted(log.GetText().c_str());
                            ImGui::PopStyleColor();
                        }
                        break;
                    case Log::Type::ERR:
                        if (log_all || log_errors)
                        {
                            ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(190, 30, 35, 100));
                            ImGui::TextUnformatted(log.GetText().c_str());
                            ImGui::PopStyleColor();
                        }
                        break;
                    }
                }*/
            }
            ImGui::End();
        }
    }
}