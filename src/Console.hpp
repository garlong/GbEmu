#pragma once
#include "Cpu/Cpu.hpp"
#include "Memory/Mmu.hpp"
#include "Memory/Cartridge.hpp"
#include "Memory/Bus.hpp"
#include "Timer.hpp"

class Console
{
public:
	Console() = default;
	Console(const Console&) = delete;
	Console& operator=(const Console&) = delete;

	void loadRom(const std::string dir);
	void run();
private:
	Timer timer{};
	Mmu mmu{};
	Cartridge cartridge{ mmu };
	Bus bus{ mmu, cartridge, timer };
	Cpu cpu{ bus };

	bool cartridgeInserted{ false };
};

