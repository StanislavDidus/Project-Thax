#pragma once
#include <optional>

#include "imfilebrowser.h"

namespace dmg
{
    class FileBrowser
    {
    public:
        FileBrowser(std::optional<ImGuiFileBrowserFlags_> flags, const std::string& title, const std::vector<std::string>& filters)
        {
            if (flags.has_value())
                m_file_browser = ImGui::FileBrowser{flags.value()};
            m_file_browser.SetTitle(title);
            m_file_browser.SetTypeFilters(filters);
        }
        ~FileBrowser() = default;

        void Open()
        {
            m_file_browser.Open();
        }

        void Display()
        {
            m_file_browser.Display();
        }


        [[nodiscard]] bool HasSelected() const
        {
            return m_file_browser.HasSelected();
        }

        [[nodiscard]] std::filesystem::path GetSelected() const
        {
            return m_file_browser.GetSelected();
        }

        void ClearSelected()
        {
            m_file_browser.ClearSelected();
        }

    private:
        ImGui::FileBrowser m_file_browser;
    };

}
