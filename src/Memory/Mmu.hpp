#pragma once
#include <array>

class Mmu
{
private:
	std::array<uint8_t, 0xFFF> mMemory{};
};