#pragma once

#include <cstdint>
#include <fstream>
#include <iosfwd>

#include "ControlUnit.hpp"
#include "DMG/Info.hpp"
#include "MemoryBus/Bus.hpp"
#include "Registers/ByteRegister.hpp"
#include "Registers/ByteRegisterPair.hpp"
#include "Registers/FlagRegister.hpp"
#include "Registers/TwoByteRegister.hpp"
#include "Miscellaneous/InterruptController.hpp"

namespace dmg
{
    class CPU
    {
    public:
        enum class State: uint8_t
        {
            NORMAL,
            HALT,
            STOP,
        };

        explicit CPU(Logger& logger, Bus& bus, InterruptController& interrupt_controller, const std::function<void()>& update_system_callback);

        void Step();
        void Reset();

        void StartFromBootrom();

        bool HandleInterrupts();

        void UnHalt();

        [[nodiscard]] bool IsHalted() const;
        [[nodiscard]] bool IsStopped() const;

        [[nodiscard]] bool IsIMESet() const;

        [[nodiscard]] CPUInfo GetCPUInfo() const;
        void SetRegisters(const CPUInfo& register_info);

        void ResetCycles();
        void Idle();
        [[nodiscard]] int GetCycles() const;

        void SetMemoryEventsCapture(bool value);
        [[nodiscard]] const std::vector<MemoryEvent>& GetMemoryEvents() const;
    private:

        uint8_t Fetch();
        [[nodiscard]] uint8_t ReadMemory(uint16_t address);
        void WriteMemory(uint16_t address, uint8_t value);

        void CreateLog();
        void WriteLog();
        std::ofstream log_file{};

        ByteRegister A {};
        FlagRegister F {};
        ByteRegister B {};
        ByteRegister C {};
        ByteRegister D {};
        ByteRegister E {};
        ByteRegister H {};
        ByteRegister L {};
        ByteRegisterPair AF, BC, DE, HL;

        TwoByteRegister PC {};
        TwoByteRegister SP {};

        ControlUnit m_control_unit {*this};
        InterruptController& m_interrupt_controller;
        Bus& m_bus;
        Logger& m_logger;

        std::function<void()> m_update_system_callback {};

        int m_cycles = 0;

        bool m_capture_memory_events = false;
        std::vector<MemoryEvent> m_memory_events {};

        bool IME = false;
        bool set_IME = false;
        bool set_IME_delay = false;

        bool halt_bug = false;

        State m_current_state = State::NORMAL;

        friend class ControlUnit;
    };
}
