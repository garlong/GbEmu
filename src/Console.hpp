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

	void loadRom(const std::string dir);
	void run();
private:
	Mmu mmu{};
	Bus bus{ mmu };
	Cpu cpu{ bus };
};

