#include "DMG/Utils/ConsoleSink.hpp"
#include "Precompiled.hpp"

void dmg::ConsoleSink::Write(const LogLevel log_level, std::string_view logger_name, std::string_view msg)
{
    const auto now = std::chrono::system_clock::now();
    const auto today = floor<std::chrono::days>(now);
    const std::chrono::hh_mm_ss time_of_day{floor<std::chrono::seconds>(now - today)};

    std::stringstream time;
    time <<  "[" << time_of_day.hours().count() << ":" << time_of_day.minutes().count() << ":" << time_of_day.seconds().count() << "]";

    std::cout << std::format("[{}] [{}] [{}] {}", time.str(), ToString(log_level), logger_name, msg) << std::endl;
}

std::string dmg::ConsoleSink::ToString(const LogLevel log_level)
{
    switch (log_level)
    {
    case LogLevel::TRACE: return "TRACE";
    case LogLevel::ERR: return "ERROR";
    case LogLevel::WARN: return "WARNING";
    case LogLevel::INFO: return "INFO";
    }
    return {};
}
