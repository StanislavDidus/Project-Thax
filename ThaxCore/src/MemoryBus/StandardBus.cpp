#include "StandardBus.hpp"
#include "Precompiled.hpp"

#include "PPU/PPU.hpp"
#include "Miscellaneous/Cartridge.hpp"
#include "Miscellaneous/Timer.hpp"
#include "Miscellaneous/Joypad.hpp"
#include "Miscellaneous/SerialPort.hpp"
#include "Miscellaneous/DMAController.hpp"
#include "APU/APU.hpp"

dmg::StandardBus::StandardBus(
    Logger& logger,
    Cartridge& cartridge,
    InterruptController& interrupt_controller,
    Timer& timer,
    SerialPort& serial_port,
    Joypad& joypad,
    PPU& ppu,
    DMAController& dma_controller,
    APU& apu
    )
    : m_logger(logger)
    , m_cartridge(cartridge)
    , m_interrupt_controller(interrupt_controller)
    , m_timer(timer)
    , m_serial_port(serial_port)
    , m_joypad(joypad)
    , m_ppu(ppu)
    , m_dma_controller(dma_controller)
    , m_apu(apu)
{

}

void dmg::StandardBus::Reset()
{
    RAM_N.fill(0);
    WRAM.fill(0);
    HRAM.fill(0);
}

uint8_t dmg::StandardBus::Read(const uint16_t address) const
{
    if (globals::ROM_0.Contains(address))
    {
        return m_cartridge.ReadROM(address);
    }
    if (globals::ROM_N.Contains(address))
    {
        return m_cartridge.ReadROM(address);
    }
    if (globals::VRAM.Contains(address))
    {
        return m_ppu.ReadVRAM(address - globals::VRAM.m_start);
    }
    if (globals::EXTERNAL_RAM.Contains(address))
    {
        return m_cartridge.ReadRAM(address - globals::EXTERNAL_RAM.m_start);
    }
    if (globals::WRAM.Contains(address))
    {
        return WRAM[address - globals::WRAM.m_start];
    }
    if (globals::ECHO.Contains(address))
    {
        return WRAM[address - globals::ECHO.m_start];
    }
    if (globals::OAM.Contains(address))
    {
        return m_ppu.ReadOAM(address - globals::OAM.m_start);
    }
    if (globals::UNUSABLE.Contains(address))
    {
        return 0xFF;
    }
    if (globals::IO.Contains(address))
    {
        if (globals::PPU_IO.Contains(address))
        {
            return m_ppu.ReadIO(address - globals::PPU_IO.m_start);
        }
        if (globals::APU_IO.Contains(address))
        {
            return m_apu.Read(address - globals::APU_IO.m_start);
        }

        switch (address)
        {
        case 0xFF00:
            return m_joypad.Read();
        case 0xFF01:
            return m_serial_port.ReadSB();
        case 0xFF02:
            return m_serial_port.ReadSC();
        case 0xFF0F:
            return m_interrupt_controller.ReadIF();
        case 0xFF04:
            return m_timer.ReadDIV();
        case 0xFF05:
            return m_timer.ReadTIMA();
        case 0xFF06:
            return m_timer.ReadTMA();
        case 0xFF07:
            return m_timer.ReadTAC();
        case 0xFF44:
            return 0x90;
        case 0xFF50:
            return m_cartridge.GetBootromRegisterValue();
        default: return globals::GARBAGE;
        }
    }
    if (globals::HRAM.Contains(address))
    {
        return HRAM[address - globals::HRAM.m_start];
    }
    if (globals::IE.Contains(address))
    {
        return m_interrupt_controller.ReadIE();
    }

    return 0x00;
}

void dmg::StandardBus::Write(const uint16_t address, const uint8_t value)
{
    if (globals::ROM_0.Contains(address) || globals::ROM_N.Contains(address))
    {
        m_cartridge.WriteROM(address, value);
    }
    else if (globals::VRAM.Contains(address))
    {
        m_ppu.WriteVRAM(address - globals::VRAM.m_start, value);
    }
    else if (globals::EXTERNAL_RAM.Contains(address))
    {
        m_cartridge.WriteRAM(address - globals::EXTERNAL_RAM.m_start, value);
    }
    else if (globals::WRAM.Contains(address))
    {
        WRAM[address - globals::WRAM.m_start] = value;
    }
    else if (globals::ECHO.Contains(address))
    {
        WRAM[address - globals::ECHO.m_start] = value;
    }
    else if (globals::OAM.Contains(address))
    {
        m_ppu.WriteOAM(address - globals::OAM.m_start, value);
    }
    else if (globals::UNUSABLE.Contains(address))
    {
        //
    }
    else if (globals::IO.Contains(address))
    {
        if (globals::PPU_IO.Contains(address))
        {
            m_ppu.WriteIO(address - globals::PPU_IO.m_start, value);
        }
        if (globals::APU_IO.Contains(address))
        {
            m_apu.Write(address - globals::APU_IO.m_start, value);
        }

        switch (address)
        {
        case 0xFF00:
            m_joypad.Write(value);
            break;
        case 0xFF01:
            m_serial_port.WriteSB(value);
            break;
        case 0xFF02:
            m_serial_port.WriteSC(value);
            break;
        case 0xFF0F:
            m_interrupt_controller.WriteIF(value);
            break;
        case 0xFF04:
            m_timer.WriteDIV(value);
            break;
        case 0xFF05:
            m_timer.WriteTIMA(value);
            break;
        case 0xFF06:
            m_timer.WriteTMA(value);
            break;
        case 0xFF07:
            m_timer.WriteTAC(value);
            break;
        case 0xFF50:
            m_cartridge.UnmapBootrom();
            break;
        default: ;
        }
    }
    else if (globals::HRAM.Contains(address))
    {
        HRAM[address - globals::HRAM.m_start] = value;
    }
    else if (globals::IE.Contains(address))
    {
        m_interrupt_controller.WriteIE(value);
    }
}

bool dmg::StandardBus::IsDmaActive() const
{
    return m_dma_controller.IsActive();
}
