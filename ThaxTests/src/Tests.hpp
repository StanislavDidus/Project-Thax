#pragma once
#include <filesystem>

int CheckSST(const std::filesystem::path& path);
void CheckMooneye(const std::optional<std::filesystem::path>& bootrom, const std::filesystem::path& path);
void CheckBlargg(const std::filesystem::path& path);
