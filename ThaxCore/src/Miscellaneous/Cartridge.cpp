#include "Cartridge.hpp"

#include <cassert>

#include "DMG/Utils/DMGError.hpp"
#include "MBC/MBC.hpp"
#include "MBC/NOMBC.hpp"
#include "MBC/MBC1.hpp"
#include "MBC/MBC2.hpp"
#include "MBC/MBC3.hpp"
#include "MBC/MBC5.hpp"

namespace dmg
{
    Cartridge::Cartridge(Logger& logger)
        : m_logger(logger)
    {
        Reset();
    }

    Cartridge::~Cartridge() = default;

    void Cartridge::Load(const std::filesystem::path& path)
    {
        // Reset ROM
        ROM.clear();

        std::ifstream file(path, std::ios::binary | std::ios::ate);
        if (!file)
        {
            throw DMGError{"Could not open file for reading."};
        }

        const std::streamsize file_size = file.tellg();
        ROM.resize(std::max(static_cast<unsigned int>(file_size), globals::ROM_0.m_size + globals::ROM_N.m_size));

        file.seekg(0, std::ios::beg);

        file.read(reinterpret_cast<char*>(ROM.data()), file_size);

        if (file.bad())
        {
            throw DMGError{"Failed to ream from a file"};
        }

        ROM.resize(static_cast<size_t>(GetROMSize()));
        RAM.resize(static_cast<size_t>(GetRAMSize()));
        CreateMBC();

        m_is_rom_loaded = true;

        DMG_TRACE(m_logger, "ROM loaded: {}", path.filename().string());
    }

    void Cartridge::LoadBootrom(const std::filesystem::path& path)
    {
        std::fill_n(BOOTROM.data(), BOOTROM.size(), 0);

        std::ifstream file(path, std::ios::binary | std::ios::ate);
        if (!file)
        {
            throw DMGError{"Could not open file for reading."};
        }

        std::streamsize file_size = file.tellg();

        assert(file_size == 256);

        file.seekg(0, std::ios::beg);

        file.read(reinterpret_cast<char*>(BOOTROM.data()), file_size);

        if (file.bad())
        {
            throw DMGError{"Failed to read from a file"};
        }

        m_bootrom_mapped = true;

        DMG_TRACE(m_logger, "Bootrom loaded: {}", path.filename().string());
    }

    void Cartridge::UnmapBootrom()
    {
        m_bootrom_mapped = false;

        DMG_TRACE(m_logger, "Cartridge::UnmapBootrom");
    }

    void Cartridge::Reset()
    {
        ROM.clear();
        RAM.clear();

        ROM.resize(globals::ROM_0.m_size + globals::ROM_N.m_size);
        RAM.resize(globals::EXTERNAL_RAM.m_size);

        m_bootrom_mapped = false;
        m_is_rom_loaded = false;
        m_rom_bank = 1;
        m_ram_bank = 1;
        m_banking_mode = 0;

        DMG_TRACE(m_logger, "Cartridge::Reset()");
    }

    bool Cartridge::IsROMLoaded() const
    {
        return m_is_rom_loaded;
    }

    uint8_t Cartridge::GetBootromRegisterValue() const
    {
        if (m_bootrom_mapped) return 0x00;

        return 0x01;
    }

    uint8_t Cartridge::ReadROM(const uint16_t address) const
    {
        if (address < 0x100 && m_bootrom_mapped)
            return BOOTROM[address];

        if (m_mbc)
            return m_mbc->ReadROM(address);

        return globals::GARBAGE;
    }

    void Cartridge::WriteROM(const uint16_t address, const uint8_t value)
    {
        if (m_mbc)
            m_mbc->WriteROM(address, value);
    }

    uint8_t Cartridge::ReadRAM(const uint16_t address) const
    {
        if (m_mbc)
            return m_mbc->ReadRAM(address);

        return globals::GARBAGE;
    }

    void Cartridge::WriteRAM(const uint16_t address, const uint8_t value)
    {
        if (m_mbc)
            m_mbc->WriteRAM(address, value);
    }

    void Cartridge::SetRAM(const std::span<uint8_t> data)
    {
        for (int i = 0; i < std::min(data.size(), RAM.size()); ++i)
        {
            RAM[i] = data[i];
        }
    }

    CartridgeInfo Cartridge::GetCartridgeInfo() const
    {
        CartridgeInfo cartridge_info;

        for (int i = 0x134, j = 0; i <= 0x134 + 15; ++i, ++j)
            cartridge_info.game_name[j] += static_cast<char>(ROM[i]);
        cartridge_info.global_checksum = GetChecksum();
        if (m_mbc)
        {
            cartridge_info.mbc_type = m_mbc->GetName() + m_mbc->GetComponents();
            cartridge_info.mbc_registers = m_mbc->GetRegisters();
        }
        else
            cartridge_info.mbc_type = "-";
        cartridge_info.rom = ROM;
        cartridge_info.ram = RAM;

        return cartridge_info;
    }

    std::string Cartridge::GetGameName() const
    {
        std::string game_name {};

        for (int i = 0x134; i <= 0x134 + 15; ++i)
            game_name += static_cast<char>(ROM[i]);
        return game_name;
    }

    uint16_t Cartridge::GetChecksum() const
    {
        uint16_t checksum = ROM[0x14E] << 8;
        checksum |= ROM[0x14F];
        return checksum;
    }

    void Cartridge::CreateMBC()
    {
        switch (static_cast<CARTRIDGE_TYPE>(ROM[0x147]))
        {
        case CARTRIDGE_TYPE::ROM_ONLY:
            m_mbc = std::make_unique<NOMBC>(ROM, RAM);
            break;
        case CARTRIDGE_TYPE::MBC1:
            m_mbc = std::make_unique<MBC1>(ROM, RAM, MBC::C_NONE);
            break;
        case CARTRIDGE_TYPE::MBC1_RAM:
            m_mbc = std::make_unique<MBC1>(ROM, RAM, MBC::C_RAM);
            break;
        case CARTRIDGE_TYPE::MBC1_RAM_BATTERY:
            m_mbc = std::make_unique<MBC1>(ROM, RAM, MBC::C_RAM | MBC::C_BATTERY);
            break;
        case CARTRIDGE_TYPE::MBC2:
            m_mbc = std::make_unique<MBC2>(ROM, RAM, MBC::C_NONE);
            break;
        case CARTRIDGE_TYPE::MBC2_BATTERY:
            m_mbc = std::make_unique<MBC2>(ROM, RAM, MBC::C_BATTERY);
            break;
        case CARTRIDGE_TYPE::MBC3_TIMER_BATTERY:
            m_mbc = std::make_unique<MBC3>(ROM, RAM, MBC::C_TIMER | MBC::C_BATTERY);
            break;
        case CARTRIDGE_TYPE::MBC3_TIMER_RAM_BATTERY:
            m_mbc = std::make_unique<MBC3>(ROM, RAM, MBC::C_TIMER | MBC::C_RAM | MBC::C_BATTERY);
            break;
        case CARTRIDGE_TYPE::MBC3:
            m_mbc = std::make_unique<MBC3>(ROM, RAM, MBC::C_NONE);
            break;
        case CARTRIDGE_TYPE::MBC3_RAM:
            m_mbc = std::make_unique<MBC3>(ROM, RAM, MBC::C_RAM);
            break;
        case CARTRIDGE_TYPE::MBC3_RAM_BATTERY:
            m_mbc = std::make_unique<MBC3>(ROM, RAM, MBC::C_RAM | MBC::C_BATTERY);
            break;
        case CARTRIDGE_TYPE::MBC5:
            m_mbc = std::make_unique<MBC5>(ROM, RAM, MBC::C_NONE);
            break;
        case CARTRIDGE_TYPE::MBC5_RAM:
            m_mbc = std::make_unique<MBC5>(ROM, RAM, MBC::C_RAM);
            break;
        case CARTRIDGE_TYPE::MBC5_RAM_BATTERY:
            m_mbc = std::make_unique<MBC5>(ROM, RAM, MBC::C_RAM | MBC::C_BATTERY);
            break;
        case CARTRIDGE_TYPE::MBC5_RUMBLE:
            m_mbc = std::make_unique<MBC5>(ROM, RAM, MBC::C_RUMBLE);
            break;
        case CARTRIDGE_TYPE::MBC5_RUMBLE_RAM:
            m_mbc = std::make_unique<MBC5>(ROM, RAM, MBC::C_RUMBLE | MBC::C_RAM);
            break;
        case CARTRIDGE_TYPE::MBC5_RUMBLE_RAM_BATTERY:
            m_mbc = std::make_unique<MBC5>(ROM, RAM, MBC::C_RUMBLE | MBC::C_RAM | MBC::C_BATTERY);
            break;

        default: m_logger.Error("This MBC type is not supported.");

        }

        DMG_TRACE(m_logger, "Cartridge::CreateMBC()");
    }

    byte Cartridge::GetROMSize() const
    {
        switch (static_cast<ROM_SIZE>(ROM[0x148]))
        {
        case ROM_SIZE::BANKS_2:   return byte{32_kib};
        case ROM_SIZE::BANKS_4:   return byte{64_kib};
        case ROM_SIZE::BANKS_8:   return byte{128_kib};
        case ROM_SIZE::BANKS_16:  return byte{256_kib};
        case ROM_SIZE::BANKS_32:  return byte{512_kib};
        case ROM_SIZE::BANKS_64:  return byte{1_mib};
        case ROM_SIZE::BANKS_128: return byte{2_mib};
        case ROM_SIZE::BANKS_256: return byte{4_mib};
        case ROM_SIZE::BANKS_512: return byte{8_mib};
        default: m_logger.Error("Unknown rom size");
        }

        return byte{0_b};

    }

    byte Cartridge::GetRAMSize() const
    {
        switch (static_cast<RAM_SIZE>(ROM[0x149]))
        {
        case RAM_SIZE::NO_RAM:   return byte{0_b};
        case RAM_SIZE::BANK_1:   return byte{8_kib};
        case RAM_SIZE::BANK_4:   return byte{32_kib};
        case RAM_SIZE::BANK_8:   return byte{64_kib};
        case RAM_SIZE::BANK_16:  return byte{128_kib};
        default: m_logger.Error("Unknown ram size");
        }

        return byte{0_b};
    }
}
