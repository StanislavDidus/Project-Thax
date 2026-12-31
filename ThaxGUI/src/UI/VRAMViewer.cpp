#include "imgui.h"
#include "UI.hpp"

namespace dmg
{
    void DrawImage(GLuint gl_texture, float width, float height)
    {
        const ImVec2 avail_size = ImGui::GetContentRegionAvail();
        const float scale_x = avail_size.x / width;
        const float scale_y = avail_size.y / height;
        const float final_scale = scale_x < scale_y ? scale_x : scale_y;
        ImVec2 viewport_size
        {
            std::floor(width * final_scale),
            std::floor(height * final_scale),
        };

        const ImVec2 cursor = ImGui::GetCursorPos();
        const float offset_x = std::floor((avail_size.x - viewport_size.x) * 0.5f);
        const float offset_y = std::floor((avail_size.y - viewport_size.y) * 0.5f);

        ImVec2 min {
            ImGui::GetWindowPos().x + std::floor(cursor.x + (offset_x > 0.0f ? offset_x : 0.0f)),
            ImGui::GetWindowPos().y + std::floor(cursor.y + (offset_y > 0.0f ? offset_y : 0.0f))
        };
        ImVec2 max =  ImVec2{min.x + viewport_size.x, min.y + viewport_size.y};

        auto draw_list = ImGui::GetWindowDrawList();
        draw_list->AddCallback(ImGui::GetPlatformIO().DrawCallback_SetSamplerNearest);
        draw_list->AddImage(static_cast<ImTextureID>(gl_texture), min, max );
        ImGui::Dummy({max.x - min.x, max.y - min.y});
    }


    void DrawVRAMViewer(UIContext& context, unsigned int tiles_texture, unsigned int tilemap1_texture, unsigned int tilemap2_texture)
    {
        if (context.show_vram_viewer)
        {
            const auto& dmg = *context.dmg;

            if (ImGui::Begin("VRAM Viewer", &context.show_vram_viewer))
            {
                if (ImGui::BeginTabBar("##TabBar"))
                {
                    if (ImGui::BeginTabItem("Tiles"))
                    {
                        GenerateTextureFromBuffer(tiles_texture, dmg::globals::TILE_DATA_VIEW_WIDTH, dmg::globals::TILE_DATA_VIEW_HEIGHT, std::move(dmg.GetTileDataBuffer()));
                        DrawImage(tiles_texture, globals::TILE_DATA_VIEW_WIDTH, globals::TILE_DATA_VIEW_HEIGHT);
                        ImGui::EndTabItem();
                    }
                    if (ImGui::BeginTabItem("BG Tilemap"))
                    {
                        GenerateTextureFromBuffer(tilemap1_texture, dmg::globals::TILEMAP_DATA_WIDTH, dmg::globals::TILEMAP_DATA_HEIGHT, std::move(dmg.GetBGTilemapBuffer()));
                        DrawImage(tilemap1_texture, globals::TILEMAP_DATA_WIDTH, globals::TILEMAP_DATA_HEIGHT);
                        ImGui::EndTabItem();
                    }
                    if (ImGui::BeginTabItem("Window Tilemap"))
                    {
                        GenerateTextureFromBuffer(tilemap2_texture, dmg::globals::TILEMAP_DATA_WIDTH, dmg::globals::TILEMAP_DATA_HEIGHT, std::move(dmg.GetWindowTilemapBuffer()));
                        DrawImage(tilemap2_texture, globals::TILEMAP_DATA_WIDTH, globals::TILEMAP_DATA_HEIGHT);
                        ImGui::EndTabItem();
                    }
                    ImGui::EndTabBar();
                }
            }
            ImGui::End();
        }
    }
}