#pragma once
#include <filesystem>

namespace dmg
{
    std::filesystem::path to_path(std::string_view path);

    std::filesystem::path get_data_directory();

    std::filesystem::path get_saves_directory();

    std::filesystem::path get_states_directory();

    std::filesystem::path get_saves_path(std::string_view saves_relative_path);

    std::filesystem::path get_states_path(std::string_view states_relative_path);
}
