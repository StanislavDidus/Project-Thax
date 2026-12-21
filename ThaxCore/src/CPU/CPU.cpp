#include "CPU.hpp"

#include "Precompiled.hpp"

dmg::CPU::CPU(Logger& logger, Bus& bus, InterruptController& interrupt_controller, const std::function<void()>& update_system_callback)
    : AF{A, F}
    , BC{ B, C}
    , DE{ D, E}
    , HL{H, L}
    , m_interrupt_controller(interrupt_controller)
    , m_bus(bus)
    , m_logger(logger)
    , m_update_system_callback(update_system_callback)
{
    if constexpr (WRITE_DOCTOR_LOGS)
    {
        CreateLog();
    }

    Reset();
}

void dmg::CPU::SetRegisters(const CPUInfo& register_info)
{
    PC.WriteWord(register_info.PC);
    SP.WriteWord(register_info.SP);
    A.Write(register_info.A);
    B.Write(register_info.B);
    C.Write(register_info.C);
    D.Write(register_info.D);
    E.Write(register_info.E);
    F.Write(register_info.F);
    H.Write(register_info.H);
    L.Write(register_info.L);
    IME = register_info.IME;
    m_current_state = static_cast<State>(register_info.CPU_State);
}

void dmg::CPU::ResetCycles()
{
    m_cycles = 0;
}

void dmg::CPU::SetMemoryEventsCapture(const bool value)
{
    m_capture_memory_events = value;
}

const std::vector<dmg::MemoryEvent>& dmg::CPU::GetMemoryEvents() const
{
    return m_memory_events;
}

void dmg::CPU::Step()
{
    // Write CPU log information in a file for debugging
    if constexpr (WRITE_DOCTOR_LOGS)
    {
        WriteLog();
    }

    uint8_t opcode;

    if (halt_bug)
    {
        opcode = ReadMemory(PC.ReadWord());
        halt_bug = false;
    }
    else
    {
        opcode = Fetch();
    }

    m_control_unit.ExecuteOpcode(opcode);

    if (!set_IME_delay && set_IME)
    {
        set_IME = false;
        IME = true;
    }
    if (set_IME_delay && set_IME)
    {
        set_IME_delay = false;
    }
}

void dmg::CPU::Reset()
{
    PC.WriteWord(0x0100);
    SP.WriteWord(0xFFFE);
    A.Write(0x01);
    F.Write(0x00);
    B.Write(0xFF);
    C.Write(0x13);
    D.Write(0x00);
    E.Write(0xC1);
    H.Write(0x84);
    L.Write(0x03);

    m_cycles = 0;

    m_current_state = State::NORMAL;

    IME = false;
    set_IME = false;
    set_IME_delay = false;
    halt_bug = false;

    m_capture_memory_events = false;
    m_memory_events.clear();
}

void dmg::CPU::StartFromBootrom()
{
    PC.WriteWord(0x000);
}

bool dmg::CPU::HandleInterrupts()
{
    if (IME && m_interrupt_controller.IsInterruptPending())
    {
        // M1-2
        Idle();
        Idle();

        // M3
        WriteMemory(--SP, PC.ReadHigh());

        // IE cancel
        // See if any interrupt is pending since the memory write
        // could have modified the value of EI
        auto new_result = m_interrupt_controller.GetPendingInterrupt();
        bool reset_pc = true;
        if (new_result.has_value())
        {
            m_interrupt_controller.ResetIF(new_result.value());
            reset_pc = false;
        }

        // M4
        WriteMemory(--SP, PC.ReadLow());

        // M5
        Idle();

        if (!reset_pc)
        {
            switch (new_result.value())
            {
            case InterruptController::VBLANK: // VBLANK
                PC.WriteWord(0x40);
                break;
            case InterruptController::LCD: // LCD
                PC.WriteWord(0x48);
                break;
            case InterruptController::Timer: // Timer
                PC.WriteWord(0x50);
                break;
            case InterruptController::Serial: // Serial
                PC.WriteWord(0x58);
                break;
            case InterruptController::Joypad: // Joypad
                PC.WriteWord(0x60);
                break;
            default:
                PC.WriteWord(0);
                break;
            }
        }
        else
        {
            PC.WriteWord(0);
        }

        IME = false;

        return true;
    }

    return false;
}

void dmg::CPU::UnHalt()
{
    m_current_state = State::NORMAL;
}

bool dmg::CPU::IsHalted() const
{
    return m_current_state == State::HALT;
}

bool dmg::CPU::IsStopped() const
{
    return m_current_state == State::STOP;
}

bool dmg::CPU::IsIMESet() const
{
    return IME;
}

dmg::CPUInfo dmg::CPU::GetCPUInfo() const
{
    return CPUInfo
    {
        .F = F.Read(),
        .A = A.Read(),
        .B = B.Read(),
        .C = C.Read(),
        .D = D.Read(),
        .E = E.Read(),
        .H = H.Read(),
        .L = L.Read(),
        .PC = PC.ReadWord(),
        .SP = SP.ReadWord(),
        .IME = IME,
        .CPU_State = static_cast<uint8_t>(m_current_state)
    };
}

uint8_t dmg::CPU::Fetch()
{
    return ReadMemory(PC++);
}


int dmg::CPU::GetCycles() const
{
    return m_cycles;
}

void dmg::CPU::Idle()
{
    // Update system
    m_update_system_callback();

    // Capture idle memory event
    if (m_capture_memory_events)
        m_memory_events.emplace_back(m_memory_events.back().address, m_memory_events.back().data, false, false);

    // Advance global cycles
    m_cycles += 4;

}

uint8_t dmg::CPU::ReadMemory(uint16_t address)
{
    // Update system
    m_update_system_callback();

    // Read Data
    uint8_t result;

    if (m_bus.IsDmaActive() && globals::OAM.Contains(address))
        result = globals::GARBAGE;
    else
        result = m_bus.Read(address);
    /*
    else
    {
        DMG_WARN("CPU trying to read memory outside of HRAM during DMA transfer.");
    }
    */

    // Capture memory read event
    if (m_capture_memory_events)
        m_memory_events.emplace_back(address, m_bus.Read(address), true, false);

    // Advance global cycles
    m_cycles += 4;

    return result;
}

void dmg::CPU::WriteMemory(const uint16_t address, const uint8_t value)
{
    // Update system
    m_update_system_callback();

    // Write data
    //if ((m_bus.IsDmaActive() && globals::HRAM.Contains(address)) || !m_bus.IsDmaActive())
    if (!(m_bus.IsDmaActive() && globals::OAM.Contains(address)))
        m_bus.Write(address, value);
    /*
    else
    {
        DMG_WARN("CPU trying to write memory outside of HRAM during DMA transfer.");
    }
    */

    // Capture write event
    if (m_capture_memory_events)
        m_memory_events.emplace_back(address, value, false, true);

    // Advance global cycles
    m_cycles += 4;
}

void dmg::CPU::CreateLog()
{
    log_file = std::ofstream{"cpu_log.txt", std::ios::out};
    if (!log_file)
    {
        m_logger.Error("Could not create log file for writing.");
    }

}

void dmg::CPU::WriteLog()
{
    auto hex = [&](int value, int width)
    {
        log_file << std::setw(width) << std::setfill('0') << std::hex << std::uppercase << value;
    };

    uint16_t pc = PC.ReadWord();

    log_file << "A:";  hex(A.Read(), 2);
    log_file << " F:"; hex(F.Read(), 2);
    log_file << " B:"; hex(B.Read(), 2);
    log_file << " C:"; hex(C.Read(), 2);
    log_file << " D:"; hex(D.Read(), 2);
    log_file << " E:"; hex(E.Read(), 2);
    log_file << " H:"; hex(H.Read(), 2);
    log_file << " L:"; hex(L.Read(), 2);
    log_file << " SP:"; hex(SP.ReadWord(), 4);
    log_file << " PC:"; hex(pc, 4);
    log_file << " PCMEM:";
    hex(ReadMemory(pc), 2);                                  log_file << ",";
    hex(ReadMemory(static_cast<uint16_t>(pc + 1)), 2);       log_file << ",";
    hex(ReadMemory(static_cast<uint16_t>(pc + 2)), 2);      log_file << ",";
    hex(ReadMemory(static_cast<uint16_t>(pc + 3)), 2);      log_file << "\n";
}
