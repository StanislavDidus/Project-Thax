#pragma once

#include <cstdint>
#include <optional>
#include <span>
#include <string>

#include "ExternalGlobals.hpp"

namespace dmg
{
    struct MBCRegister
    {
        uint16_t address = 0;
        uint8_t value = 0;
    };

    struct CartridgeInfo
    {
        std::string mbc_type {};
        char game_name[16] {};
        uint16_t global_checksum = 0;

        std::vector<MBCRegister> mbc_registers {};

        std::span<const uint8_t> rom {};
        std::span<const uint8_t> ram {};
    };

    struct CPUInfo
    {
        uint8_t F = 0;
        uint8_t A = 0;
        uint8_t B = 0;
        uint8_t C = 0;
        uint8_t D = 0;
        uint8_t E = 0;
        uint8_t H = 0;
        uint8_t L = 0;
        uint16_t PC = 0;
        uint16_t SP = 0;
        uint8_t IME = 0;

        // CPU State (0-Normal, 1-Halt, 2-Stop)
        uint8_t CPU_State = 0;
    };

    struct PPUInfo
    {
        uint8_t LCDC = 0;
        uint8_t STAT = 0;
        uint8_t SCY = 0;
        uint8_t SCX = 0;
        uint8_t LY = 0;
        uint8_t LYC = 0;
        uint8_t WX = 0;
        uint8_t WY = 0;
        uint8_t DMA = 0;
        uint8_t BGP = 0;
        uint8_t OBP0 = 0;
        uint8_t OBP1 = 0;

        PPUMode ppu_mode = PPUMode::NONE;
        PixelFetcherState pixel_fetcher_state = PixelFetcherState::GET_TILE_DATA;
        int fifo_pixels = 0;

        std::span<const uint8_t> vram {};
        std::span<const uint8_t> oam {};
    };

    struct InterruptControllerInfo
    {
        uint8_t IF = 0;
        uint8_t IE = 0;
    };

    struct TimerInfo
    {
        uint8_t DIV = 0;
        uint8_t TIMA = 0;
        uint8_t TMA = 0;
        uint8_t TAC = 0;
    };

    struct SerialPortInfo
    {
        uint8_t SB = 0;
        uint8_t SC = 0;
    };

    struct JoypadInfo
    {
        uint8_t P1 = 1;
    };

    struct APUInfo
    {
        uint16_t AUDVOL = 0;
        uint16_t AUDTERM = 0;
        uint16_t AUDENA = 0;

        uint16_t AUD3ENA = 0;
        uint16_t AUD3LEN = 0;
        uint16_t AUD3LEVEL = 0;
        uint16_t AUD3LOW = 0;
        uint16_t AUD3HIGH = 0;

        std::array<uint8_t, globals::WAVE_RAM_SIZE> wave_ram;
    };

    struct DMGInfo
    {
        CPUInfo cpu_info {};
        InterruptControllerInfo interrupt_controller_info {};

        std::optional<TimerInfo> timer_info {};
        std::optional<JoypadInfo> joypad_info {};
        std::optional<SerialPortInfo> serial_port_info {};
        std::optional<PPUInfo> ppu_info {};
        std::optional<CartridgeInfo> cartridge_info {};
        std::optional<APUInfo> apu_info {};
    };
}
