#include "TestBus.hpp"
#include "Precompiled.hpp"

void dmg::TestBus::Clear()
{
    m_data.fill(0);
}

uint8_t dmg::TestBus::Read(const uint16_t address) const
{
    return m_data[address];
}

void dmg::TestBus::Write(const uint16_t address, const uint8_t value)
{
    m_data[address] = value;
}

void dmg::TestBus::Idle()
{
}
