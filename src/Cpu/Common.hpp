#pragma once

enum class Register
{
	None,
	A, B, C, D, E, F, H, L,
	AF, BC, DE, HL, SP, PC
};

enum class Type
{
	None,
	LD, LDH,
	ADC, ADD, CP, DEC, INC, SBC, SUB,
	AND, CPL, OR, XOR,
	BIT, RES, SET,
	RL, RLA, RLC, RLCA, RR, RA, RRC, RRCA, SLA, SRA, SRL, SWAP,
	CALL, JP, JR, RET, RETI, RST,
	CCF, SCF,
	POP, PUSH,
	DI, EI, HALT, DAA, NOP, STOP
};

struct Instruction
{
	Type type{};
	Register source{};
	Register dest{};
	size_t length{};
	size_t cycles{};
};