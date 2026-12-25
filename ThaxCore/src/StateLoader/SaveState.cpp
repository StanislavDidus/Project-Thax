#include "IOHelpers.hpp"
#include "StateLoader.hpp"
#include "Precompiled.hpp"
#include "DMG/DMG.hpp"
#include "DMG/Utils/DMGError.hpp"

namespace dmg
{
    void StateLoader::WriteBufferData(std::ofstream& f) const
    {
        const auto& info = m_dmg.GetDMGInfo();

        // 'WORK RAM'
        for (uint16_t address = 0xC000; address < 0xE000; ++address)
        {
            WriteInt8(f, m_dmg.ReadMemory(address));
        }

        // 'VRAM'
        for (const auto& byte : info.ppu_info->vram)
        {
            WriteInt8(f, byte);
        }

        // 'MBC RAM'
        for (const auto& byte : info.cartridge_info->ram)
        {
            WriteInt8(f, byte);
        }

        // 'OAM'
        for (const auto& byte : info.ppu_info->oam)
        {
            WriteInt8(f, byte);
        }

        // 'HRAM'
        for (uint16_t address = 0xFF80; address < 0xFFFF; ++address)
        {
            WriteInt8(f, m_dmg.ReadMemory(address));
        }
    }

    void StateLoader::WriteName(std::ofstream& f, const std::string_view data) const
    {
        // 'NAME'
        char name[4];
        std::memcpy(name, "NAME", 4);
        f.write(name, 4);

        // 'Size'
        const uint32_t size = data.size();
        WriteInt32(f, size);

        // 'Data' - name of this emulator
        f.write(data.data(), static_cast<std::streamsize>(data.size()));
    }

    void StateLoader::WriteInfo(std::ofstream& f, const char title[16], uint16_t checksum) const
    {
        // 'INFO'
        char name[4];
        std::memcpy(name, "INFO", 4);
        f.write(name, 4);

        // 'Size'
        constexpr uint32_t size = 18;
        WriteInt32(f, size);

        // 'Title'
        f.write(title, 16);

        // 'Checksum'
        WriteInt8(f, (checksum & 0xFF00) >> 8);
        WriteInt8(f, checksum & 0xFF);
    }

    void StateLoader::WriteCore(std::ofstream& f) const
    {
        // 'CORE'
        char name[4];
        std::memcpy(name, "CORE", 4);
        f.write(name, 4);

        // 'Size'
        constexpr uint32_t size = 0xD0;
        WriteInt32(f, size);

        // 'Major/Minor Version'
        constexpr uint16_t major = 1;
        constexpr uint16_t minor = 1;
        WriteInt16(f, major);
        WriteInt16(f, minor);

        // 'Model identifier'
        char model[4];
        std::memcpy(model, "GD  ", 4);
        f.write(model, 4);

        // 'Register info'
        const auto& info = m_dmg.GetDMGInfo();
        const auto& cpu_info = info.cpu_info;

        auto write_two_byte_register = [&f](const uint8_t a, const uint8_t b)
        {
            const uint16_t ab = (a << 8) | b;
            WriteInt16(f, ab);
        };

        WriteInt16(f, cpu_info.PC);
        write_two_byte_register(cpu_info.A, cpu_info.F);
        write_two_byte_register(cpu_info.B, cpu_info.C);
        write_two_byte_register(cpu_info.D, cpu_info.E);
        write_two_byte_register(cpu_info.H, cpu_info.L);
        WriteInt16(f, cpu_info.SP);
        WriteInt8(f, cpu_info.IME);
        WriteInt8(f, info.interrupt_controller_info.IE);
        WriteInt8(f, cpu_info.CPU_State);
        WriteInt8(f, uint8_t{0});

        // IO
        for (uint16_t address = 0xFF00; address < 0xFF80; ++address)
        {
            WriteInt8(f, m_dmg.ReadMemory(address));
        }

        // WRAM
        WriteInt32(f, uint32_t{8'192});
        WriteInt32(f, uint32_t{0});
        // VRAM
        WriteInt32(f, uint32_t{8'192});
        WriteInt32(f, uint32_t{8'192});
        // MBC RAM
        WriteInt32(f, info.cartridge_info->ram.size());
        WriteInt32(f, uint32_t{16'384});
        // OAM
        WriteInt32(f, uint32_t{160});
        WriteInt32(f, uint32_t{16'384} + info.cartridge_info->ram.size());
        // HRAM
        WriteInt32(f, uint32_t{127});
        WriteInt32(f, uint32_t{16'384} + info.cartridge_info->ram.size() + 160);

        WriteInt32(f, 0);
        WriteInt32(f, 0);
        WriteInt32(f, 0);
        WriteInt32(f, 0);
    }

    void StateLoader::WriteEnd(std::ofstream& f) const
    {
        // 'END'
        char name[4];
        std::memcpy(name, "END ", 4);
        f.write(name, 4);

        uint32_t size = 0;
        WriteInt32(f, size);
    }

    void StateLoader::WriteMBC(std::ofstream& f) const
    {
        // 'MBC'
        char name[4];
        std::memcpy(name, "MBC ", 4);
        f.write(name, 4);

        const auto cartridge_info = m_dmg.GetDMGInfo().cartridge_info.value();
        const uint32_t size = cartridge_info.mbc_registers.size() * 3;
        WriteInt32(f, size);

        for (const auto& reg : cartridge_info.mbc_registers)
        {
            WriteInt16(f, reg.address);
            WriteInt8(f, reg.value);
        }
    }

    void StateLoader::WriteFooter(std::ofstream& f, const uint32_t start, const char tag[4]) const
    {
        WriteInt32(f, start);
        f.write(tag, 4);
    }

    void StateLoader::SaveState(const std::filesystem::path& file_path) const
    {
        if (m_dmg.GetState() == DMG::PlayState::IDLE) return;

        std::filesystem::create_directories(file_path.parent_path());

        std::ofstream f {file_path, std::ios::binary | std::ios::out};
        if (!f)
        {
            throw std::runtime_error{"Could not open file for writing"};
        }

        const auto& info = m_dmg.GetDMGInfo();
        const auto& cartridge_info = info.cartridge_info;

        WriteBufferData(f);

        uint32_t start = f.tellp();

        WriteName(f, "Modest Emulator");
        WriteInfo(f, cartridge_info->game_name, cartridge_info->global_checksum);
        WriteCore(f);
        WriteMBC(f);
        WriteEnd(f);
        WriteFooter(f, start, "BESS");

        if (f.bad())
        {
            throw std::runtime_error{std::format("Failed to write a file at: {}", file_path.string())};
        }

        f.close();
    }


    void StateLoader::SaveGame(const std::filesystem::path& folder_path) const
    {
        const auto cartridge_info = m_dmg.GetDMGInfo().cartridge_info.value();

        std::filesystem::create_directories(folder_path.parent_path());
        std::ofstream f{folder_path, std::ios::binary | std::ios::out};
        if (!f)
        {
            throw DMGError{std::format("Could not open file for writing at {}", folder_path.string())};
        }

        for (const auto& byte : cartridge_info.ram)
        {
            WriteInt8(f, byte);
        }

        if (f.bad())
        {
            throw DMGError{std::format("Failed writing to a file at {}", folder_path.string())};
        }

        f.close();
    }
}
