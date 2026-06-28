#pragma once
#include <cstdint>
#include "Common.hpp"
#include "../Memory/Bus.hpp"

class Cpu
{
public:
	Cpu(Bus& bus) : mBus{bus} {}
	void read(Register reg);
	void write(Register reg);
	Instruction decode(const uint8_t byte);
private:
	Bus& mBus;

	uint16_t AF{};
	uint16_t BC{};
	uint16_t DE{};
	uint16_t HL{};
	uint16_t SP{};
	uint16_t PC{};

	uint8_t getNextInstruction();

	Instruction decodeBlock0_000(const uint8_t byte);
	Instruction decodeBlock0_001(const uint8_t byte);
	Instruction decodeBlock0_010(const uint8_t byte);
	Instruction decodeBlock0_011(const uint8_t byte);
	Instruction decodeBlock0_100(const uint8_t byte);
	Instruction decodeBlock0_101(const uint8_t byte);
	Instruction decodeBlock0_110(const uint8_t byte);
	Instruction decodeBlock0_111(const uint8_t byte);
	Instruction decodeBlock0(const uint8_t byte);

	Instruction decodeBlock1(const uint8_t byte);

	Instruction decodeBlock2(const uint8_t byte);

	Instruction decodeBlock3_000(const uint8_t byte);
	Instruction decodeBlock3_001(const uint8_t byte);
	Instruction decodeBlock3_010(const uint8_t byte);
	Instruction decodeBlock3_011(const uint8_t byte);
	Instruction decodeBlock3_100(const uint8_t byte);
	Instruction decodeBlock3_101(const uint8_t byte);
	Instruction decodeBlock3_110(const uint8_t byte);
	Instruction decodeBlock3_111(const uint8_t byte);
	Instruction decodeBlock3(const uint8_t byte);

	Instruction decodeBlockPrefix(const uint8_t byte);
};