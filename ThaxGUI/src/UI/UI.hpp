#pragma once

#include <functional>
#include <array>
#include <span>

#include "FileBrowser.hpp"
#include "GUISink.hpp"
#include "DMG/DMG.hpp"

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "imgui_memory_editor.h"
#include "IconsFontAwesome4.h"

#include "imfilebrowser.h"
#include "imgui_internal.h"
#include "Data/Data.hpp"

#include "Graphics/Graphics.hpp"

#include "imgui_stdlib.h"
#include "Styles.hpp"
#include "DMG/Utils/Paths.hpp"

namespace dmg
{
    struct UIContext
    {
    	DMG* dmg = nullptr;
    	DMGInfo* dmg_info = nullptr;
    	Config* config = nullptr;
    	GUISink* sink = nullptr;

        std::unique_ptr<ROMEntry> root_entry = nullptr;
    	std::filesystem::path state_path {};

    	bool show_vram_viewer = false;
    	bool show_memory_layout = false;
    	bool show_register_info = false;
    	bool show_control_menu = false;
    	bool show_logs = false;
    	bool show_sound_debug = false;
    	bool open_load_save_state = false;

    	bool show_settings = false;
    	bool show_roms = false;
    	bool show_sound = false;
    	bool show_themes = false;

    };

	inline void DisableIf(bool condition, const std::function<void()>& func)
	{
		if (condition) ImGui::BeginDisabled();

		func();

		if (condition) ImGui::EndDisabled();
	}

    inline void DrawTextInputField(const char* id, const std::string& title, const std::vector<std::string>& filters,
                                    const std::string& hint, std::filesystem::path& buffer, int flags = 0)
    {
        static std::unordered_map<ImGuiID, ImGui::FileBrowser> browsers;
        ImGui::PushID(id);
        const ImGuiID key = ImGui::GetID("browser");
        if (!browsers.contains(key))
        {
            browsers[key] = ImGui::FileBrowser{static_cast<unsigned int>(flags)};
            browsers[key].SetTitle(title);
            browsers[key].SetTypeFilters(filters);
        }

        ImGui::FileBrowser& browser = browsers[key];

        std::string b = buffer.string();
        if (ImGui::InputTextWithHint("##anything", hint.c_str(), &b, ImGuiInputTextFlags_ElideLeft))
            buffer = b;

        ImGui::SameLine();
        if (ImGui::Button("Open File Explorer"))
        {
            browser.Open();
        }

        browser.Display();

        if (browser.HasSelected())
        {
            std::filesystem::path path = browser.GetSelected();

            const std::string s = path.string();
            buffer = path.string();
            browser.ClearSelected();
        }

        ImGui::PopID();
    }

    UIContext InitializeImGui(const GraphicsContext& graphics_context);

	void InitializeImGuiTheme(Config& config);

    void StartImGuiFrame();

    void EndImGuiFrame();

    void DestroyImGui();

	void DrawImage(GLuint gl_texture, float width, float height);

    void DrawVRAMViewer(UIContext& context, unsigned int tiles_texture, unsigned int tilemap1_texture, unsigned int tilemap2_texture);

    void DrawLogs(UIContext& ui_context);

    void DrawCoreInfoWindow(UIContext& ui_context);

	void DrawControlWindow(UIContext& ui_context);

    void DrawMemoryWindow(UIContext& ui_context);

	void DrawSoundDebugWindow(UIContext& ui_context);

	inline int hex_char_to_val(char c) {
    	if (c >= '0' && c <= '9') return c - '0';
    	if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    	if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    	return 0;
    }

	inline void LaunchDMG(UIContext& ui_context)
	{
		auto& dmg = *ui_context.dmg;
		auto& config = *ui_context.config;
		if (config.bootrom_load_option == 1) dmg.LoadBootrom(config.bootrom_file);
		dmg.SetState(dmg::DMG::PlayState::PLAY);
	}

	inline void LoadROM(const std::filesystem::path& rom_path, UIContext& ui_context)
    {
		auto& dmg = *ui_context.dmg;
		auto& config = *ui_context.config;

    	dmg.LoadROM(rom_path);

    	bool save_found = false;
    	if (std::filesystem::exists(get_states_directory()))
    	{
    		for (const auto& file : std::filesystem::directory_iterator(get_states_directory()))
    		{
    			if (std::filesystem::is_directory(file)) continue;

    			auto file_name = file.path().filename().string();
    			std::string name {};
    			std::string checksum {};
    			bool slash = false;
    			for (const char c : file_name)
    			{
    				if (c == '-')
    				{
    					slash = true;
    					continue;
    				}
    				if (c == '.') break;

    				if (!slash)
    					name += c;
    				else
    					checksum += c;
    			}

    			// Convert hex checksum to an integer
    			uint16_t final_checksum = 0;
    			for (const char i : checksum)
    			{
    				final_checksum = (final_checksum << 4) | hex_char_to_val(i);
    			}

    			auto cartridge_info = dmg.GetDMGInfo().cartridge_info.value();
    			std::string game_name = cartridge_info.game_name;
    			uint16_t game_checksum = cartridge_info.global_checksum;

    			if (game_name == name && final_checksum == game_checksum)
    			{
    				save_found = true;
    				ui_context.state_path = file.path();
    				ui_context.open_load_save_state = true;
    			}
    		}
    	}

    	if (!save_found)
    	{
    		if (config.bootrom_load_option == 1) dmg.LoadBootrom(config.bootrom_file);
    		dmg.SetState(DMG::PlayState::PLAY);
    	}
    }

    inline void PrintEntry(ROMEntry* entry, ROMEntry** selected_rom_entry, UIContext& imgui_context)
    {
	    static int selected = 0;
	    static int i = 0;
	    if (!entry) return;

	    char label[128];

	    if (entry->is_directory && !entry->closed_directory)
	    	sprintf(label, ICON_FA_FOLDER_OPEN " %s", entry->name.c_str());
	    else if (entry->is_directory && entry->closed_directory)
	    	sprintf(label, ICON_FA_FOLDER " %s", entry->name.c_str());
	    else
	    	sprintf(label, ICON_FA_GAMEPAD " %s", entry->name.c_str());


    	ImGui::PushID(i);

	    if (ImGui::Selectable(label, selected == i, ImGuiSelectableFlags_SelectOnNav | ImGuiSelectableFlags_AllowDoubleClick))
	    {
	    	selected = i;
	    	*selected_rom_entry = entry;

	    	if (ImGui::IsMouseDoubleClicked(ImGuiMouseButton_Left))
	    	{
	    		if (entry->is_directory)
	    		{
	    			entry->closed_directory = !entry->closed_directory;
	    		}
	    		else if (!entry->is_directory)
	    		{
	    			LoadROM(entry->path, imgui_context);
	    		}
	    	}
	    }

	    ImGui::PopID();
	    ++i;

	    if (entry->is_directory && !entry->closed_directory)
	    {
	    	ImGui::Indent();
	    	for (const auto& child : entry->children)
	    	{
	    		PrintEntry(child.get(), selected_rom_entry, imgui_context);
	    	}
	    	ImGui::Unindent();
	    }
    }
    inline void DrawLibrary(UIContext& ui_context, const GLuint viewport_texture)
    {
	    if (ImGui::Begin("Library"))
	    {
	    	if (ui_context.dmg->GetState() == DMG::PlayState::IDLE)
	    	{
	    		static ROMEntry* selected_rom_entry = nullptr;
	    		if (ui_context.root_entry != nullptr)
	    		{
	    			for ( const auto& child : ui_context.root_entry->children )
	    			{
	    				PrintEntry(child.get(), &selected_rom_entry, ui_context);
	    			}
	    		}
	    	}
	    	else
	    	{
        		DrawImage(viewport_texture, globals::LCD_WIDTH, globals::LCD_HEIGHT);
	    	}
	    }
	    ImGui::End();
    }

	inline void DrawSettingsWindow(UIContext& ui_context)
	{
		auto& config = *ui_context.config;

		if (ui_context.show_settings)
		{
			if (ImGui::Begin("Settings", &ui_context.show_settings))
			{
				if (ImGui::BeginTabBar("##TabBar"))
				{
					ImGuiTabItemFlags_ flags = ui_context.show_roms ? ImGuiTabItemFlags_SetSelected : static_cast<ImGuiTabItemFlags_>(0);
					if (ImGui::BeginTabItem("Roms", nullptr, flags))
					{
						ui_context.show_roms = false;
						ImGui::SeparatorText("Select a path to your preferred rom folder");
						DrawTextInputField("1", "Select rom folder", {},
							"Select rom folder", config.rom_folder, ImGuiFileBrowserFlags_SelectDirectory);

						if (ImGui::Button("Search for ROMs"))
						{
							ui_context.root_entry = std::move(SearchROMs(config.rom_folder));
						}

						ImGui::SeparatorText("Load bootrom");
						static const char* items[] = {"Initialize without a bootrom", "Specify path to bootrom"};
						int& current_item = config.bootrom_load_option;
						ImGui::Combo("##combo", &current_item, items, IM_ARRAYSIZE(items));

						if (current_item == 1)
						{
							DrawTextInputField("2", "Select bootrom", {".gb"},
								"Select bootrom", config.bootrom_file, 0);
						}
						ImGui::EndTabItem();
					}

					flags = ui_context.show_themes ? ImGuiTabItemFlags_SetSelected : static_cast<ImGuiTabItemFlags_>(0);
					if (ImGui::BeginTabItem("Themes", nullptr, flags))
					{
						ui_context.show_themes = false;
						static const char* themes[] = {"Light (Default)", "Visual Studio Code Like"};
						int& current_theme = config.theme;
						if (ImGui::Combo("Choose a theme", &current_theme, themes, IM_ARRAYSIZE(themes)))
						{
							if (current_theme == 0)
							{
								SetupImGuiStyleWhite();
							}
							if (current_theme == 1)
							{
								SetupImGuiStyleGrey();
							}
						}
						ImGui::EndTabItem();
					}

					flags = ui_context.show_sound ? ImGuiTabItemFlags_SetSelected : static_cast<ImGuiTabItemFlags_>(0);
					if (ImGui::BeginTabItem("Sound", nullptr, flags))
					{
						ui_context.show_sound = false;
						static float volume = 100.0f;
						ImGui::SliderFloat("Master Volume", &volume, 0.0f, 100.0f);
						ImGui::EndTabItem();
					}
					ImGui::EndTabBar();
				}
			}
			ImGui::End();
		}
	}

    inline void DrawMain(UIContext& ui_context, GraphicsContext& graphics_context)
    {
		auto& dmg = *ui_context.dmg;
		auto& config = *ui_context.config;

    	static FileBrowser load_state_file_fb {std::nullopt, "Select save file", {".sna"}};
    	static FileBrowser load_rom_with_state_fb {std::nullopt, "Select ROM file", {".gb"}};
    	static FileBrowser load_rom_fb {std::nullopt, "Select ROM file", {".gb"}};
		static FileBrowser save_state_file_fb {ImGuiFileBrowserFlags_SelectDirectory, "Select folder to save state", {}};

	    if (ImGui::BeginMainMenuBar())
	    {
	    	if (ImGui::BeginMenu("System"))
	    	{
				if (ImGui::Button("Load ROM"))
				{
					load_rom_fb.Open();
				}

				if (ImGui::Button("Load State"))
				{
					load_state_file_fb.Open();
				}

	    		DisableIf(dmg.GetState() == DMG::PlayState::IDLE, [&dmg]
	    		{
	    			if (ImGui::Button("Save State"))
	    			{
	    				save_state_file_fb.Open();
	    			}
					if (ImGui::Button("Save State (Fast)"))
					{
						dmg.SaveStateFast();
					}
	    		});

	    		if (dmg.GetState() == DMG::PlayState::PLAY)
	    		{
	    			if (ImGui::Button("Pause"))
	    			{
	    				dmg.SetState(DMG::PlayState::PAUSE);
	    			}
	    		}
	    		else if (dmg.GetState() == DMG::PlayState::PAUSE)
	    		{
	    			if (ImGui::Button("Resume"))
	    			{
	    				dmg.SetState(DMG::PlayState::PLAY);
	    			}
	    		}
	    		else
	    		{
	    			ImGui::BeginDisabled(); ImGui::Button("Pause"); ImGui::EndDisabled();
	    		}

	    		DisableIf(dmg.GetState() == DMG::PlayState::IDLE, [&dmg]
				{
					if (ImGui::Button("Reset"))
						ImGui::OpenPopup("Close game");

	    			if (ImGui::BeginPopupModal("Close game", nullptr))
	    			{
						ImGui::TextWrapped("Are you sure you want to close this game?");

						static bool save_state = false;
						ImGui::Checkbox("Save current game state?", &save_state);

						if (ImGui::Button("Yes"))
						{
							if (save_state) dmg.SaveStateFast();
							dmg.Reset();
							ImGui::CloseCurrentPopup();
						}
	    				ImGui::SameLine();
						if (ImGui::Button("No"))
						{
							ImGui::CloseCurrentPopup();
						}
						ImGui::EndPopup();
					}
				});

	    		if (ImGui::Button("Exit"))
	    		{
                    glfwSetWindowShouldClose(graphics_context.window, true);
	    		}
	    		ImGui::EndMenu();
	    	}
	    	if (ImGui::BeginMenu("Settings"))
	    	{
	    		if (ImGui::MenuItem("Roms", nullptr, &ui_context.show_settings)) ui_context.show_roms = true;
	    		if (ImGui::MenuItem("Themes", nullptr, &ui_context.show_settings)) ui_context.show_themes = true;
	    		if (ImGui::MenuItem("Sound", nullptr, &ui_context.show_settings)) ui_context.show_sound = true;
	    		ImGui::EndMenu();
	    	}
	    	if (ImGui::BeginMenu("Debug"))
	    	{
	    		ImGui::MenuItem("VRAM Viewer", nullptr, &ui_context.show_vram_viewer);
	    		ImGui::MenuItem("Memory Layout", nullptr, &ui_context.show_memory_layout);
	    		ImGui::MenuItem("System Info", nullptr, &ui_context.show_register_info);
	    		ImGui::MenuItem("Control Menu", nullptr, &ui_context.show_control_menu);
	    		ImGui::MenuItem("Sound", nullptr, &ui_context.show_sound_debug);
	    		ImGui::MenuItem("Logs", nullptr, &ui_context.show_logs);
	    		ImGui::EndMenu();
	    	}
	    	if (ImGui::BeginMenu("Help"))
	    	{
	    		ImGui::TextLinkOpenURL("GitHub Page", "https://github.com/StanislavDidus/Project-Thax");
	    		ImGui::EndMenu();
	    	}
	    	ImGui::EndMainMenuBar();
	    }
	    ImGui::DockSpaceOverViewport(0, ImGui::GetMainViewport());

    	if (ui_context.open_load_save_state)
    	{
    		ImGui::OpenPopup("Load Save State");
    		ui_context.open_load_save_state = false;
    	}

    	if (ImGui::BeginPopupModal("Load Save State", nullptr))
    	{
    		ImGui::TextWrapped("A save file for this ROM was found.\nDo you want to use it, or start from a fresh boot?");

    		if (ImGui::Button("Load Save"))
    		{
    			dmg.LoadState(ui_context.state_path);
				LaunchDMG(ui_context);
    			ImGui::CloseCurrentPopup();
    		}
    		ImGui::SameLine();
    		if (ImGui::Button("Fresh Boot"))
    		{
				LaunchDMG(ui_context);
    			ImGui::CloseCurrentPopup();
    		}
    		ImGui::SameLine();
    		if (ImGui::Button("Cancel"))
    		{
    			ImGui::CloseCurrentPopup();
    		}

    		ImGui::EndPopup();
    	}

    	// Double file dialog for selecting state path to load and rom to run
    	static std::optional<std::filesystem::path> path_to_state = std::nullopt;

		load_state_file_fb.Display();
    	load_rom_with_state_fb.Display();
		load_rom_fb.Display();
		save_state_file_fb.Display();

    	if (load_state_file_fb.HasSelected())
    	{
    		path_to_state = load_state_file_fb.GetSelected();

    		load_rom_with_state_fb.Open();
    		load_state_file_fb.ClearSelected();
    	}

    	if (load_rom_with_state_fb.HasSelected() && path_to_state.has_value())
    	{
    		dmg.LoadROM(load_rom_with_state_fb.GetSelected());
    		dmg.LoadState(path_to_state.value());
			LaunchDMG(ui_context);
    		path_to_state = std::nullopt;

    		load_rom_with_state_fb.ClearSelected();
    	}

		if (load_rom_fb.HasSelected())
		{
			dmg.LoadROM(load_rom_fb.GetSelected());
			LaunchDMG(ui_context);
			load_rom_fb.ClearSelected();
		}

		if (save_state_file_fb.HasSelected())
		{
			dmg.SaveState(save_state_file_fb.GetSelected());
			save_state_file_fb.ClearSelected();
		}

		DrawSettingsWindow(ui_context);
    }
}
