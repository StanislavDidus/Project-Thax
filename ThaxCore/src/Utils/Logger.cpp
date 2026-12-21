#include "DMG/Utils/Logger.hpp"

#include "Precompiled.hpp"

namespace dmg
{
    Logger::Logger(const std::string_view name)
    {
        m_name = name;
    }

    Logger::Logger(const std::string_view name, Sink& sink)
    {
        m_name = name;
        m_sink = &sink;
    }

    void Logger::SetSink(Sink& sink)
    {
        m_sink = &sink;
    }
}
