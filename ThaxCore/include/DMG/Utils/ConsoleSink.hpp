#pragma once
#include "Logger.hpp"

namespace dmg
{
    class ConsoleSink : public Sink
    {
    public:
        ConsoleSink() = default;
        ~ConsoleSink() override = default;

        void Write(LogLevel log_level, std::string_view logger_name, std::string_view msg) override;
    private:
        static std::string ToString(LogLevel log_level);
    };
}
