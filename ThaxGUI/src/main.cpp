#ifdef _WIN32
#include <windows.h>
#include <timeapi.h>
#pragma comment(lib, "winmm.lib")
#endif

#include "DMG/DMG.hpp"
#include "Input/Input.hpp"
#include "Graphics/Graphics.hpp"
#include "DMG/Utils/Logger.hpp"
#include "imgui.h"
#include "UI/UI.hpp"

#define STB_IMAGE_IMPLEMENTATION
#include <thread>

#include "GUIMixer.hpp"
#include "GUISink.hpp"
#include "stb_image.h"
#include "Audio/Audio.hpp"

int main()
{
#ifdef _WIN32
    timeBeginPeriod(1);
#endif

    // Create DMG instance
    dmg::DMG dmg {dmg::DMG::InitState::STANDARD};

    // Initialize basic systems
    dmg::GraphicsContext graphics_context = dmg::InitializeGraphicsContext();
    dmg::UIContext ui_context = dmg::InitializeImGui(graphics_context);
    dmg::AudioContext audio_context = dmg::InitializeAudio(dmg);

    // Load config
    dmg::Config config {};
    if (auto c = dmg::LoadConfig())
    {
        config = c.value();
        ui_context.root_entry = std::move(dmg::SearchROMs(config.rom_folder));
    }
    dmg::InitializeImGuiTheme(config);

    auto mixer = std::make_shared<dmg::GUIMixer>(*audio_context.device);
    dmg.SetAudioMixer(mixer);

    auto sink = std::make_shared<dmg::GUISink>();
    dmg.SetLoggerSink(sink);

    // Create frame clock
    std::chrono::time_point<std::chrono::high_resolution_clock> frame_start = std::chrono::high_resolution_clock::now();

    // Generate OpenGL textures for rendering viewport and othe debug information
    unsigned int tile_data_texture = dmg::GenerateGLTexture(dmg::globals::TILE_DATA_VIEW_WIDTH, dmg::globals::TILE_DATA_VIEW_HEIGHT);
    unsigned int bg_tilemap_texture = dmg::GenerateGLTexture(dmg::globals::TILEMAP_DATA_WIDTH, dmg::globals::TILEMAP_DATA_HEIGHT);
    unsigned int window_tilemap_texture = dmg::GenerateGLTexture(dmg::globals::TILEMAP_DATA_WIDTH, dmg::globals::TILEMAP_DATA_HEIGHT);
    unsigned int lcd_texture = dmg::GenerateGLTexture(dmg::globals::LCD_WIDTH, dmg::globals::LCD_HEIGHT);

    bool is_open = true;
    std::stringstream window_title {};
    double fps_accumulator = 0.0;
    double average_fps = 0.0;
    int fps_count = 0;
    std::chrono::duration<double> compensation_time = std::chrono::seconds(0);
    while (is_open)
    {
        //// START FRAME /////
        ///
        glfwPollEvents();

        int width, height;
        glfwGetFramebufferSize(graphics_context.window, &width, &height);
        glViewport(0, 0, width, height);

        ///// UPDATE /////

        dmg::HandleInput(graphics_context, dmg);

        dmg.EnableCSoundChannel(
            (config.channel1 ? 1 << 0 : 0) |
                 (config.channel2 ? 1 << 1 : 0) |
                 (config.channel3 ? 1 << 2 : 0) |
                 (config.channel4 ? 1 << 3 : 0)
            );

        ma_device_set_master_volume(audio_context.device.get(), config.volume / 100.0f);

        dmg.Update();

        const std::chrono::duration<double> frame_duration {1.0 / dmg.GetFrameRate()};

        // Update OpenGL textures with data from the emulator
        glBindTexture(GL_TEXTURE_2D, lcd_texture);
        auto lcd_buffer_rgb = dmg::ConvertBufferToRGB(dmg.GetFrameBuffer());
        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0,
            dmg::globals::LCD_WIDTH, dmg::globals::LCD_HEIGHT,
            GL_RGB, GL_UNSIGNED_BYTE, lcd_buffer_rgb.data());

        dmg::DMGInfo dmg_info = dmg.GetDMGInfo();
        dmg::CartridgeInfo cartridge_info = dmg_info.cartridge_info.value();

        ///// RENDER /////

        glClear(GL_COLOR_BUFFER_BIT);

        dmg::StartImGuiFrame();

        // Update context members
        ui_context.dmg = &dmg;
        ui_context.dmg_info = &dmg_info;
        ui_context.config = &config;
        ui_context.sink = sink.get();

        // ImGui windows
        dmg::DrawMain(ui_context, graphics_context);
        dmg::DrawLibrary(ui_context, lcd_texture);
        dmg::DrawVRAMViewer(ui_context, tile_data_texture, bg_tilemap_texture, window_tilemap_texture);
        dmg::DrawLogs(ui_context);
        dmg::DrawMemoryWindow(ui_context);
        dmg::DrawCoreInfoWindow(ui_context);
        dmg::DrawControlWindow(ui_context);
        dmg::DrawSoundDebugWindow(ui_context);
        ImGui::ShowDemoWindow();

        if (glfwWindowShouldClose(graphics_context.window))
        {
            if (dmg.GetState() == dmg::DMG::PlayState::PLAY || dmg.GetState() == dmg::DMG::PlayState::PAUSE)
            {
                ImGui::OpenPopup("Close application");

                if (ImGui::BeginPopupModal("Close application", nullptr))
                {
                    ImGui::TextWrapped("Are you sure you want to exit this application? \nYour changes will be saved.");

                    static bool save_state = false;
                    ImGui::Checkbox("Save current game state?", &save_state);

                    if (ImGui::Button("OK", ImVec2(120, 0)))
                    {
                        if (save_state) dmg.SaveStateFast();
                        ImGui::CloseCurrentPopup();
                        is_open = false;
                    }
                    ImGui::SetItemDefaultFocus();
                    ImGui::SameLine();
                    if (ImGui::Button("Cancel", ImVec2(120, 0)))
                    {
                        ImGui::CloseCurrentPopup();
                        glfwSetWindowShouldClose(graphics_context.window, false);
                    }
                    ImGui::EndPopup();
                }
            }
            else
            {
                is_open = false;
            }
        }

        dmg::EndImGuiFrame();

        glfwSwapBuffers(graphics_context.window);

        // End frame -- Update Timers
        std::chrono::time_point<std::chrono::high_resolution_clock> frame_end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> elapsed = frame_end - frame_start;

        auto wait_time = frame_duration + compensation_time;

        if (elapsed < wait_time)
        {
            auto remaining = wait_time - elapsed;
            if (remaining > std::chrono::milliseconds(4))
                std::this_thread::sleep_for(remaining - std::chrono::milliseconds(3));

            // spin for the last bit for precision
            while (std::chrono::duration<double>(std::chrono::high_resolution_clock::now() - frame_start) < wait_time) {}
        }

        std::chrono::time_point<std::chrono::high_resolution_clock> frame_end_wait = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> elapsed_wait = frame_end_wait - frame_start;

        frame_start = std::chrono::high_resolution_clock::now();

        compensation_time = wait_time - elapsed_wait;

        double fps = 1.0 / elapsed_wait.count();
        fps_count++;
        fps_accumulator += fps;

        if (fps_count == 20)
        {
            average_fps = fps_accumulator / fps_count;
            fps_accumulator = 0;
            fps_count = 0;
        }

        // Update Window Title
        window_title.str("");
        window_title.clear();
        window_title << dmg::TITLE
                     << " [GB]"
                     << " [" << average_fps << "]"
                     << " [" << cartridge_info.game_name << "]";
        glfwSetWindowTitle(graphics_context.window, window_title.str().c_str());
    }

    dmg::DestroyImGui();
    dmg::DestroyGraphicsContext(graphics_context);
    dmg::DestroyAudio(audio_context);

    dmg::SaveConfig(config);

    std::cout << "Program finished." << std::endl;

#ifdef _WIN32
    timeEndPeriod(1);
#endif
    return 0;
}
