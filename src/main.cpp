#include <print>
#include <vector>
#include <exception>

#include "Console.hpp"

int main()
{
	Console console{};
	try
	{
		console.loadRom("./res/02-interrupts.gb");
		console.run();
	}
	catch (std::exception& e)
	{
		std::print("{}\n", e.what());
	}
}