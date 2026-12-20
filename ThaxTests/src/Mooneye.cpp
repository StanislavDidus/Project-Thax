#include "Tests.hpp"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <mutex>
#include <thread>
#include <condition_variable>

#include "DMG/DMG.hpp"

using namespace dmg;
using namespace std::filesystem;

static std::vector<std::thread> threads;

static int global_id = 0;
static int current_id = 0;
static int tests_passed = 0;
static int tests_total = 0;
static std::mutex mtx {};
static std::condition_variable cv {};

static std::optional<path> bootrom_path = std::nullopt;

static bool CheckFailCondition(const DMG& dmg, const CPUInfo& info)
{
    return info.B == 0x42 &&
           info.C == 0x42 &&
           info.D == 0x42 &&
           info.E == 0x42 &&
           info.H == 0x42 &&
           info.L == 0x42;
}

static bool CheckSuccessCondition(const DMG& dmg, const CPUInfo& info)
{
    return info.B == 3  &&
           info.C == 5  &&
           info.D == 8  &&
           info.E == 13 &&
           info.H == 21 &&
           info.L == 34;
}

static bool CheckStall(const std::chrono::time_point<std::chrono::steady_clock>& start)
{
    static constexpr float stall_time = 30.0f;
    const auto end = std::chrono::steady_clock::now();
    const auto duration = std::chrono::floor<std::chrono::seconds>(end - start);
    return static_cast<float>(duration.count()) > stall_time;
}

static void RunMooneyeTest(const path& file, int id)
{
    static std::mutex m;
    DMG dmg {};
    dmg.Reset();
    dmg.LoadROM(file);
    m.lock();
    if (bootrom_path)
        dmg.LoadBootrom(bootrom_path.value());
    m.unlock();

    CPUInfo info;
    auto now = std::chrono::steady_clock::now();
    do
    {
        dmg.StepInstruction();

        info = dmg.GetCPUInfo();

    } while (!CheckFailCondition(dmg, info) && !CheckSuccessCondition(dmg, info) && !CheckStall(now));

    std::unique_lock<std::mutex> lock(mtx);
    cv.wait(lock, [id]{return id == current_id; });

    if (CheckFailCondition(dmg, info))
    {
        std::cerr << file.filename().string() << " - Failed" << std::endl;
    }
    else if (CheckSuccessCondition(dmg, info))
    {
        tests_passed++;
        std::cout << file.filename().string() << " - Passed" << std::endl;
    }
    else if (CheckStall(now))
    {
        std::cerr << file.filename().string() << " - Stalled" << std::endl;
    }

    current_id++;
    tests_total++;
    cv.notify_all();
}

static void ScanDirectory(const path& root)
{
    for (const auto& file : directory_iterator(root))
    {
        if (file.path().extension() == ".gb" && !is_directory(file))
        {
            //RunMooneyeTest(file);
            std::thread t {RunMooneyeTest, file, global_id++};
            threads.push_back(std::move(t));
        }

        if (is_directory(file))
        {
            //std::cout << "----- Folder: " << file.path().filename() << " -----" << std::endl;
            ScanDirectory(file.path());
        }
    }
}

void CheckMooneye(const std::optional<path>& bootrom, const path& path)
{
    bootrom_path = bootrom;

    if (!is_directory(path))
    {
        std::cerr << "Given path to mooneye test does not lead to a directory: " << path << std::endl;
        return;
    }

    ScanDirectory(path);

    for (auto& t : threads)
    {
        t.join();
    }

    std::cout << "Tests passed: " << tests_passed << "/" << tests_total << std::endl;
    std::cout << "Finished Mooneye tests" << std::endl;
}
