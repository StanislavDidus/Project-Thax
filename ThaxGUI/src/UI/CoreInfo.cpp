#include "imgui.h"
#include "UI.hpp"
#include "../../../ThaxCore/src/Utils/Math.hpp"

namespace dmg
{
    template<typename T>
    static void PrintRegisterValue(const std::string& text, T value)
    {
        ImGui::Text(text.c_str());
        ImGui::SameLine();
        ImGui::Text("%X", value);
    }

    static void PrintFRegisterValue(const uint8_t value)
    {
        ImGui::Text("F: ");
        ImGui::SameLine();
        GetBit(value, 7) ? ImGui::Text("Z") : ImGui::Text("-");
        ImGui::SameLine();
        GetBit(value, 6) ? ImGui::Text("N") : ImGui::Text("-");
        ImGui::SameLine();
        GetBit(value, 5) ? ImGui::Text("H") : ImGui::Text("-");
        ImGui::SameLine();
        GetBit(value, 4) ? ImGui::Text("C") : ImGui::Text("-");
    }

	void DrawCoreInfoWindow(UIContext& ui_context)
    {
    	const auto& info = *ui_context.dmg_info;
		const auto& cpu_info = info.cpu_info;
		const auto& ppu_info = info.ppu_info;
		const auto& apu_info = info.apu_info;
		const auto& timer_info = info.timer_info;
    	const auto& interrupt_controller_info = info.interrupt_controller_info;
    	const auto& serial_port_info = info.serial_port_info;
    	const auto& joypad_info = info.joypad_info;
    	const auto& cartridge_info = info.cartridge_info;

    	if (ui_context.show_register_info)
    	{
    		if (ImGui::Begin("Info", &ui_context.show_register_info))
    		{
    			if (ImGui::CollapsingHeader("States"))
    			{
    				std::string cpu_state;
    				switch (cpu_info.CPU_State)
    				{
    				case 0: cpu_state = "NORMAL"; break;
    				case 1: cpu_state = "HALT"; break;
    				case 2: cpu_state = "STOP"; break;
    				default: ;
    				}
    				ImGui::Text("CPU State: %s", cpu_state.c_str());

    				std::string ppu_state;
    				switch(ppu_info->ppu_mode)
    				{
    				case PPUMode::HBLANK: ppu_state = "MODE0"; break;
    				case PPUMode::VBLANK: ppu_state = "MODE1"; break;
    				case PPUMode::OAM_SCAN: ppu_state = "MODE2"; break;
    				case PPUMode::DRAWING_PIXELS: ppu_state = "MODE3"; break;
    				case PPUMode::NONE: ppu_state = "NONE"; break;
    				}
    				ImGui::Text("PPU State: %s", ppu_state.c_str());

    				std::string pixel_fetcher_state;
    				switch (ppu_info->pixel_fetcher_state)
    				{
    				case PixelFetcherState::GET_TILE_DATA: pixel_fetcher_state = "GET_TILE_DATA"; break;
    				case PixelFetcherState::GET_TILE_DATA_LOW: pixel_fetcher_state = "GET_TILE_DATA_LOW"; break;
    				case PixelFetcherState::GET_TILE_DATA_HIGH: pixel_fetcher_state = "GET_TILE_DATA_HIGH"; break;
    				case PixelFetcherState::PUSH: pixel_fetcher_state = "PUSH"; break;
    				default: pixel_fetcher_state = "NONE"; break;
    				}
    				ImGui::Text("Pixel Fetcher State: %s", pixel_fetcher_state.c_str());
    				ImGui::Text("FIFO Size: %d", ppu_info->fifo_pixels);
    			}

				if (ImGui::CollapsingHeader("MBC"))
				{
					ImGui::Text("MBC Type: %s", cartridge_info->mbc_type.c_str());
					ImGui::Text("Game name: %s", cartridge_info->game_name);
					ImGui::Text("Global checksum: %X", cartridge_info->global_checksum);
					ImGui::Text("ROM Size: %d", cartridge_info->rom.size());
					ImGui::Text("RAM Size: %d", cartridge_info->ram.size());
				}

    			if (ImGui::CollapsingHeader("Registers"))
    			{
    				if (ImGui::CollapsingHeader("CPU Registers"))
    				{
    					if (ImGui::BeginTable("##anything", 2))
    					{
    						ImGui::TableNextColumn();
    						PrintRegisterValue("PC: ", cpu_info.PC);
    						PrintRegisterValue("A: ", cpu_info.A);
    						PrintRegisterValue("B: ", cpu_info.B);
    						PrintRegisterValue("D: ", cpu_info.D);
    						PrintRegisterValue("H: ", cpu_info.H);
    						ImGui::TableNextColumn();
    						PrintRegisterValue("SP: ", cpu_info.SP);
    						PrintFRegisterValue(cpu_info.F);
    						PrintRegisterValue("C: ", cpu_info.C);
    						PrintRegisterValue("E: ", cpu_info.E);
    						PrintRegisterValue("L: ", cpu_info.L);
    					}
    					ImGui::EndTable();
    				}

    				if (ImGui::CollapsingHeader("General Component Registers"))
    				{
    					if (ImGui::BeginTable("##anything", 3))
    					{
    						ImGui::TableNextColumn();
    						PrintRegisterValue("DIV: ", timer_info->DIV);
    						PrintRegisterValue("TIMA: ", timer_info->TIMA);
    						PrintRegisterValue("TMA: ", timer_info->TMA);
    						PrintRegisterValue("TAC: ", timer_info->TAC);
    						ImGui::TableNextColumn();
    						PrintRegisterValue("IF: ", interrupt_controller_info.IF);
    						PrintRegisterValue("IE: ", interrupt_controller_info.IE);
    						PrintRegisterValue("*IME: ", cpu_info.IME);
    						ImGui::TableNextColumn();
    						PrintRegisterValue("P1: ", joypad_info->P1);
    						PrintRegisterValue("SB: ", serial_port_info->SB);
    						PrintRegisterValue("SC: ", serial_port_info->SC);
    					}
    					ImGui::EndTable();
    				}

    				if (ImGui::CollapsingHeader("PPU Registers"))
    				{
    					if (ImGui::BeginTable("##anything", 3))
    					{
    						ImGui::TableNextColumn();
    						PrintRegisterValue("LCDC: ", ppu_info->LCDC);
    						PrintRegisterValue("STAT: ", ppu_info->STAT);
    						PrintRegisterValue("SCY: ", ppu_info->SCY);
    						PrintRegisterValue("SCX: ", ppu_info->SCX);
    						ImGui::TableNextColumn();
    						PrintRegisterValue("LY: ", ppu_info->LY);
    						PrintRegisterValue("LYC: ", ppu_info->LYC);
    						PrintRegisterValue("WX: ", ppu_info->WX);
    						PrintRegisterValue("WY: ", ppu_info->WY);
    						ImGui::TableNextColumn();
    						PrintRegisterValue("DMA: ", ppu_info->DMA);
    						PrintRegisterValue("BGP: ", ppu_info->BGP);
    						PrintRegisterValue("OBP0: ", ppu_info->OBP0);
    						PrintRegisterValue("OBP1: ", ppu_info->OBP1);
    					}
    					ImGui::EndTable();
    				}

    				if (ImGui::CollapsingHeader("APU Registers"))
    				{
    					if (ImGui::BeginTable("##anything", 3))
    					{
    						ImGui::TableNextColumn();
    						PrintRegisterValue("AUDENA: ", apu_info->AUDENA);
    						PrintRegisterValue("AUDENA: ", apu_info->AUDTERM);
    						PrintRegisterValue("AUDVOl: ", apu_info->AUDVOL);
    						ImGui::TableNextColumn();
    						PrintRegisterValue("AUD3ENA: ", apu_info->AUD3ENA);
    						PrintRegisterValue("AUD3LEN: ", apu_info->AUD3LEN);
    						ImGui::TableNextColumn();
    						PrintRegisterValue("AUD3LEVEL: ", apu_info->AUD3LEVEL);
    						PrintRegisterValue("AUD3LOW: ", apu_info->AUD3LOW);
    						PrintRegisterValue("AUD3HIGH: ", apu_info->AUD3HIGH);
    					}
    					ImGui::EndTable();
    				}
    			}

    		}
    		ImGui::End();
    	}
    }

}
