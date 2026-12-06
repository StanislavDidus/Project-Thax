#include "STATRegister.hpp"

#include "Utils/Math.hpp"

namespace dmg
{
    uint8_t STATRegister::Read() const
    {
        return m_data;
    }

    void STATRegister::Write(uint8_t data)
    {
        m_data = data & 0b11111000;
    }

    bool STATRegister::Update(PPUMode mode, bool lcyly)
    {
        // Update bit 2 of STAT
        SetBit(m_data, 2, lcyly);

        // Update bit 0 and 1 of STAT
        switch (mode)
        {
        case PPUMode::NONE:
        case PPUMode::HBLANK:
            m_data = (m_data & 0xFC) | 0b00;
            break;
        case PPUMode::VBLANK:
            m_data = (m_data & 0xFC) | 0b01;
            break;
        case PPUMode::OAM_SCAN:
            m_data = (m_data & 0xFC) | 0b10;
            break;
        case PPUMode::DRAWING_PIXELS:
            m_data = (m_data & 0xFC) | 0b11;
            break;
        }

        const bool line =
        (IsLYCIntSelect()   && lcyly) ||
        (IsMode2InSelect()  && mode == PPUMode::OAM_SCAN) ||
        (IsMode1InSelect()  && mode == PPUMode::VBLANK) ||
        (IsMode0InSelect()  && mode == PPUMode::HBLANK);

        const bool rising = line && !m_active;
        m_active = line;
        return rising;
    }

    bool STATRegister::IsLYCIntSelect() const
    {
        return GetBit(m_data, 6);
    }

    bool STATRegister::IsMode2InSelect() const
    {
        return GetBit(m_data, 5);
    }

    bool STATRegister::IsMode1InSelect() const
    {
        return GetBit(m_data, 4);
    }

    bool STATRegister::IsMode0InSelect() const
    {
        return GetBit(m_data, 3);
    }
}
