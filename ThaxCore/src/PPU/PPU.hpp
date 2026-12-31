#pragma once
#include <array>
#include <cstdint>

#include "FIFO.hpp"
#include "PixelFetcher.hpp"
#include "Tile.hpp"
#include "Object.hpp"
#include "CPU/Registers/ByteRegister.hpp"
#include "DMG/Info.hpp"
#include "DMG/ExternalGlobals.hpp"
#include "Registers/LCDCRegister.hpp"
#include "Registers/STATRegister.hpp"

namespace dmg
{
    class InterruptController;
    class DMAController;

    class PPU
    {
    public:
        explicit PPU(Logger& logger, InterruptController& interrupt_controller, DMAController& dma_controller);
        ~PPU() = default;

        void Update();
        [[nodiscard]] const globals::FrameBuffer& GetFrameBuffer() const;
        [[nodiscard]] globals::PPUDataBuffer GetTileDataBuffer() const;
        [[nodiscard]] globals::PPUDataBuffer GetBGTilemapBuffer() const;
        [[nodiscard]] globals::PPUDataBuffer GetWindowTilemapBuffer() const;

        void Reset();

        void WriteVRAM(uint16_t address, uint8_t value);
        void WriteOAM(uint16_t address, uint8_t value);
        void WriteIO(uint16_t address, uint8_t value);

        [[nodiscard]] uint8_t ReadVRAM(uint16_t address) const;
        [[nodiscard]] uint8_t ReadOAM(uint16_t address) const;
        [[nodiscard]] uint8_t ReadIO(uint16_t address) const;

        [[nodiscard]] PPUInfo GetPPUInfo() const;
    private:
        void SetMode(PPUMode mode);
        void EnterMode(PPUMode mode);
        void UpdateMode(PPUMode mode);
        void ExitMode(PPUMode mode);
        void ProgressMode();

        void UpdateSTATRegister();

        void ApplyDotPenalty(int dots);

        void FindObjectsOnScanline();
        [[nodiscard]] std::optional<Object> GetObject();

        [[nodiscard]] Tile GetTileWindowBG(uint32_t index) const;
        [[nodiscard]] static Tile GetObjectTile(uint32_t index);

        globals::PPUDataBuffer GetPPUDataBuffer(int width, int height, const std::function<Tile(int x, int y)>& get_tile_func) const;

        InterruptController& m_interrupt_controller;
        DMAController& m_dma_controller;
        Logger& m_logger;

        // IO Registers
        LCDCRegister LCDC {};
        STATRegister STAT {};
        ByteRegister SCY {};
        ByteRegister SCX {};
        ByteRegister LY {};
        ByteRegister LYC {};
        ByteRegister BGP {0xFC};
        ByteRegister OBP0 {};
        ByteRegister OBP1 {};
        ByteRegister WY {};
        ByteRegister WX {};

        std::array<uint8_t, globals::VRAM.m_size> VRAM {};
        std::array<uint8_t, globals::OAM.m_size> OAM {};

        std::optional<Object> m_fetch_object = std::nullopt;

        uint32_t m_hblank_length = 0;

        // Window
        bool m_y_condition = false;

        FIFO m_fifo {m_logger, *this};
        PixelFetcher m_pixel_fetcher {*this, m_fifo};

        int m_penalty_dots = 0;

        uint32_t fetcher_x = 0;
        uint32_t fetcher_y = 0;

        globals::FrameBuffer m_working_frame_buffer {};
        globals::FrameBuffer m_ready_frame_buffer {};

        int m_current_cycles = 0;
        PPUMode m_mode = PPUMode::NONE;

        std::vector<Object> m_objects {};

        friend class PixelFetcher;
        friend class FIFO;
    };
}
