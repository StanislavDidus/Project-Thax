#pragma once

#include "Registers/AByteRegister.hpp"
#include "Registers/Address.hpp"
#include "Registers/ATwoByteRegister.hpp"

namespace dmg
{
    class CPU;

    class ControlUnit
    {
    public:
        explicit ControlUnit(CPU& cpu);

        void ExecuteOpcode(uint32_t opcode);
    private:
        void NOP();
        void STOP();
        void DI();
        void HALT();
        void RLCA();
        void RLA();
        void DAA();
        void SCF();
        void EI();
        void RRCA();
        void RRA();
        void CPL();
        void CCF();

        void JR_NZ();
        void JR_NC();
        void JR();
        void JR_Z(int8_t s8);
        void JR_C(int8_t s8);
        void JP();
        void JP(ATwoByteRegister& reg);
        void JP_NZ();
        void JP_NC();
        void JP_Z();
        void JP_C();
        void RST(uint8_t value);

        void LD(AByteRegister& dst, AByteRegister& src);
        void LD(Address address, AByteRegister& src);
        void LD(AByteRegister& reg, uint8_t d8);
        void LD(Address address, uint8_t d8);
        void LD(AByteRegister& reg, Address address);
        //uint32_t LD(ATwoByteRegister& dst, uint16_t src);
        void LD_SP_S8(ATwoByteRegister& dst);
        void LD_SP(ATwoByteRegister& dst);
        void LD_SP();

        void LD_internal_a8();
        void LD_internal_c();
        void LD_internal_a8_();
        void LD_internal_c_();
        void LD_a16();
        void LD_a16_();

        void LD(ATwoByteRegister& reg);

        void ADD(AByteRegister& dst, const AByteRegister& src);
        void ADD(AByteRegister& dst, Address address);
        void ADD(AByteRegister& dst, uint8_t d8);
        void ADD(ATwoByteRegister& dst, int8_t s8);
        void ADD(ATwoByteRegister& dst, ATwoByteRegister& src);
        void ADC(AByteRegister& src);
        void ADC(Address address);
        void ADC(uint8_t d8);

        void SUB(AByteRegister& a);
        void SUB(Address address);
        void SUB(uint8_t d8);
        void SBC(AByteRegister& reg);
        void SBC(Address address);
        void SBC(uint8_t d8);

        void AND(AByteRegister& a);
        void AND(Address address);
        void AND(uint8_t d8);
        void OR(const AByteRegister& a);
        void OR(Address address);
        void OR(uint8_t d8);
        void XOR(const AByteRegister& reg);
        void XOR(Address address);
        void XOR(uint8_t d8);
        void CP(const AByteRegister& reg);
        void CP(Address address);
        void CP(uint8_t d8);

        void INC(ATwoByteRegister& reg);
        void INC(AByteRegister& reg);
        void INC(Address address);
        void DEC(ATwoByteRegister& reg);
        void DEC(AByteRegister& reg);
        void DEC(Address address);

        void CALL_NZ();
        void CALL_NC();
        void CALL_Z();
        void CALL_C();
        void CALL();

        void RET_NZ();
        void RET_NC();
        void RET_Z();
        void RET_C();
        void RET();
        void RETI();

        void POP(ATwoByteRegister& reg);
        void PUSH(const ATwoByteRegister& reg);

        uint8_t ReadA8();
        uint16_t ReadD16();
        int8_t ReadS8();
        uint16_t ReadA16();
        uint8_t ReadD8();

        // CB
        void CB_Table();

        void RLC(AByteRegister& reg);
        void RL(AByteRegister& reg);
        void SLA(AByteRegister& reg);
        void SWAP(AByteRegister& reg);
        void BIT(uint8_t bit, const AByteRegister& reg);
        void RES(uint8_t bit, AByteRegister& reg);
        void SET(uint8_t bit, AByteRegister& reg);

        void RLC(Address address);
        void RL(Address address);
        void SLA(Address address);
        void SWAP(Address address);
        void BIT(uint8_t bit, Address address);
        void RES(uint8_t bit, Address address);
        void SET(uint8_t bit, Address address);

        void RRC(AByteRegister& reg);
        void RR(AByteRegister& reg);
        void SRA(AByteRegister& reg);
        void SRL(AByteRegister& reg);

        void RRC(Address address);
        void RR(Address address);
        void SRA(Address address);
        void SRL(Address address);

        CPU& m_cpu;
    };
}
