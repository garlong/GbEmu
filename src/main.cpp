#include <print>
#include <vector>
#include <exception>

#include "Console.hpp"

int main()
{
	Console console{};
	try
	{
		console.loadRom("./res/03-op sp,hl.gb");
		console.run();
	}
	catch (std::exception& e)
	{
		std::print("{}\n", e.what());
	}
}