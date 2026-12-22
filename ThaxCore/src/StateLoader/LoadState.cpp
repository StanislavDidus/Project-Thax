#include "IOHelpers.hpp"
#include "StateLoader.hpp"
#include "Precompiled.hpp"
#include "DMG/DMG.hpp"
#include "DMG/Utils/DMGError.hpp"
#include "Miscellaneous/Cartridge.hpp"
#include "Miscellaneous/DMAController.hpp"

namespace dmg
{
    static bool ValidateBessFooter(std::ifstream& f, uint32_t& offset)
    {
        f.seekg(-8, std::ios::end);
        offset = ReadInt32(f);
        const auto identifier = ReadString<4>(f);
        return std::string_view{identifier.data(), 4} == "BESS";
    }

    void StateLoader::ReadInfo(std::ifstream& f)
    {
        const auto& info = m_dmg.GetDMGInfo();

        auto title = ReadString<16>(f);
        std::string_view title_string {title.data(), 16};

        uint8_t high = ReadInt8(f);
        uint8_t low = ReadInt8(f);
        uint16_t checksum = (high << 8) | low;

        if (info.cartridge_info->global_checksum != checksum)
        {
            std::cerr << "You are trying to load a state for the wrong ROM." << std::endl;
        }
    }

    void StateLoader::ReadName(std::ifstream& f, uint32_t size)
    {
        std::string data {};
        for (int i = 0; i < size; ++i)
        {
            data += static_cast<char>(ReadInt8(f));
        }
    }

    void StateLoader::ReadMemoryRange(std::ifstream& f, uint32_t start)
    {

        const uint32_t size = ReadInt32(f);
        const uint32_t offset = ReadInt32(f);

        std::streampos pos = f.tellg();

        f.seekg(offset, std::ios::beg);

        for (uint32_t i = start; i < start + size; ++i)
        {
            m_dmg.WriteMemory(i, ReadInt8(f));
        }

        f.seekg(pos, std::ios::beg);
    }

    void StateLoader::ReadCore(std::ifstream& f)
    {
        uint16_t major = ReadInt16(f);
        uint16_t minor = ReadInt16(f);
        const auto identificator = ReadString<4>(f);
        if (identificator[0] != 'G'|| identificator[1] != 'D')
        {
            throw std::runtime_error{"Non compatible version of emulator is specified in BESS."};
        }

        CPUInfo cpu_info;
        cpu_info.PC = ReadInt16(f);
        cpu_info.F = ReadInt8(f);
        cpu_info.A = ReadInt8(f);
        cpu_info.C = ReadInt8(f);
        cpu_info.B = ReadInt8(f);
        cpu_info.E = ReadInt8(f);
        cpu_info.D = ReadInt8(f);
        cpu_info.L = ReadInt8(f);
        cpu_info.H = ReadInt8(f);
        cpu_info.SP = ReadInt16(f);
        cpu_info.IME = ReadInt8(f);
        m_dmg.WriteMemory(0xFFFF, ReadInt8(f));
        cpu_info.CPU_State = ReadInt8(f);
        ReadInt8(f);
        for (uint16_t address = 0xFF00; address < 0xFF00 + 127; ++address)
        {
            if (address == 0xFF50)
            {
                uint8_t value = ReadInt8(f);
                if (value != 0)
                    m_dmg.WriteMemory(address, ReadInt8(f));
            }
            else if (address == 0xFF46)
            {
                m_dma_controller.WriteDontStartTransfer(ReadInt8(f));
            }
            else
            {
                m_dmg.WriteMemory(address, ReadInt8(f));
            }
        }

        ReadMemoryRange(f, globals::WRAM.m_start);
        ReadMemoryRange(f, globals::VRAM.m_start);

        // MBC RAM
        const uint32_t size = ReadInt32(f);
        const uint32_t offset = ReadInt32(f);
        std::streampos pos = f.tellg();
        f.seekg(offset, std::ios::beg);
        std::vector<uint8_t> MBC_RAM {};
        MBC_RAM.reserve(size);
        for (uint32_t i = 0; i < size; ++i)
        {
            MBC_RAM.emplace_back(ReadInt8(f));
        }
        m_cartridge.SetRAM(MBC_RAM);
        f.seekg(pos, std::ios::beg);

        ReadMemoryRange(f, globals::OAM.m_start);
        ReadMemoryRange(f, globals::HRAM.m_start);
        ReadInt32(f); ReadInt32(f); ReadInt32(f); ReadInt32(f);

        m_dmg.SetRegisters(cpu_info);
    }

    void StateLoader::ReadMBC(std::ifstream& f, uint32_t size)
    {
        for (int i = 0; i < size / 3; ++i)
        {
            uint16_t address = ReadInt16(f);
            uint8_t value = ReadInt8(f);
            m_cartridge.WriteROM(address, value);
        }
    }

    void StateLoader::ParseBlocks(std::ifstream& f, uint32_t offset)
    {
        f.seekg(offset, std::ios::beg);

        auto identifier = ReadString<4>(f);
        uint32_t size = ReadInt32(f);

        std::string_view string {identifier.data(), 4};
        if (string == "INFO")
        {
            ReadInfo(f);
        }
        else if (string == "NAME")
        {
            ReadName(f, size);
        }
        else if (string == "CORE")
        {
            ReadCore(f);
        }
        else if (string == "MBC ")
        {
            ReadMBC(f, size);
        }
        else if (string == "END ")
        {
            return;
        }

        ParseBlocks(f, offset + size + 8);
    }


    void StateLoader::LoadState(const std::filesystem::path& file_path)
    {
        if (!m_cartridge.IsROMLoaded())
        {
            throw std::runtime_error{"You cannot load state without a loaded ROM."};
        }

        std::ifstream f {file_path, std::ios::binary | std::ios::in};
        if (!f)
        {
            throw std::runtime_error{"Could not open file for reading"};
        }

        // Read BESS Footer
        uint32_t offset = 0;
        if (ValidateBessFooter(f, offset))
        {
            std::cout << "Loading BESS save file" << std::endl;
            ParseBlocks(f, offset);
            m_dmg.SetState(DMG::PlayState::PLAY);
        }

        if (f.bad())
        {
            throw std::runtime_error{std::format("Failed to read from a file at: {}", file_path.string())};
        }

        f.close();
    }


    void StateLoader::LoadGameSave(const std::filesystem::path& folder_path)
    {
        if (!std::filesystem::exists(folder_path))
        {
            return;
        }

        if (!m_cartridge.IsROMLoaded())
        {
            throw std::runtime_error{"You cannot load state without a loaded ROM."};
        }

        std::ifstream f {folder_path, std::ios::binary | std::ios::in | std::ios::ate};
        if (!f)
        {
            throw std::runtime_error{"Could not open file for reading"};
        }

        std::vector<uint8_t> data{};

        const std::streamsize file_size = f.tellg();
        data.resize(file_size);

        f.seekg(0, std::ios::beg);

        f.read(reinterpret_cast<char*>(data.data()), file_size);

        m_cartridge.SetRAM(data);

        if (f.bad())
        {
            throw std::runtime_error{std::format("Failed to read from a file at: {}", folder_path.string())};
        }

        f.close();
    }
}
