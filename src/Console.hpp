#pragma once
#include "Cpu/Cpu.hpp"
#include "Memory/Mmu.hpp"
#include "Memory/Cartridge.hpp"
#include "Memory/Bus.hpp"

class Console
{
public:
	Console() = default;
	Console(const Console&) = delete;
	Console& operator=(const Console&) = delete;

	void loadRom(const std::string_view dir);
	void testBytes(const std::vector<uint8_t>& bytes)
	{
		for (const auto& byte : bytes)
		{
			Instruction instr = cpu.decode(byte);

			std::println("0x{:02X} -> {}", byte, instr);
		}
	}
private:
	Mmu mmu{};
	Bus bus{ mmu };
	Cpu cpu{ bus };
};

