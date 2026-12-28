#include "DMG/Utils/Logger.hpp"

#include "Precompiled.hpp"

namespace dmg
{
    Logger::Logger(const std::string_view name)
    {
        m_name = name;
    }

    void Logger::SetSink(const std::shared_ptr<Sink>& sink)
    {
        m_sink = sink;
    }

    void Logger::RemoveSink()
    {
        m_sink.reset();
    }
}
