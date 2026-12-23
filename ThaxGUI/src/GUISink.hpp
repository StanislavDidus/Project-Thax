#pragma once
#include "DMG/Utils/Logger.hpp"
#include <vector>
#include "DMG/Utils/Logger.hpp"

namespace dmg
{

    struct LogEntry
    {
        dmg::LogLevel log_level;
        std::string message;
    };

    class GUISink : public dmg::Sink
    {
    public:
        GUISink() = default;
        ~GUISink() override = default;

        [[nodiscard]] const std::vector<LogEntry>& GetLogs() const
        {
            return m_logs;
        }

        void ClearLogs()
        {
            m_logs.clear();
        }

        void Write(const dmg::LogLevel log_level, std::string_view logger_name, std::string_view msg) override
        {
            const std::string message = std::format("[{}] [{}] {}", ToString(log_level), logger_name, msg);
            m_logs.push_back(LogEntry{.log_level = log_level, .message = message});
        }
    private:
        std::vector<LogEntry> m_logs {};

        static std::string ToString(const dmg::LogLevel log_level)
        {
            switch (log_level)
            {
            case dmg::LogLevel::TRACE: return "TRACE";
            case dmg::LogLevel::ERR: return "ERROR";
            case dmg::LogLevel::WARN: return "WARNING";
            case dmg::LogLevel::INFO: return "INFO";
            default: ;
            }
            return {};
        }
    };

}
