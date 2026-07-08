#include <print>
#include <vector>
#include "Console.hpp"

int main()
{
	Console console{};
	console.loadRom("./res/cpu_instrs.gb");
	console.run();
}