#pragma once
#include <array>

class Mmu
{
public:
	std::array<std::uint8_t, 0x10000> mMemory{};
};