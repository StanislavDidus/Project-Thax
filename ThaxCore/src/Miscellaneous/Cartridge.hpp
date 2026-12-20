#pragma once

#include <array>
#include <cstdint>
#include <filesystem>

#include "../InternalGlobals.hpp"
#include "DMG/Info.hpp"

namespace dmg
{
    class MBC;

    class Cartridge
    {
    public:
        explicit Cartridge(Logger& logger);
        ~Cartridge();

        void Load(const std::filesystem::path& path);
        void LoadBootrom(const std::filesystem::path& path);

        void UnmapBootrom();

        void Reset();

        [[nodiscard]] bool IsROMLoaded() const;
        [[nodiscard]] uint8_t GetBootromRegisterValue() const;

        [[nodiscard]] uint8_t ReadROM(uint16_t address) const;
        void WriteROM(uint16_t address, uint8_t value);

        [[nodiscard]] uint8_t ReadRAM(uint16_t address) const;
        void WriteRAM(uint16_t address, uint8_t value);
        void SetRAM(std::span<uint8_t> data);

        [[nodiscard]] CartridgeInfo GetCartridgeInfo() const;
        [[nodiscard]] std::array<char, 16> GetGameName() const;
        [[nodiscard]] uint16_t GetChecksum() const;
    private:
        void CreateMBC();

        [[nodiscard]] byte GetROMSize() const;
        [[nodiscard]] byte GetRAMSize() const;

        std::vector<uint8_t> ROM {};
        std::vector<uint8_t> RAM {};
        std::array<uint8_t, globals::BOOTROM_SIZE> BOOTROM {};
        bool m_bootrom_mapped = false;
        bool m_is_rom_loaded = false;

        int m_rom_bank = 1;
        int m_ram_bank = 0;
        int m_banking_mode = 0;

        std::unique_ptr<MBC> m_mbc;

        Logger& m_logger;
    };
}
