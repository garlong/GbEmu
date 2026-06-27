#pragma once
#include <cstdint>
#include "Common.hpp"

class Cpu
{
public:
	void read(Register reg);
	void write(Register reg);
	Instruction decode(const uint8_t byte);
private:
	uint16_t AF{};
	uint16_t BC{};
	uint16_t DE{};
	uint16_t HL{};
	uint16_t SP{};
	uint16_t PC{};
};