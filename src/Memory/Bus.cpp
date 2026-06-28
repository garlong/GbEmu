#include "Bus.hpp"

std::uint8_t Bus::read(std::uint16_t addr)
{
	// for now just read it from the ram
	return mMmu.mMemory.at(addr);
}