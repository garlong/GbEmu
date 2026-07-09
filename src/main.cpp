#include <print>
#include <vector>
#include "Console.hpp"

int main()
{
	Console console{};
	console.loadRom("./res/09-op r,r.gb");
	console.run();
}