#include "imgui.h"
#include "UI.hpp"
#include "Styles.hpp"
#include "UIAssets.hpp"


namespace dmg
{
    UIContext InitializeImGui(const GraphicsContext& graphics_context)
    {
        // Setup Dear ImGui context
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGuiIO& io = ImGui::GetIO();
        io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
        io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls
        io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;         // IF using Docking Branch
        //io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;

        // Setup Platform/Renderer backends
        ImGui_ImplGlfw_InitForOpenGL(graphics_context.window, true);          // Second param install_callback=true will install GLFW callbacks and chain to existing ones.
        ImGui_ImplOpenGL3_Init();

        io.FontGlobalScale = 2.0f;

        ImFontConfig base_config;
        base_config.FontDataOwnedByAtlas = false;
        io.Fonts->AddFontFromMemoryTTF(inconsolata_medium_font_data, inconsolata_medium_font_size, 13.0f, &base_config);

        ImFontConfig imgui_config;
        imgui_config.FontDataOwnedByAtlas = false;
        imgui_config.MergeMode = true;
        imgui_config.PixelSnapH = true;
        static const ImWchar icon_ranges[] = {ICON_MIN_FA, ICON_MIN_FA, 0};
        io.Fonts->AddFontFromMemoryTTF(fontawesome_webfont_data, fontawesome_webfont_size, 13.0f, &imgui_config, icon_ranges);

        // Initialize File Browser
        UIContext context;

        std::cout << "ImGui UI was initialized." << std::endl;

        return context;
    }

    void InitializeImGuiTheme(Config& config)
    {
        if (config.theme == 0)
            SetupImGuiStyleWhite();
        else if (config.theme == 1)
            SetupImGuiStyleGrey();
    }

    void StartImGuiFrame()
    {
        // Start the Dear ImGui frame
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
    }

    void EndImGuiFrame()
    {
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    }

    void DestroyImGui()
    {
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();

        std::cout << "ImGui UI was destroyed." << std::endl;
    }
}
