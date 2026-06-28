#pragma once
#include "Common.hpp"

class Cpu;

class Decoder
{
public:
	Decoder(Cpu& cpu) : mCpu{ cpu } {}
	Instruction decode(const uint8_t byte);
private:
	Cpu& mCpu;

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