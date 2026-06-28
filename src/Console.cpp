#include "Console.hpp"
#include <fstream>
#include <stdexcept>

void Console::loadRom(const std::string dir)
{
	std::ifstream file{dir, std::ios::binary | std::ios::ate};
	if (!file) { throw std::runtime_error("Failed to open file"); }
	auto size = file.tellg();
	file.seekg(0);

	file.read(reinterpret_cast<char*>(mmu.mMemory.data()), size);
}

void Console::run()
{
	while (true)
	{
		cpu.tick();
	}
}