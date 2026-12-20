#pragma once
#include <cstdint>
#include <fstream>

namespace dmg
{
    inline void WriteInt8(std::ofstream& f, const uint8_t i)
    {
        f.write(reinterpret_cast<const char*>(&i), 1);
    }
    inline void WriteInt16(std::ofstream& f, uint16_t i)
    {
        const uint8_t low = i & 0xFF;
        const uint8_t high = (i & 0xFF00) >> 8;
        WriteInt8(f, low);
        WriteInt8(f, high);
    }

    inline void WriteInt32(std::ofstream& f, uint32_t i)
    {
        const uint16_t low = i & 0xFFFF;
        const uint16_t high = (i & 0xFFFF0000) >> 16;
        WriteInt16(f, low);
        WriteInt16(f, high);
    }

    inline uint8_t ReadInt8(std::ifstream& f)
    {
        uint8_t data = 0;
        f.read(reinterpret_cast<char*>(&data), sizeof(data));
        return data;
    }

    inline uint16_t ReadInt16(std::ifstream& f)
    {
        const uint8_t low = ReadInt8(f);
        const uint8_t high = ReadInt8(f);

        return (static_cast<uint16_t>(high) << 8) | low;
    }

    inline uint32_t ReadInt32(std::ifstream& f)
    {
        const uint16_t low = ReadInt16(f);
        const uint16_t high = ReadInt16(f);

        return (static_cast<uint32_t>(high) << 16) | low;
    }

    template<size_t size>
    static std::array<char, size> ReadString(std::ifstream& f)
    {
        std::array<char, size> data {};
        f.read(data.data(), size);
        return data;
    }
}
