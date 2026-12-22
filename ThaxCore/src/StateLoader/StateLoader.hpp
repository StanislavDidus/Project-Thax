#pragma once

namespace dmg
{
    class DMAController;
    class Cartridge;
    class DMG;
}

namespace dmg
{
    class StateLoader
    {
    public:
        explicit StateLoader(DMG& dmg, Cartridge& cartridg, DMAController& dma_controller);
        ~StateLoader() = default;

        void SaveState(const std::filesystem::path& file_path) const;
        void LoadState(const std::filesystem::path& file_path);

        void SaveGame(const std::filesystem::path& folder_path) const;
        void LoadGameSave(const std::filesystem::path& folder_path);
    private:
        void WriteBufferData(std::ofstream& f) const;
        void WriteName(std::ofstream& f, std::string_view data) const;
        void WriteInfo(std::ofstream& f, const char title[16], uint16_t checksum) const;
        void WriteCore(std::ofstream& f) const;
        void WriteEnd(std::ofstream& f) const;
        void WriteMBC(std::ofstream& f) const;
        void WriteFooter(std::ofstream& f, uint32_t start, const char tag[4]) const;

        //bool ValidateBessFooter(std::ifstream& f, uint32_t& offset);
        void ReadMemoryRange(std::ifstream& f, uint32_t start);
        void ReadInfo(std::ifstream& f);
        void ReadName(std::ifstream& f, uint32_t size);
        void ReadCore(std::ifstream& f);
        void ReadMBC(std::ifstream& f, uint32_t size);
        void ParseBlocks(std::ifstream& f, uint32_t offset);

        DMG& m_dmg;
        Cartridge& m_cartridge;
        DMAController& m_dma_controller;
    };
}
