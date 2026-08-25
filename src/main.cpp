#include <print>
#include <vector>
#include <exception>

#include "Console.hpp"

int main()
{
	Console console{};
	try
	{
		console.loadRom("../../res/cpu_instrs.gb");
		console.run();
	}
	catch (std::exception& e)
	{
		std::print("{}\n", e.what());
	}
}