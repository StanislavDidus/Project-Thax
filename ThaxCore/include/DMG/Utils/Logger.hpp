#pragma once

#include <format>

namespace dmg
{
    enum class LogLevel
    {
        TRACE,
        INFO,
        WARN,
        ERR
    };

    class Sink
    {
    public:
        Sink() = default;
        virtual ~Sink() = default;

        virtual void Write(LogLevel log_level, std::string_view logger_name, std::string_view msg) = 0;
    };

    class Logger
    {
    public:
        explicit Logger(std::string_view name);
        ~Logger() = default;

        void SetSink(const std::shared_ptr<Sink>& sink);
        void RemoveSink();

        template<typename... Args>
        void Log(const LogLevel log_level, std::format_string<Args...> fmt, Args&&... args) const
        {
            if (m_sink)
            {
                m_sink->Write(log_level, m_name, std::format(fmt, std::forward<Args>(args)...));
            }
        }

        template<typename... Args>
        void Info(std::format_string<Args...> fmt, Args&&... args) const
        {
            Log(LogLevel::INFO, fmt, std::forward<Args>(args)...);
        }
        template<typename... Args>
        void Warn(std::format_string<Args...> fmt, Args&&... args) const
        {
            Log(LogLevel::WARN, fmt, std::forward<Args>(args)...);
        }
        template<typename... Args>
        void Error(std::format_string<Args...> fmt, Args&&... args) const
        {
            Log(LogLevel::ERR, fmt, std::forward<Args>(args)...);
        }
    private:
        std::string m_name {};
        std::shared_ptr<Sink> m_sink;
    };
}

#define DMG_TRACE(logger, ...) (logger).Log(dmg::LogLevel::TRACE, __VA_ARGS__)
#define DMG_CHECK(cond) if(!(cond)) throw dmg::DMGError{"DMG Check Failed!"}
#define DMG_ASSERT(cond) if(!(cond)) throw dmg::DMGError{"DMG Assertion Failed!"}

#ifdef NDEBUG
#undef DMG_TRACE
#define DMG_TRACE(...) ((void)0)
#undef DMG_ASSERT
#define DMG_ASSERT(...) ((void)0)
#endif
