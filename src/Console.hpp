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
			Instruction instr = cpu.decode(byte);

			std::println("0x{:02X} -> {}", byte, instr);
		}
	}
private:
	Cpu cpu{};
};

