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
static std::mutex mtx {};
static std::condition_variable cv {};

static bool CheckFailCondition(const DMG& dmg)
{
    const auto str = dmg.GetSerialOutput();
    return (str.find("Failure") != std::string::npos) || (str.find("Failed") != std::string::npos);
}

static bool CheckSuccessCondition(const DMG& dmg)
{
    const auto str = dmg.GetSerialOutput();
    return str.find("Passed") != std::string::npos;
}

static bool CheckStall(const std::chrono::time_point<std::chrono::system_clock>& start)
{
    static constexpr float stall_time = 10.0f;
    const auto end = std::chrono::system_clock::now();
    const auto duration = std::chrono::floor<std::chrono::seconds>(end - start);
    return static_cast<float>(duration.count()) > stall_time;
}

static void RunBlarggTest(const path& file, int id)
{
    static std::mutex m;
    DMG dmg {};
    dmg.CaptureSerialOutput(true);
    dmg.LoadROM(file);

    auto now = std::chrono::system_clock::now();
    do
    {
        dmg.StepInstruction();
    } while (!CheckFailCondition(dmg) && !CheckSuccessCondition(dmg) && !CheckStall(now));

    std::unique_lock<std::mutex> lock(mtx);
    cv.wait(lock, [id]{return id == current_id; });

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

    current_id++;
    cv.notify_all();
}

static void ScanDirectory(const path& root)
{
    for (const auto& file : directory_iterator(root))
    {
        if (file.path().extension() == ".gb" && !is_directory(file))
        {
            //RunMooneyeTest(file);
            std::thread t {RunBlarggTest, file, global_id++};
            threads.push_back(std::move(t));
        }

        if (is_directory(file))
        {
            //std::cout << "----- Folder: " << file.path().filename() << " -----" << std::endl;
            ScanDirectory(file.path());
        }
    }
}

void CheckBlargg(const path& path)
{
    if (!is_directory(path))
    {
        std::cerr << "Given path to blargg test does not lead to a directory: " << path << std::endl;
        return;
    }

    ScanDirectory(path);

    for (auto& t : threads)
    {
        t.join();
    }

    std::cout << "Finished Blargg tests" << std::endl;
}
