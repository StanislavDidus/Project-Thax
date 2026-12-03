#include "Tests.hpp"
#include <filesystem>
#include <fstream>
#include <iostream>

#include "DMG/DMG.hpp"

using namespace dmg;
using namespace std::filesystem;

static bool CheckFailCondition(const DMG& dmg)
{
    const CPUInfo info = dmg.GetDMGInfo().cpu_info;
    return info.B == 0x42 &&
           info.C == 0x42 &&
           info.D == 0x42 &&
           info.E == 0x42 &&
           info.H == 0x42 &&
           info.L == 0x42;
}

static bool CheckSuccessCondition(const DMG& dmg)
{
    const CPUInfo info = dmg.GetDMGInfo().cpu_info;
    return info.B == 3  &&
           info.C == 5  &&
           info.D == 8  &&
           info.E == 13 &&
           info.H == 21 &&
           info.L == 34;
}

static bool CheckStall(const std::chrono::time_point<std::chrono::system_clock>& start)
{
    static constexpr float stall_time = 5.0f;
    const auto end = std::chrono::system_clock::now();
    const auto duration = std::chrono::floor<std::chrono::seconds>(end - start);
    return static_cast<float>(duration.count()) > stall_time;
}

static void RunMooneyeTest(const path& file)
{
    DMG dmg {};
    dmg.LoadROM(file);

    auto now = std::chrono::system_clock::now();
    do
    {
        dmg.StepInstruction();
    } while (!CheckFailCondition(dmg) && !CheckSuccessCondition(dmg) && !CheckStall(now));

    if (CheckFailCondition(dmg))
    {
        std::cerr << file.filename().string() << " - Failed" << std::endl;
    }
    else if (CheckSuccessCondition(dmg))
    {
        std::cout << file.filename().string() << " - Passed" << std::endl;
    }
    else if (CheckStall(now))
    {
        std::cerr << file.filename().string() << " - Stalled" << std::endl;
    }
}

static void ScanDirectory(const path& root)
{
    for (const auto& file : directory_iterator(root))
    {
        if (file.path().extension() == ".gb" && !is_directory(file))
        {
            RunMooneyeTest(file);
        }

        if (is_directory(file))
        {
            ScanDirectory(file.path());
        }
    }
}

void CheckMooneye(const path& path)
{
    if (!is_directory(path))
    {
        std::cerr << "Given path to mooneye test does not lead to a directory: " << path << std::endl;
        return;
    }

    ScanDirectory(path);
}
