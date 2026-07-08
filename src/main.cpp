#include <print>
#include <vector>
#include "Console.hpp"

int main()
{
	Console console{};
	console.loadRom("./res/04-op r,imm.gb");
	console.run();
}