#include "Bus.hpp"
#include <print>

std::uint8_t Bus::read(std::uint16_t addr)
{
	// for now just read it from the ram
	return mMmu.mMemory.at(addr);
}

void Bus::write(std::uint16_t addr, std::uint8_t byte)
{
	mMmu.mMemory.at(addr) = byte;

    // Blaarg tests will output test result to serial port
    if (addr == 0xFF02 && byte == 0x81) {
        std::fflush(stdout);
        char c = static_cast<char>(mMmu.mMemory.at(0xFF01));
        std::print("{}", c);
        std::fflush(stdout);
    }
}