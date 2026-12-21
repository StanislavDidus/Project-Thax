#include "ControlUnit.hpp"

#include "DMG/Utils/Logger.hpp"
#include "CPU.hpp"

namespace dmg
{
    ControlUnit::ControlUnit(CPU& cpu)
        : m_cpu(cpu)
    {
    }

    void ControlUnit::ExecuteOpcode(const uint32_t opcode)
    {
        switch (opcode)
        {
            // ---- Column 0x0 ----------------------------------------
        case 0x00: NOP();                                      break;  // NOP
        case 0x10: STOP();                                     break;  // STOP
        case 0x20: JR_NZ();                                    break;  // JR NZ, s8
        case 0x30: JR_NC();                                    break;  // JR NC, s8
        case 0x40: LD(m_cpu.B, m_cpu.B);                       break;  // LD B, B
        case 0x50: LD(m_cpu.D, m_cpu.B);                       break;  // LD D, B
        case 0x60: LD(m_cpu.H, m_cpu.B);                       break;  // LD H, B
        case 0x70: LD(Address(m_cpu.HL.ReadWord()), m_cpu.B);  break;  // LD (HL), B
        case 0x80: ADD(m_cpu.A, m_cpu.B);                      break;  // ADD A, B
        case 0x90: SUB(m_cpu.B);                               break;  // SUB B
        case 0xA0: AND(m_cpu.B);                               break;  // AND B
        case 0xB0: OR(m_cpu.B);                                break;  // OR B
        case 0xC0: RET_NZ();                                   break;  // RET NZ
        case 0xD0: RET_NC();                                   break;  // RET NC
        case 0xE0: LD_internal_a8();                           break;  // LDH (a8), A
        case 0xF0: LD_internal_a8_();                          break;  // LDH A, (a8)

            // ---- Column 0x1 ----------------------------------------
        case 0x01: LD(m_cpu.BC);                               break;  // LD BC, d16
        case 0x11: LD(m_cpu.DE);                               break;  // LD DE, d16
        case 0x21: LD(m_cpu.HL);                               break;  // LD HL, d16
        case 0x31: LD(m_cpu.SP);                               break;  // LD SP, d16
        case 0x41: LD(m_cpu.B, m_cpu.C);                       break;  // LD B, C
        case 0x51: LD(m_cpu.D, m_cpu.C);                       break;  // LD D, C
        case 0x61: LD(m_cpu.H, m_cpu.C);                       break;  // LD H, C
        case 0x71: LD(Address(m_cpu.HL), m_cpu.C);             break;  // LD (HL), C
        case 0x81: ADD(m_cpu.A, m_cpu.C);                      break;  // ADD A, C
        case 0x91: SUB(m_cpu.C);                               break;  // SUB C
        case 0xA1: AND(m_cpu.C);                               break;  // AND C
        case 0xB1: OR(m_cpu.C);                                break;  // OR C
        case 0xC1: POP(m_cpu.BC);                              break;  // POP BC
        case 0xD1: POP(m_cpu.DE);                              break;  // POP DE
        case 0xE1: POP(m_cpu.HL);                              break;  // POP HL
        case 0xF1: POP(m_cpu.AF);                              break;  // POP AF

            // ---- Column 0x2 ----------------------------------------
        case 0x02: LD(Address(m_cpu.BC), m_cpu.A);             break;  // LD (BC), A
        case 0x12: LD(Address(m_cpu.DE), m_cpu.A);             break;  // LD (DE), A
        case 0x22: LD(Address(m_cpu.HL++), m_cpu.A);           break;  // LD (HL+), A
        case 0x32: LD(Address(m_cpu.HL--), m_cpu.A);           break;  // LD (HL-), A
        case 0x42: LD(m_cpu.B, m_cpu.D);                       break;  // LD B, D
        case 0x52: LD(m_cpu.D, m_cpu.D);                       break;  // LD D, D
        case 0x62: LD(m_cpu.H, m_cpu.D);                       break;  // LD H, D
        case 0x72: LD(Address(m_cpu.HL), m_cpu.D);             break;  // LD (HL), D
        case 0x82: ADD(m_cpu.A, m_cpu.D);                      break;  // ADD A, D
        case 0x92: SUB(m_cpu.D);                               break;  // SUB D
        case 0xA2: AND(m_cpu.D);                               break;  // AND D
        case 0xB2: OR(m_cpu.D);                                break;  // OR D
        case 0xC2: JP_NZ();                                    break;  // JP NZ, a16
        case 0xD2: JP_NC();                                    break;  // JP NC, a16
        case 0xE2: LD_internal_c();                            break;  // LD (C), A
        case 0xF2: LD_internal_c_();                           break;  // LD A, (C)

            // ---- Column 0x3 ----------------------------------------
        case 0x03: INC(m_cpu.BC);                              break;  // INC BC
        case 0x13: INC(m_cpu.DE);                              break;  // INC DE
        case 0x23: INC(m_cpu.HL);                              break;  // INC HL
        case 0x33: INC(m_cpu.SP);                              break;  // INC SP
        case 0x43: LD(m_cpu.B, m_cpu.E);                       break;  // LD B, E
        case 0x53: LD(m_cpu.D, m_cpu.E);                       break;  // LD D, E
        case 0x63: LD(m_cpu.H, m_cpu.E);                       break;  // LD H, E
        case 0x73: LD(Address(m_cpu.HL), m_cpu.E);             break;  // LD (HL), E
        case 0x83: ADD(m_cpu.A, m_cpu.E);                      break;  // ADD A, E
        case 0x93: SUB(m_cpu.E);                               break;  // SUB E
        case 0xA3: AND(m_cpu.E);                               break;  // AND E
        case 0xB3: OR(m_cpu.E);                                break;  // OR E
        case 0xC3: JP();                                       break;  // JP a16
        case 0xF3: DI();                                       break;  // DI

            // ---- Column 0x4 ----------------------------------------
        case 0x04: INC(m_cpu.B);                               break;  // INC B
        case 0x14: INC(m_cpu.D);                               break;  // INC D
        case 0x24: INC(m_cpu.H);                               break;  // INC H
        case 0x34: INC(Address(m_cpu.HL));                     break;  // INC (HL)
        case 0x44: LD(m_cpu.B, m_cpu.H);                       break;  // LD B, H
        case 0x54: LD(m_cpu.D, m_cpu.H);                       break;  // LD D, H
        case 0x64: LD(m_cpu.H, m_cpu.H);                       break;  // LD H, H
        case 0x74: LD(Address(m_cpu.HL), m_cpu.H);             break;  // LD (HL), H
        case 0x84: ADD(m_cpu.A, m_cpu.H);                      break;  // ADD A, H
        case 0x94: SUB(m_cpu.H);                               break;  // SUB H
        case 0xA4: AND(m_cpu.H);                               break;  // AND H
        case 0xB4: OR(m_cpu.H);                                break;  // OR H
        case 0xC4: CALL_NZ();                                  break;  // CALL NZ, a16
        case 0xD4: CALL_NC();                                  break;  // CALL NC, a16

            // ---- Column 0x5 ----------------------------------------
        case 0x05: DEC(m_cpu.B);                               break;  // DEC B
        case 0x15: DEC(m_cpu.D);                               break;  // DEC D
        case 0x25: DEC(m_cpu.H);                               break;  // DEC H
        case 0x35: DEC(Address(m_cpu.HL));                     break;  // DEC (HL)
        case 0x45: LD(m_cpu.B, m_cpu.L);                       break;  // LD B, L
        case 0x55: LD(m_cpu.D, m_cpu.L);                       break;  // LD D, L
        case 0x65: LD(m_cpu.H, m_cpu.L);                       break;  // LD H, L
        case 0x75: LD(Address(m_cpu.HL), m_cpu.L);             break;  // LD (HL), L
        case 0x85: ADD(m_cpu.A, m_cpu.L);                      break;  // ADD A, L
        case 0x95: SUB(m_cpu.L);                               break;  // SUB L
        case 0xA5: AND(m_cpu.L);                               break;  // AND L
        case 0xB5: OR(m_cpu.L);                                break;  // OR L
        case 0xC5: PUSH(m_cpu.BC);                             break;  // PUSH BC
        case 0xD5: PUSH(m_cpu.DE);                             break;  // PUSH DE
        case 0xE5: PUSH(m_cpu.HL);                             break;  // PUSH HL
        case 0xF5: PUSH(m_cpu.AF);                             break;  // PUSH AF

            // ---- Column 0x6 ----------------------------------------
        case 0x06: LD(m_cpu.B, ReadD8());                      break;  // LD B, d8
        case 0x16: LD(m_cpu.D, ReadD8());                      break;  // LD D, d8
        case 0x26: LD(m_cpu.H, ReadD8());                      break;  // LD H, d8
        case 0x36: LD(Address(m_cpu.HL), ReadD8());            break;  // LD (HL), d8
        case 0x46: LD(m_cpu.B, Address(m_cpu.HL));             break;  // LD B, (HL)
        case 0x56: LD(m_cpu.D, Address(m_cpu.HL));             break;  // LD D, (HL)
        case 0x66: LD(m_cpu.H, Address(m_cpu.HL));             break;  // LD H, (HL)
        case 0x76: HALT();                                     break;  // HALT
        case 0x86: ADD(m_cpu.A, Address(m_cpu.HL));            break;  // ADD A, (HL)
        case 0x96: SUB(Address(m_cpu.HL));                     break;  // SUB (HL)
        case 0xA6: AND(Address(m_cpu.HL));                     break;  // AND (HL)
        case 0xB6: OR(Address(m_cpu.HL));                      break;  // OR (HL)
        case 0xC6: ADD(m_cpu.A, ReadD8());                     break;  // ADD A, d8
        case 0xD6: SUB(ReadD8());                              break;  // SUB d8
        case 0xE6: AND(ReadD8());                              break;  // AND d8
        case 0xF6: OR(ReadD8());                               break;  // OR d8

            // ---- Column 0x7 ----------------------------------------
        case 0x07: RLCA();                                     break;  // RLCA
        case 0x17: RLA();                                      break;  // RLA
        case 0x27: DAA();                                      break;  // DAA
        case 0x37: SCF();                                      break;  // SCF
        case 0x47: LD(m_cpu.B, m_cpu.A);                       break;  // LD B, A
        case 0x57: LD(m_cpu.D, m_cpu.A);                       break;  // LD D, A
        case 0x67: LD(m_cpu.H, m_cpu.A);                       break;  // LD H, A
        case 0x77: LD(Address(m_cpu.HL), m_cpu.A);             break;  // LD (HL), A
        case 0x87: ADD(m_cpu.A, m_cpu.A);                      break;  // ADD A, A
        case 0x97: SUB(m_cpu.A);                               break;  // SUB A
        case 0xA7: AND(m_cpu.A);                               break;  // AND A
        case 0xB7: OR(m_cpu.A);                                break;  // OR A
        case 0xC7: RST(0x00);                                  break;  // RST 00h
        case 0xD7: RST(0x10);                                  break;  // RST 10h
        case 0xE7: RST(0x20);                                  break;  // RST 20h
        case 0xF7: RST(0x30);                                  break;  // RST 30h

            // ---- Column 0x8 ----------------------------------------
        case 0x08: LD_SP();                                    break;  // LD (a16), SP
        case 0x18: JR();                                       break;  // JR s8
        case 0x28: JR_Z(ReadS8());                             break;  // JR Z, s8
        case 0x38: JR_C(ReadS8());                             break;  // JR C, s8
        case 0x48: LD(m_cpu.C, m_cpu.B);                       break;  // LD C, B
        case 0x58: LD(m_cpu.E, m_cpu.B);                       break;  // LD E, B
        case 0x68: LD(m_cpu.L, m_cpu.B);                       break;  // LD L, B
        case 0x78: LD(m_cpu.A, m_cpu.B);                       break;  // LD A, B
        case 0x88: ADC(m_cpu.B);                               break;  // ADC A, B
        case 0x98: SBC(m_cpu.B);                               break;  // SBC A, B
        case 0xA8: XOR(m_cpu.B);                               break;  // XOR B
        case 0xB8: CP(m_cpu.B);                                break;  // CP B
        case 0xC8: RET_Z();                                    break;  // RET Z
        case 0xD8: RET_C();                                    break;  // RET C
        case 0xE8: ADD(m_cpu.SP, ReadS8());                    break;  // ADD SP, s8
        case 0xF8: LD_SP_S8(m_cpu.HL);                         break;  // LD HL, SP+s8

            // ---- Column 0x9 ----------------------------------------
        case 0x09: ADD(m_cpu.HL, m_cpu.BC);                    break;  // ADD HL, BC
        case 0x19: ADD(m_cpu.HL, m_cpu.DE);                    break;  // ADD HL, DE
        case 0x29: ADD(m_cpu.HL, m_cpu.HL);                    break;  // ADD HL, HL
        case 0x39: ADD(m_cpu.HL, m_cpu.SP);                    break;  // ADD HL, SP
        case 0x49: LD(m_cpu.C, m_cpu.C);                       break;  // LD C, C
        case 0x59: LD(m_cpu.E, m_cpu.C);                       break;  // LD E, C
        case 0x69: LD(m_cpu.L, m_cpu.C);                       break;  // LD L, C
        case 0x79: LD(m_cpu.A, m_cpu.C);                       break;  // LD A, C
        case 0x89: ADC(m_cpu.C);                               break;  // ADC A, C
        case 0x99: SBC(m_cpu.C);                               break;  // SBC A, C
        case 0xA9: XOR(m_cpu.C);                               break;  // XOR C
        case 0xB9: CP(m_cpu.C);                                break;  // CP C
        case 0xC9: RET();                                      break;  // RET
        case 0xD9: RETI();                                     break;  // RETI
        case 0xE9: JP(m_cpu.HL);                               break;  // JP HL
        case 0xF9: LD_SP(m_cpu.SP);                            break;  // LD SP, HL

            // ---- Column 0xA ----------------------------------------
        case 0x0A: LD(m_cpu.A, Address(m_cpu.BC));             break;  // LD A, (BC)
        case 0x1A: LD(m_cpu.A, Address(m_cpu.DE));             break;  // LD A, (DE)
        case 0x2A: LD(m_cpu.A, Address(m_cpu.HL++));           break;  // LD A, (HL+)
        case 0x3A: LD(m_cpu.A, Address(m_cpu.HL--));           break;  // LD A, (HL-)
        case 0x4A: LD(m_cpu.C, m_cpu.D);                       break;  // LD C, D
        case 0x5A: LD(m_cpu.E, m_cpu.D);                       break;  // LD E, D
        case 0x6A: LD(m_cpu.L, m_cpu.D);                       break;  // LD L, D
        case 0x7A: LD(m_cpu.A, m_cpu.D);                       break;  // LD A, D
        case 0x8A: ADC(m_cpu.D);                               break;  // ADC A, D
        case 0x9A: SBC(m_cpu.D);                               break;  // SBC A, D
        case 0xAA: XOR(m_cpu.D);                               break;  // XOR D
        case 0xBA: CP(m_cpu.D);                                break;  // CP D
        case 0xCA: JP_Z();                                     break;  // JP Z, a16
        case 0xDA: JP_C();                                     break;  // JP C, a16
        case 0xEA: LD_a16();                                   break;  // LD (a16), A
        case 0xFA: LD_a16_();                                  break;  // LD A, (a16)

            // ---- Column 0xB ----------------------------------------
        case 0x0B: DEC(m_cpu.BC);                              break;  // DEC BC
        case 0x1B: DEC(m_cpu.DE);                              break;  // DEC DE
        case 0x2B: DEC(m_cpu.HL);                              break;  // DEC HL
        case 0x3B: DEC(m_cpu.SP);                              break;  // DEC SP
        case 0x4B: LD(m_cpu.C, m_cpu.E);                       break;  // LD C, E
        case 0x5B: LD(m_cpu.E, m_cpu.E);                       break;  // LD E, E
        case 0x6B: LD(m_cpu.L, m_cpu.E);                       break;  // LD L, E
        case 0x7B: LD(m_cpu.A, m_cpu.E);                       break;  // LD A, E
        case 0x8B: ADC(m_cpu.E);                               break;  // ADC A, E
        case 0x9B: SBC(m_cpu.E);                               break;  // SBC A, E
        case 0xAB: XOR(m_cpu.E);                               break;  // XOR E
        case 0xBB: CP(m_cpu.E);                                break;  // CP E
        case 0xCB: CB_Table();                                 break;  // CB prefix
        case 0xFB: EI();                                       break;  // EI

            // ---- Column 0xC ----------------------------------------
        case 0x0C: INC(m_cpu.C);                               break;  // INC C
        case 0x1C: INC(m_cpu.E);                               break;  // INC E
        case 0x2C: INC(m_cpu.L);                               break;  // INC L
        case 0x3C: INC(m_cpu.A);                               break;  // INC A
        case 0x4C: LD(m_cpu.C, m_cpu.H);                       break;  // LD C, H
        case 0x5C: LD(m_cpu.E, m_cpu.H);                       break;  // LD E, H
        case 0x6C: LD(m_cpu.L, m_cpu.H);                       break;  // LD L, H
        case 0x7C: LD(m_cpu.A, m_cpu.H);                       break;  // LD A, H
        case 0x8C: ADC(m_cpu.H);                               break;  // ADC A, H
        case 0x9C: SBC(m_cpu.H);                               break;  // SBC A, H
        case 0xAC: XOR(m_cpu.H);                               break;  // XOR H
        case 0xBC: CP(m_cpu.H);                                break;  // CP H
        case 0xCC: CALL_Z();                                   break;  // CALL Z, a16
        case 0xDC: CALL_C();                                   break;  // CALL C, a16

            // ---- Column 0xD ----------------------------------------
        case 0x0D: DEC(m_cpu.C);                               break;  // DEC C
        case 0x1D: DEC(m_cpu.E);                               break;  // DEC E
        case 0x2D: DEC(m_cpu.L);                               break;  // DEC L
        case 0x3D: DEC(m_cpu.A);                               break;  // DEC A
        case 0x4D: LD(m_cpu.C, m_cpu.L);                       break;  // LD C, L
        case 0x5D: LD(m_cpu.E, m_cpu.L);                       break;  // LD E, L
        case 0x6D: LD(m_cpu.L, m_cpu.L);                       break;  // LD L, L
        case 0x7D: LD(m_cpu.A, m_cpu.L);                       break;  // LD A, L
        case 0x8D: ADC(m_cpu.L);                               break;  // ADC A, L
        case 0x9D: SBC(m_cpu.L);                               break;  // SBC A, L
        case 0xAD: XOR(m_cpu.L);                               break;  // XOR L
        case 0xBD: CP(m_cpu.L);                                break;  // CP L
        case 0xCD: CALL();                                     break;  // CALL a16

            // ---- Column 0xE ----------------------------------------
        case 0x0E: LD(m_cpu.C, ReadD8());                      break;  // LD C, d8
        case 0x1E: LD(m_cpu.E, ReadD8());                      break;  // LD E, d8
        case 0x2E: LD(m_cpu.L, ReadD8());                      break;  // LD L, d8
        case 0x3E: LD(m_cpu.A, ReadD8());                      break;  // LD A, d8
        case 0x4E: LD(m_cpu.C, Address(m_cpu.HL));             break;  // LD C, (HL)
        case 0x5E: LD(m_cpu.E, Address(m_cpu.HL));             break;  // LD E, (HL)
        case 0x6E: LD(m_cpu.L, Address(m_cpu.HL));             break;  // LD L, (HL)
        case 0x7E: LD(m_cpu.A, Address(m_cpu.HL));             break;  // LD A, (HL)
        case 0x8E: ADC(Address(m_cpu.HL));                     break;  // ADC A, (HL)
        case 0x9E: SBC(Address(m_cpu.HL));                     break;  // SBC A, (HL)
        case 0xAE: XOR(Address(m_cpu.HL));                     break;  // XOR (HL)
        case 0xBE: CP(Address(m_cpu.HL));                      break;  // CP (HL)
        case 0xCE: ADC(ReadD8());                              break;  // ADC A, d8
        case 0xDE: SBC(ReadD8());                              break;  // SBC A, d8
        case 0xEE: XOR(ReadD8());                              break;  // XOR d8
        case 0xFE: CP(ReadD8());                               break;  // CP d8

            // ---- Column 0xF ----------------------------------------
        case 0x0F: RRCA();                                     break;  // RRCA
        case 0x1F: RRA();                                      break;  // RRA
        case 0x2F: CPL();                                      break;  // CPL
        case 0x3F: CCF();                                      break;  // CCF
        case 0x4F: LD(m_cpu.C, m_cpu.A);                       break;  // LD C, A
        case 0x5F: LD(m_cpu.E, m_cpu.A);                       break;  // LD E, A
        case 0x6F: LD(m_cpu.L, m_cpu.A);                       break;  // LD L, A
        case 0x7F: LD(m_cpu.A, m_cpu.A);                       break;  // LD A, A
        case 0x8F: ADC(m_cpu.A);                               break;  // ADC A, A
        case 0x9F: SBC(m_cpu.A);                               break;  // SBC A, A
        case 0xAF: XOR(m_cpu.A);                               break;  // XOR A
        case 0xBF: CP(m_cpu.A);                                break;  // CP A
        case 0xCF: RST(0x08);                                  break;  // RST 08h
        case 0xDF: RST(0x18);                                  break;  // RST 18h
        case 0xEF: RST(0x28);                                  break;  // RST 28h
        case 0xFF: RST(0x38);                                  break;  // RST 38h

            // ---- Illegal opcodes ------------------------------------
        case 0xD3:
        case 0xDB:
        case 0xDD:
        case 0xE3:
        case 0xE4:
        case 0xEB:
        case 0xEC:
        case 0xED:
        case 0xF4:
        case 0xFC:
        case 0xFD:
            //m_cpu.DMG_WARN("Instruction 0x{:02X} is non-existent.", opcode);
            break;

        default:
            //m_cpu.DMG_WARN("There is no matching instruction for this opcode: {}", opcode);
            break;
        }
    }


    // ===== CB-prefixed opcode table =====
    void ControlUnit::CB_Table()
    {
        switch (const uint8_t opcode = m_cpu.Fetch())
        {
            // ---- Column 0x0 ----------------------------------------
            case 0x00: RLC(m_cpu.B);               break;  // RLC B
            case 0x10: RL(m_cpu.B);                break;  // RL B
            case 0x20: SLA(m_cpu.B);               break;  // SLA B
            case 0x30: SWAP(m_cpu.B);              break;  // SWAP B
            case 0x40: BIT(0, m_cpu.B);            break;  // BIT 0, B
            case 0x50: BIT(2, m_cpu.B);            break;  // BIT 2, B
            case 0x60: BIT(4, m_cpu.B);            break;  // BIT 4, B
            case 0x70: BIT(6, m_cpu.B);            break;  // BIT 6, B
            case 0x80: RES(0, m_cpu.B);            break;  // RES 0, B
            case 0x90: RES(2, m_cpu.B);            break;  // RES 2, B
            case 0xA0: RES(4, m_cpu.B);            break;  // RES 4, B
            case 0xB0: RES(6, m_cpu.B);            break;  // RES 6, B
            case 0xC0: SET(0, m_cpu.B);            break;  // SET 0, B
            case 0xD0: SET(2, m_cpu.B);            break;  // SET 2, B
            case 0xE0: SET(4, m_cpu.B);            break;  // SET 4, B
            case 0xF0: SET(6, m_cpu.B);            break;  // SET 6, B

            // ---- Column 0x1 ----------------------------------------
            case 0x01: RLC(m_cpu.C);               break;  // RLC C
            case 0x11: RL(m_cpu.C);                break;  // RL C
            case 0x21: SLA(m_cpu.C);               break;  // SLA C
            case 0x31: SWAP(m_cpu.C);              break;  // SWAP C
            case 0x41: BIT(0, m_cpu.C);            break;  // BIT 0, C
            case 0x51: BIT(2, m_cpu.C);            break;  // BIT 2, C
            case 0x61: BIT(4, m_cpu.C);            break;  // BIT 4, C
            case 0x71: BIT(6, m_cpu.C);            break;  // BIT 6, C
            case 0x81: RES(0, m_cpu.C);            break;  // RES 0, C
            case 0x91: RES(2, m_cpu.C);            break;  // RES 2, C
            case 0xA1: RES(4, m_cpu.C);            break;  // RES 4, C
            case 0xB1: RES(6, m_cpu.C);            break;  // RES 6, C
            case 0xC1: SET(0, m_cpu.C);            break;  // SET 0, C
            case 0xD1: SET(2, m_cpu.C);            break;  // SET 2, C
            case 0xE1: SET(4, m_cpu.C);            break;  // SET 4, C
            case 0xF1: SET(6, m_cpu.C);            break;  // SET 6, C

            // ---- Column 0x2 ----------------------------------------
            case 0x02: RLC(m_cpu.D);               break;  // RLC D
            case 0x12: RL(m_cpu.D);                break;  // RL D
            case 0x22: SLA(m_cpu.D);               break;  // SLA D
            case 0x32: SWAP(m_cpu.D);              break;  // SWAP D
            case 0x42: BIT(0, m_cpu.D);            break;  // BIT 0, D
            case 0x52: BIT(2, m_cpu.D);            break;  // BIT 2, D
            case 0x62: BIT(4, m_cpu.D);            break;  // BIT 4, D
            case 0x72: BIT(6, m_cpu.D);            break;  // BIT 6, D
            case 0x82: RES(0, m_cpu.D);            break;  // RES 0, D
            case 0x92: RES(2, m_cpu.D);            break;  // RES 2, D
            case 0xA2: RES(4, m_cpu.D);            break;  // RES 4, D
            case 0xB2: RES(6, m_cpu.D);            break;  // RES 6, D
            case 0xC2: SET(0, m_cpu.D);            break;  // SET 0, D
            case 0xD2: SET(2, m_cpu.D);            break;  // SET 2, D
            case 0xE2: SET(4, m_cpu.D);            break;  // SET 4, D
            case 0xF2: SET(6, m_cpu.D);            break;  // SET 6, D

            // ---- Column 0x3 ----------------------------------------
            case 0x03: RLC(m_cpu.E);               break;  // RLC E
            case 0x13: RL(m_cpu.E);                break;  // RL E
            case 0x23: SLA(m_cpu.E);               break;  // SLA E
            case 0x33: SWAP(m_cpu.E);              break;  // SWAP E
            case 0x43: BIT(0, m_cpu.E);            break;  // BIT 0, E
            case 0x53: BIT(2, m_cpu.E);            break;  // BIT 2, E
            case 0x63: BIT(4, m_cpu.E);            break;  // BIT 4, E
            case 0x73: BIT(6, m_cpu.E);            break;  // BIT 6, E
            case 0x83: RES(0, m_cpu.E);            break;  // RES 0, E
            case 0x93: RES(2, m_cpu.E);            break;  // RES 2, E
            case 0xA3: RES(4, m_cpu.E);            break;  // RES 4, E
            case 0xB3: RES(6, m_cpu.E);            break;  // RES 6, E
            case 0xC3: SET(0, m_cpu.E);            break;  // SET 0, E
            case 0xD3: SET(2, m_cpu.E);            break;  // SET 2, E
            case 0xE3: SET(4, m_cpu.E);            break;  // SET 4, E
            case 0xF3: SET(6, m_cpu.E);            break;  // SET 6, E

            // ---- Column 0x4 ----------------------------------------
            case 0x04: RLC(m_cpu.H);               break;  // RLC H
            case 0x14: RL(m_cpu.H);                break;  // RL H
            case 0x24: SLA(m_cpu.H);               break;  // SLA H
            case 0x34: SWAP(m_cpu.H);              break;  // SWAP H
            case 0x44: BIT(0, m_cpu.H);            break;  // BIT 0, H
            case 0x54: BIT(2, m_cpu.H);            break;  // BIT 2, H
            case 0x64: BIT(4, m_cpu.H);            break;  // BIT 4, H
            case 0x74: BIT(6, m_cpu.H);            break;  // BIT 6, H
            case 0x84: RES(0, m_cpu.H);            break;  // RES 0, H
            case 0x94: RES(2, m_cpu.H);            break;  // RES 2, H
            case 0xA4: RES(4, m_cpu.H);            break;  // RES 4, H
            case 0xB4: RES(6, m_cpu.H);            break;  // RES 6, H
            case 0xC4: SET(0, m_cpu.H);            break;  // SET 0, H
            case 0xD4: SET(2, m_cpu.H);            break;  // SET 2, H
            case 0xE4: SET(4, m_cpu.H);            break;  // SET 4, H
            case 0xF4: SET(6, m_cpu.H);            break;  // SET 6, H

            // ---- Column 0x5 ----------------------------------------
            case 0x05: RLC(m_cpu.L);               break;  // RLC L
            case 0x15: RL(m_cpu.L);                break;  // RL L
            case 0x25: SLA(m_cpu.L);               break;  // SLA L
            case 0x35: SWAP(m_cpu.L);              break;  // SWAP L
            case 0x45: BIT(0, m_cpu.L);            break;  // BIT 0, L
            case 0x55: BIT(2, m_cpu.L);            break;  // BIT 2, L
            case 0x65: BIT(4, m_cpu.L);            break;  // BIT 4, L
            case 0x75: BIT(6, m_cpu.L);            break;  // BIT 6, L
            case 0x85: RES(0, m_cpu.L);            break;  // RES 0, L
            case 0x95: RES(2, m_cpu.L);            break;  // RES 2, L
            case 0xA5: RES(4, m_cpu.L);            break;  // RES 4, L
            case 0xB5: RES(6, m_cpu.L);            break;  // RES 6, L
            case 0xC5: SET(0, m_cpu.L);            break;  // SET 0, L
            case 0xD5: SET(2, m_cpu.L);            break;  // SET 2, L
            case 0xE5: SET(4, m_cpu.L);            break;  // SET 4, L
            case 0xF5: SET(6, m_cpu.L);            break;  // SET 6, L

            // ---- Column 0x6 ----------------------------------------
            case 0x06: RLC(Address(m_cpu.HL));     break;  // RLC (HL)
            case 0x16: RL(Address(m_cpu.HL));      break;  // RL (HL)
            case 0x26: SLA(Address(m_cpu.HL));     break;  // SLA (HL)
            case 0x36: SWAP(Address(m_cpu.HL));    break;  // SWAP (HL)
            case 0x46: BIT(0, Address(m_cpu.HL));  break;  // BIT 0, (HL)
            case 0x56: BIT(2, Address(m_cpu.HL));  break;  // BIT 2, (HL)
            case 0x66: BIT(4, Address(m_cpu.HL));  break;  // BIT 4, (HL)
            case 0x76: BIT(6, Address(m_cpu.HL));  break;  // BIT 6, (HL)
            case 0x86: RES(0, Address(m_cpu.HL));  break;  // RES 0, (HL)
            case 0x96: RES(2, Address(m_cpu.HL));  break;  // RES 2, (HL)
            case 0xA6: RES(4, Address(m_cpu.HL));  break;  // RES 4, (HL)
            case 0xB6: RES(6, Address(m_cpu.HL));  break;  // RES 6, (HL)
            case 0xC6: SET(0, Address(m_cpu.HL));  break;  // SET 0, (HL)
            case 0xD6: SET(2, Address(m_cpu.HL));  break;  // SET 2, (HL)
            case 0xE6: SET(4, Address(m_cpu.HL));  break;  // SET 4, (HL)
            case 0xF6: SET(6, Address(m_cpu.HL));  break;  // SET 6, (HL)

            // ---- Column 0x7 ----------------------------------------
            case 0x07: RLC(m_cpu.A);               break;  // RLC A
            case 0x17: RL(m_cpu.A);                break;  // RL A
            case 0x27: SLA(m_cpu.A);               break;  // SLA A
            case 0x37: SWAP(m_cpu.A);              break;  // SWAP A
            case 0x47: BIT(0, m_cpu.A);            break;  // BIT 0, A
            case 0x57: BIT(2, m_cpu.A);            break;  // BIT 2, A
            case 0x67: BIT(4, m_cpu.A);            break;  // BIT 4, A
            case 0x77: BIT(6, m_cpu.A);            break;  // BIT 6, A
            case 0x87: RES(0, m_cpu.A);            break;  // RES 0, A
            case 0x97: RES(2, m_cpu.A);            break;  // RES 2, A
            case 0xA7: RES(4, m_cpu.A);            break;  // RES 4, A
            case 0xB7: RES(6, m_cpu.A);            break;  // RES 6, A
            case 0xC7: SET(0, m_cpu.A);            break;  // SET 0, A
            case 0xD7: SET(2, m_cpu.A);            break;  // SET 2, A
            case 0xE7: SET(4, m_cpu.A);            break;  // SET 4, A
            case 0xF7: SET(6, m_cpu.A);            break;  // SET 6, A

            // ---- Column 0x8 ----------------------------------------
            case 0x08: RRC(m_cpu.B);               break;  // RRC B
            case 0x18: RR(m_cpu.B);                break;  // RR B
            case 0x28: SRA(m_cpu.B);               break;  // SRA B
            case 0x38: SRL(m_cpu.B);               break;  // SRL B
            case 0x48: BIT(1, m_cpu.B);            break;  // BIT 1, B
            case 0x58: BIT(3, m_cpu.B);            break;  // BIT 3, B
            case 0x68: BIT(5, m_cpu.B);            break;  // BIT 5, B
            case 0x78: BIT(7, m_cpu.B);            break;  // BIT 7, B
            case 0x88: RES(1, m_cpu.B);            break;  // RES 1, B
            case 0x98: RES(3, m_cpu.B);            break;  // RES 3, B
            case 0xA8: RES(5, m_cpu.B);            break;  // RES 5, B
            case 0xB8: RES(7, m_cpu.B);            break;  // RES 7, B
            case 0xC8: SET(1, m_cpu.B);            break;  // SET 1, B
            case 0xD8: SET(3, m_cpu.B);            break;  // SET 3, B
            case 0xE8: SET(5, m_cpu.B);            break;  // SET 5, B
            case 0xF8: SET(7, m_cpu.B);            break;  // SET 7, B

            // ---- Column 0x9 ----------------------------------------
            case 0x09: RRC(m_cpu.C);               break;  // RRC C
            case 0x19: RR(m_cpu.C);                break;  // RR C
            case 0x29: SRA(m_cpu.C);               break;  // SRA C
            case 0x39: SRL(m_cpu.C);               break;  // SRL C
            case 0x49: BIT(1, m_cpu.C);            break;  // BIT 1, C
            case 0x59: BIT(3, m_cpu.C);            break;  // BIT 3, C
            case 0x69: BIT(5, m_cpu.C);            break;  // BIT 5, C
            case 0x79: BIT(7, m_cpu.C);            break;  // BIT 7, C
            case 0x89: RES(1, m_cpu.C);            break;  // RES 1, C
            case 0x99: RES(3, m_cpu.C);            break;  // RES 3, C
            case 0xA9: RES(5, m_cpu.C);            break;  // RES 5, C
            case 0xB9: RES(7, m_cpu.C);            break;  // RES 7, C
            case 0xC9: SET(1, m_cpu.C);            break;  // SET 1, C
            case 0xD9: SET(3, m_cpu.C);            break;  // SET 3, C
            case 0xE9: SET(5, m_cpu.C);            break;  // SET 5, C
            case 0xF9: SET(7, m_cpu.C);            break;  // SET 7, C

            // ---- Column 0xA ----------------------------------------
            case 0x0A: RRC(m_cpu.D);               break;  // RRC D
            case 0x1A: RR(m_cpu.D);                break;  // RR D
            case 0x2A: SRA(m_cpu.D);               break;  // SRA D
            case 0x3A: SRL(m_cpu.D);               break;  // SRL D
            case 0x4A: BIT(1, m_cpu.D);            break;  // BIT 1, D
            case 0x5A: BIT(3, m_cpu.D);            break;  // BIT 3, D
            case 0x6A: BIT(5, m_cpu.D);            break;  // BIT 5, D
            case 0x7A: BIT(7, m_cpu.D);            break;  // BIT 7, D
            case 0x8A: RES(1, m_cpu.D);            break;  // RES 1, D
            case 0x9A: RES(3, m_cpu.D);            break;  // RES 3, D
            case 0xAA: RES(5, m_cpu.D);            break;  // RES 5, D
            case 0xBA: RES(7, m_cpu.D);            break;  // RES 7, D
            case 0xCA: SET(1, m_cpu.D);            break;  // SET 1, D
            case 0xDA: SET(3, m_cpu.D);            break;  // SET 3, D
            case 0xEA: SET(5, m_cpu.D);            break;  // SET 5, D
            case 0xFA: SET(7, m_cpu.D);            break;  // SET 7, D

            // ---- Column 0xB ----------------------------------------
            case 0x0B: RRC(m_cpu.E);               break;  // RRC E
            case 0x1B: RR(m_cpu.E);                break;  // RR E
            case 0x2B: SRA(m_cpu.E);               break;  // SRA E
            case 0x3B: SRL(m_cpu.E);               break;  // SRL E
            case 0x4B: BIT(1, m_cpu.E);            break;  // BIT 1, E
            case 0x5B: BIT(3, m_cpu.E);            break;  // BIT 3, E
            case 0x6B: BIT(5, m_cpu.E);            break;  // BIT 5, E
            case 0x7B: BIT(7, m_cpu.E);            break;  // BIT 7, E
            case 0x8B: RES(1, m_cpu.E);            break;  // RES 1, E
            case 0x9B: RES(3, m_cpu.E);            break;  // RES 3, E
            case 0xAB: RES(5, m_cpu.E);            break;  // RES 5, E
            case 0xBB: RES(7, m_cpu.E);            break;  // RES 7, E
            case 0xCB: SET(1, m_cpu.E);            break;  // SET 1, E
            case 0xDB: SET(3, m_cpu.E);            break;  // SET 3, E
            case 0xEB: SET(5, m_cpu.E);            break;  // SET 5, E
            case 0xFB: SET(7, m_cpu.E);            break;  // SET 7, E

            // ---- Column 0xC ----------------------------------------
            case 0x0C: RRC(m_cpu.H);               break;  // RRC H
            case 0x1C: RR(m_cpu.H);                break;  // RR H
            case 0x2C: SRA(m_cpu.H);               break;  // SRA H
            case 0x3C: SRL(m_cpu.H);               break;  // SRL H
            case 0x4C: BIT(1, m_cpu.H);            break;  // BIT 1, H
            case 0x5C: BIT(3, m_cpu.H);            break;  // BIT 3, H
            case 0x6C: BIT(5, m_cpu.H);            break;  // BIT 5, H
            case 0x7C: BIT(7, m_cpu.H);            break;  // BIT 7, H
            case 0x8C: RES(1, m_cpu.H);            break;  // RES 1, H
            case 0x9C: RES(3, m_cpu.H);            break;  // RES 3, H
            case 0xAC: RES(5, m_cpu.H);            break;  // RES 5, H
            case 0xBC: RES(7, m_cpu.H);            break;  // RES 7, H
            case 0xCC: SET(1, m_cpu.H);            break;  // SET 1, H
            case 0xDC: SET(3, m_cpu.H);            break;  // SET 3, H
            case 0xEC: SET(5, m_cpu.H);            break;  // SET 5, H
            case 0xFC: SET(7, m_cpu.H);            break;  // SET 7, H

            // ---- Column 0xD ----------------------------------------
            case 0x0D: RRC(m_cpu.L);               break;  // RRC L
            case 0x1D: RR(m_cpu.L);                break;  // RR L
            case 0x2D: SRA(m_cpu.L);               break;  // SRA L
            case 0x3D: SRL(m_cpu.L);               break;  // SRL L
            case 0x4D: BIT(1, m_cpu.L);            break;  // BIT 1, L
            case 0x5D: BIT(3, m_cpu.L);            break;  // BIT 3, L
            case 0x6D: BIT(5, m_cpu.L);            break;  // BIT 5, L
            case 0x7D: BIT(7, m_cpu.L);            break;  // BIT 7, L
            case 0x8D: RES(1, m_cpu.L);            break;  // RES 1, L
            case 0x9D: RES(3, m_cpu.L);            break;  // RES 3, L
            case 0xAD: RES(5, m_cpu.L);            break;  // RES 5, L
            case 0xBD: RES(7, m_cpu.L);            break;  // RES 7, L
            case 0xCD: SET(1, m_cpu.L);            break;  // SET 1, L
            case 0xDD: SET(3, m_cpu.L);            break;  // SET 3, L
            case 0xED: SET(5, m_cpu.L);            break;  // SET 5, L
            case 0xFD: SET(7, m_cpu.L);            break;  // SET 7, L

            // ---- Column 0xE ----------------------------------------
            case 0x0E: RRC(Address(m_cpu.HL));     break;  // RRC (HL)
            case 0x1E: RR(Address(m_cpu.HL));      break;  // RR (HL)
            case 0x2E: SRA(Address(m_cpu.HL));     break;  // SRA (HL)
            case 0x3E: SRL(Address(m_cpu.HL));     break;  // SRL (HL)
            case 0x4E: BIT(1, Address(m_cpu.HL));  break;  // BIT 1, (HL)
            case 0x5E: BIT(3, Address(m_cpu.HL));  break;  // BIT 3, (HL)
            case 0x6E: BIT(5, Address(m_cpu.HL));  break;  // BIT 5, (HL)
            case 0x7E: BIT(7, Address(m_cpu.HL));  break;  // BIT 7, (HL)
            case 0x8E: RES(1, Address(m_cpu.HL));  break;  // RES 1, (HL)
            case 0x9E: RES(3, Address(m_cpu.HL));  break;  // RES 3, (HL)
            case 0xAE: RES(5, Address(m_cpu.HL));  break;  // RES 5, (HL)
            case 0xBE: RES(7, Address(m_cpu.HL));  break;  // RES 7, (HL)
            case 0xCE: SET(1, Address(m_cpu.HL));  break;  // SET 1, (HL)
            case 0xDE: SET(3, Address(m_cpu.HL));  break;  // SET 3, (HL)
            case 0xEE: SET(5, Address(m_cpu.HL));  break;  // SET 5, (HL)
            case 0xFE: SET(7, Address(m_cpu.HL));  break;  // SET 7, (HL)

            // ---- Column 0xF ----------------------------------------
            case 0x0F: RRC(m_cpu.A);               break;  // RRC A
            case 0x1F: RR(m_cpu.A);                break;  // RR A
            case 0x2F: SRA(m_cpu.A);               break;  // SRA A
            case 0x3F: SRL(m_cpu.A);               break;  // SRL A
            case 0x4F: BIT(1, m_cpu.A);            break;  // BIT 1, A
            case 0x5F: BIT(3, m_cpu.A);            break;  // BIT 3, A
            case 0x6F: BIT(5, m_cpu.A);            break;  // BIT 5, A
            case 0x7F: BIT(7, m_cpu.A);            break;  // BIT 7, A
            case 0x8F: RES(1, m_cpu.A);            break;  // RES 1, A
            case 0x9F: RES(3, m_cpu.A);            break;  // RES 3, A
            case 0xAF: RES(5, m_cpu.A);            break;  // RES 5, A
            case 0xBF: RES(7, m_cpu.A);            break;  // RES 7, A
            case 0xCF: SET(1, m_cpu.A);            break;  // SET 1, A
            case 0xDF: SET(3, m_cpu.A);            break;  // SET 3, A
            case 0xEF: SET(5, m_cpu.A);            break;  // SET 5, A
            case 0xFF: SET(7, m_cpu.A);            break;  // SET 7, A

            default:
                //m_cpu.DMG_WARN("There is no matching instruction for this opcode: CB-{:02X}", opcode);
                break;
        }
    }
}