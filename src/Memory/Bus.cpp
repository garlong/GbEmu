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

}