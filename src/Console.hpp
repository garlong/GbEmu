#pragma once
#include "Cpu/Cpu.hpp"

class Console
{
public:
	Console() = default;
	Console(const Console&) = delete;
	Console& operator=(const Console&) = delete;

	void testBytes(const std::vector<uint8_t>& bytes)
	{
		for (const auto& byte : bytes)
		{
			std::print("{0}\n", cpu.decode(byte));
		}
	}
private:
	Cpu cpu{};
};