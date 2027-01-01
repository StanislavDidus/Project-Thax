#pragma once

#include <filesystem>
#include <fstream>
#include <vector>
#include <memory>
#include <iostream>

#include "DMG/Utils/Logger.hpp"

namespace dmg
{
    struct ROMEntry
    {
        std::string name;
        std::filesystem::path path;
        ROMEntry* parent = nullptr;
        std::vector<std::unique_ptr<ROMEntry>> children;
        bool is_directory = false;
        bool closed_directory = false;
    };

    struct Config
    {
        std::filesystem::path rom_folder {""};
        int bootrom_load_option = 0; // 0 - Default values 1 - specify bootrom file
        std::filesystem::path bootrom_file {""};
        int theme = 0;

        // Sound
        bool channel1 = true;
        bool channel2 = true;
        bool channel3 = true;
        bool channel4 = true;

        float volume = 100.0f;
    };

    inline void ScanDirectory(const std::filesystem::path& path, ROMEntry* parent)
    {
        for (const auto& file : std::filesystem::directory_iterator(path))
        {
            if (file.path().extension() != ".gb" && !file.is_directory())
                continue;

            auto root_entry = std::make_unique<ROMEntry>();
            root_entry->name = file.path().filename().string();
            root_entry->path = file.path();
            root_entry->parent = parent;
            root_entry->is_directory = file.is_directory();

            ROMEntry* root = root_entry.get();
            parent->children.push_back(std::move(root_entry));

            if (file.is_directory())
                ScanDirectory(file.path(), root);
        }
    }

    inline std::unique_ptr<ROMEntry> SearchROMs(const std::filesystem::path& path)
    {
        if (!std::filesystem::is_directory(path))
        {
            std::cerr << "Trying to load ROMs from not a folder or this folder doesn't exist." << std::endl;
            return nullptr;
        }

        auto root_entry = std::make_unique<ROMEntry>();
        root_entry->name = path.filename().string();
        root_entry->path = path;
        root_entry->parent = nullptr;
        root_entry->is_directory = true;

        ROMEntry* root = root_entry.get();

        ScanDirectory(path, root);

        return std::move(root_entry);
    }

    inline std::optional<Config> LoadConfig()
    {
        std::ifstream file{"data/internal/config.txt"};
        if (!file)
        {
            return std::nullopt;
        }

        Config c {};

        std::string rom, boot, opt, theme, channel1, channel2, channel3, channel4;

        if (!std::getline(file, rom)   ||
        !std::getline(file, opt)   ||
        !std::getline(file, boot)  ||
        !std::getline(file, theme) ||
        !std::getline(file, channel1)   ||
        !std::getline(file, channel2)   ||
        !std::getline(file, channel3)   ||
        !std::getline(file, channel4))
            return std::nullopt;

        try
        {
            c.bootrom_load_option = std::stoi(opt);
            c.theme = std::stoi(theme);
            c.channel1 = std::stoi(channel1);
            c.channel2 = std::stoi(channel2);
            c.channel3 = std::stoi(channel3);
            c.channel4 = std::stoi(channel4);
        }
        catch (std::exception&)
        {
            return std::nullopt;
        }

        c.rom_folder = rom;
        c.bootrom_file = boot;

        return c;
    }

    inline void SaveConfig(const Config& c)
    {
        std::filesystem::create_directories("data/internal");
        std::ofstream file{"data/internal/config.txt"};
        if (!file)
        {
            std::cerr << "Could not create config.txt file for writing." << std::endl;
            return;
        }

        file << c.rom_folder.string() << '\n'
         << c.bootrom_load_option << '\n'
         << c.bootrom_file.string() << '\n'
         << c.theme << '\n'
         << c.channel1 << '\n'
         << c.channel2 << '\n'
         << c.channel2 << '\n'
         << c.channel4 << '\n';

        file.close();
    }
}
