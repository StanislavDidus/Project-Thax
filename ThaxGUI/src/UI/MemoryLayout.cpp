#include "imgui.h"
#include "UI.hpp"

namespace dmg
{
    void DrawMemoryWindow(UIContext& ui_context)
    {
        if (ui_context.show_memory_layout)
        {
            static MemoryEditor mem_edit;
            mem_edit.OptShowAscii = false;
            static std::array<uint8_t, 65'536> memory {0};

            mem_edit.HighlightMin = ui_context.dmg_info->cpu_info.PC;
            mem_edit.HighlightMax = ui_context.dmg_info->cpu_info.PC + 1;
            mem_edit.HighlightColor = IM_COL32(0, 255, 0, 255);

            for (int i = 0; i < 65'536; ++i)
            {
                memory[i] = ui_context.dmg->ReadMemory(i);
            }
            mem_edit.DrawWindow("Memory", ui_context.show_memory_layout, memory.data(), memory.size());
        }
    }
}