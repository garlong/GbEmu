#include <print>
#include <vector>
#include "Console.hpp"

int main()
{
	Console console{};
	console.loadRom("./res/07-jr,jp,call,ret,rst.gb");
	console.run();
}