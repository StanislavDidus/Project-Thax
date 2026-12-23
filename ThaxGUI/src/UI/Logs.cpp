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
                if (ImGui::Button("Clear"))
                {
                    ui_context.sink->ClearLogs();
                }

                ImGui::SameLine();

                static bool log_all = false;
                static bool log_trace = false;
                static bool log_info = false;
                static bool log_warnings = true;
                static bool log_errors = true;
                if (ImGui::BeginPopup("Options"))
                {
                    ImGui::Checkbox("All", &log_all);
                    ImGui::Checkbox("Trace", &log_trace);
                    ImGui::Checkbox("Info", &log_info);
                    ImGui::Checkbox("Warnings", &log_warnings);
                    ImGui::Checkbox("Errors", &log_errors);
                    ImGui::EndPopup();
                }

                if (ImGui::Button("Options"))
                    ImGui::OpenPopup("Options");

                const auto& logs = ui_context.sink->GetLogs();
                for (const auto& log : logs)
                {
                    switch (log.log_level)
                    {
                    case LogLevel::TRACE:
                        if (log_all || log_trace)
                        {
                            ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(25, 25, 185, 100));
                            ImGui::TextUnformatted(log.message.c_str());
                            ImGui::PopStyleColor();
                        }
                        break;
                    case LogLevel::INFO:
                        if (log_all || log_info)
                            ImGui::TextUnformatted(log.message.c_str());
                        break;
                    case LogLevel::WARN:
                        if (log_all || log_warnings)
                        {
                            ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(230, 175, 50, 100));
                            ImGui::TextUnformatted(log.message.c_str());
                            ImGui::PopStyleColor();
                        }
                        break;
                    case LogLevel::ERR:
                        if (log_all || log_errors)
                        {
                            ImGui::PushStyleColor(ImGuiCol_Text, IM_COL32(190, 30, 35, 100));
                            ImGui::TextUnformatted(log.message.c_str());
                            ImGui::PopStyleColor();
                        }
                        break;
                    }
                }
            }
            ImGui::End();
        }
    }
}