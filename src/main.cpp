#include <print>
#include <vector>
#include "Console.hpp"

int main()
{
	Console console{};
	console.loadRom("./res/06-ld r,r.gb");
	console.run();
}