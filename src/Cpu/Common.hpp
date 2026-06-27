#pragma once

enum class Register
{
	None,
	A, B, C, D, E, F, H, L,
	AF, BC, DE, HL, SP, PC
};

enum class InstructionType
{
	None,
	LD, LDH,
	ADC, ADD, CP, DEC, INC, SBC, SUB,
	AND, CPL, OR, XOR,
	BIT, RES, SET,
	RL, RRA, RLA, RLC, RLCA, RR, RA, RRC, RRCA, SLA, SRA, SRL, SWAP,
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
	Imm8, Imm16,
	B3, TGT3,
	NZ, Z, NC, C,
	HLPlus, HLMinus,
};

Operand byteToR8(const uint8_t byte)
{
	switch (byte)
	{
	case 0: return Operand::B;
	case 1: return Operand::C;
	case 2: return Operand::D;
	case 3: return Operand::E;
	case 4: return Operand::H;
	case 5: return Operand::L;
	case 6: return Operand::HL;
	case 7: return Operand::A;
	default: return Operand::None;
	}
}

Operand byteToR16(const uint8_t byte)
{
	switch (byte)
	{
	case 0: return Operand::BC;
	case 1: return Operand::DE;
	case 2: return Operand::HL;
	case 3: return Operand::SP;
	default: return Operand::None;
	}
}

Operand byteToR16Stk(const uint8_t byte)
{
	switch (byte)
	{
	case 0: return Operand::BC;
	case 1: return Operand::DE;
	case 2: return Operand::HL;
	case 3: return Operand::AF;
	default: return Operand::None;
	}
}

Operand byteToR16Mem(const uint8_t byte)
{
	switch (byte)
	{
	case 0: return Operand::BC;
	case 1: return Operand::DE;
	case 2: return Operand::HLPlus;
	case 3: return Operand::HLMinus;
	default: return Operand::None;
	}
}

Operand byteToCond(const uint8_t byte)
{
	switch (byte)
	{
	case 0: return Operand::NZ;
	case 1: return Operand::Z;
	case 2: return Operand::NC;
	case 3: return Operand::C;
	default: return Operand::None;
	}
}

struct Instruction
{
	InstructionType type{};
	// src and dst can have different meanings depending on instruction type
	Operand src{};
	Operand dst{};
	size_t cycles{};
	size_t bytes{};
};