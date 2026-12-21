#include "../../include/DMG/Utils/Paths.hpp"
#include "Precompiled.hpp"

namespace dmg
{
    std::filesystem::path to_path(const std::string_view path)
    {
        return std::filesystem::path{path}.lexically_normal();
    }

    std::filesystem::path get_data_directory()
    {
        return "data";
    }

    std::filesystem::path get_saves_directory()
    {
        return get_data_directory() / "saves";
    }

    std::filesystem::path get_states_directory()
    {
        return get_data_directory() / "states";
    }

    std::filesystem::path get_saves_path(const std::string_view saves_relative_path)
    {
        return get_saves_directory() / to_path(saves_relative_path);
    }

    std::filesystem::path get_states_path(const std::string_view states_relative_path)
    {
        return get_states_directory() / to_path(states_relative_path);
    }
}
