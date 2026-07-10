#include "Console.hpp"
#include <fstream>
#include <stdexcept>
#include <print>

void Console::loadRom(const std::string dir)
{
	try 
	{
		cartridge.loadRom(dir);
		cartridgeInserted = true;
	}
	catch (std::exception& e)
	{
		std::print("{}\n", e.what());
	}
}

void Console::run()
{
	if (cartridgeInserted == false)
	{
		throw std::runtime_error("No cartridge has been inserted");
	}

	while (true)
	{
		cpu.tick();
	}
}