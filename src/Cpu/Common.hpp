#pragma once
#include <cstdint>
#include <format>

enum class FlagCond
{
    Z, N, H, C,
};

enum class BigRegister
{
    AF, BC, DE, HL, SP, PC,
};

enum class SmallRegister
{
    A, B, C, D, E, H, L, FLAG,
};

enum class InstructionType
{
	None,
	LD, LDH,
	ADC, ADD, CP, DEC, INC, SBC, SUB,
	AND, CPL, OR, XOR,
	BIT, RES, SET,
	RL, RRA, RLA, RLC, RLCA, RR, RRC, RRCA, SLA, SRA, SRL, SWAP,
	CALL, JP, JR, RET, RETI, RST,
	CCF, SCF,
	POP, PUSH,
	DI, EI, HALT, DAA, NOP, STOP
};

enum class Operand
{
	None,
	A, B, C, D, E, F, H, L,
	AF, BC, DE, HL, SP, PC,
	Imm8, Imm16, Imm16Mem,
	B3, TGT3,
	NZ, Z, NC,
    BCStk, DEStk, HLStk, AFStk,
	BCMem, DEMem, HLPlus, HLMinus, HLMem,
    Idx0, Idx1, Idx2, Idx3, Idx4, Idx5, Idx6, Idx7
};

bool operandIsR8(const Operand& op);
bool operandIsR16(const Operand& op);
bool operandIsR16Mem(const Operand& op);
bool operandIsR16Stk(const Operand& op);

Operand byteToR8(const uint8_t byte);

Operand byteToR16(const uint8_t byte);

Operand byteToR16Stk(const uint8_t byte);

Operand byteToR16Mem(const uint8_t byte);

Operand byteToCond(const uint8_t byte);

Operand byteToIdx3(const uint8_t byte);

uint8_t Idx3ToBit(const Operand Idx);

struct Instruction
{
	InstructionType type{};
	// src and dst can have different meanings depending on instruction type
	Operand src{};
	Operand dst{};
	size_t cycles{};
	size_t bytes{};
};

template <>
struct std::formatter<InstructionType> : std::formatter<std::string_view> {
    auto format(InstructionType t, std::format_context& ctx) const {
        std::string_view name;
        switch (t) {
        case InstructionType::None: name = "None"; break;
        case InstructionType::LD:   name = "LD"; break;
        case InstructionType::LDH:  name = "LDH"; break;
        case InstructionType::ADC:  name = "ADC"; break;
        case InstructionType::ADD:  name = "ADD"; break;
        case InstructionType::CP:   name = "CP"; break;
        case InstructionType::DEC:  name = "DEC"; break;
        case InstructionType::INC:  name = "INC"; break;
        case InstructionType::SBC:  name = "SBC"; break;
        case InstructionType::SUB:  name = "SUB"; break;
        case InstructionType::AND:  name = "AND"; break;
        case InstructionType::CPL:  name = "CPL"; break;
        case InstructionType::OR:   name = "OR"; break;
        case InstructionType::XOR:  name = "XOR"; break;
        case InstructionType::BIT:  name = "BIT"; break;
        case InstructionType::RES:  name = "RES"; break;
        case InstructionType::SET:  name = "SET"; break;
        case InstructionType::RL:   name = "RL"; break;
        case InstructionType::RRA:  name = "RRA"; break;
        case InstructionType::RLA:  name = "RLA"; break;
        case InstructionType::RLC:  name = "RLC"; break;
        case InstructionType::RLCA: name = "RLCA"; break;
        case InstructionType::RR:   name = "RR"; break;
        case InstructionType::RRC:  name = "RRC"; break;
        case InstructionType::RRCA: name = "RRCA"; break;
        case InstructionType::SLA:  name = "SLA"; break;
        case InstructionType::SRA:  name = "SRA"; break;
        case InstructionType::SRL:  name = "SRL"; break;
        case InstructionType::SWAP: name = "SWAP"; break;
        case InstructionType::CALL: name = "CALL"; break;
        case InstructionType::JP:   name = "JP"; break;
        case InstructionType::JR:   name = "JR"; break;
        case InstructionType::RET:  name = "RET"; break;
        case InstructionType::RETI: name = "RETI"; break;
        case InstructionType::RST:  name = "RST"; break;
        case InstructionType::CCF:  name = "CCF"; break;
        case InstructionType::SCF:  name = "SCF"; break;
        case InstructionType::POP:  name = "POP"; break;
        case InstructionType::PUSH: name = "PUSH"; break;
        case InstructionType::DI:   name = "DI"; break;
        case InstructionType::EI:   name = "EI"; break;
        case InstructionType::HALT: name = "HALT"; break;
        case InstructionType::DAA:  name = "DAA"; break;
        case InstructionType::NOP:  name = "NOP"; break;
        case InstructionType::STOP: name = "STOP"; break;
        default:                    name = "Unknown"; break;
        }
        return std::formatter<std::string_view>::format(name, ctx);
    }
};

template <>
struct std::formatter<Operand> : std::formatter<std::string_view> {
    auto format(Operand o, std::format_context& ctx) const {
        std::string_view name;
        switch (o) {
        case Operand::None:    name = "None"; break;
        case Operand::A:       name = "A"; break;
        case Operand::B:       name = "B"; break;
        case Operand::C:       name = "C"; break;
        case Operand::D:       name = "D"; break;
        case Operand::E:       name = "E"; break;
        case Operand::F:       name = "F"; break;
        case Operand::H:       name = "H"; break;
        case Operand::L:       name = "L"; break;
        case Operand::AF:      name = "AF"; break;
        case Operand::BC:      name = "BC"; break;
        case Operand::DE:      name = "DE"; break;
        case Operand::HL:      name = "HL"; break;
        case Operand::SP:      name = "SP"; break;
        case Operand::PC:      name = "PC"; break;
        case Operand::Imm8:    name = "Imm8"; break;
        case Operand::Imm16:   name = "Imm16"; break;
        case Operand::Imm16Mem:name = "Imm16Mem"; break;
        case Operand::B3:      name = "B3"; break;
        case Operand::TGT3:    name = "TGT3"; break;
        case Operand::NZ:      name = "NZ"; break;
        case Operand::Z:       name = "Z"; break;
        case Operand::NC:      name = "NC"; break;
        case Operand::BCStk:   name = "BCStk"; break;
        case Operand::DEStk:   name = "DEStk"; break;
        case Operand::HLStk:   name = "HLStk"; break;
        case Operand::AFStk:   name = "AFStk"; break;
        case Operand::BCMem:   name = "BCMem"; break;
        case Operand::DEMem:   name = "DEMem"; break;
        case Operand::HLPlus:  name = "HL+"; break;
        case Operand::HLMinus: name = "HL-"; break;
        case Operand::HLMem:   name = "HLMem"; break;
        case Operand::Idx0:    name = "Idx0"; break;
        case Operand::Idx1:    name = "Idx1"; break;
        case Operand::Idx2:    name = "Idx2"; break;
        case Operand::Idx3:    name = "Idx3"; break;
        case Operand::Idx4:    name = "Idx4"; break;
        case Operand::Idx5:    name = "Idx5"; break;
        case Operand::Idx6:    name = "Idx6"; break;
        case Operand::Idx7:    name = "Idx7"; break;
        default:               name = "Unknown"; break;
        }
        return std::formatter<std::string_view>::format(name, ctx);
    }
};

template <>
struct std::formatter<Instruction>
{
    constexpr auto parse(std::format_parse_context& ctx) {
        return ctx.begin();
    }

    auto format(const Instruction& Instr, std::format_context& ctx) const {
        return std::format_to(ctx.out(),
            "Instruction(Type: {}, Src: {}, Dst: {}, Cycles: {}, Bytes: {})",
            Instr.type, Instr.src, Instr.dst, Instr.cycles, Instr.bytes
        );
    }
};