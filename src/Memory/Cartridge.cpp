#include "Cartridge.hpp"
#include <fstream>
#include <stdexcept>
#include <algorithm>
#include <print>

void Cartridge::loadRom(const std::string dir)
{
	std::ifstream file{ dir, std::ios::binary | std::ios::ate };
	if (!file) { throw std::runtime_error("Failed to open file"); }
	auto size = file.tellg();
	file.seekg(0);

	mData.resize(size);
	file.read(reinterpret_cast<char*>(mData.data()), size);

	// read header
	type = mData.at(0x147);
	this->size = 32 * (1 << mData.at(0x148));
	noBanks = this->size / 16;
	//std::print("Type: {}, Size: {}, Banks: {}\n", type, this->size, noBanks);

	// Load the Bank 0 & 1 into memory
	std::copy_n(mData.begin(), 0x7FFF, mMmu.mMemory.begin());
}

void Cartridge::setROMBank(uint8_t bankNo)
{
	bankNo &= 0b00011111;
	bank = bankNo == 0 ? 1 : bankNo;
	//std::print("Switched to Bank {}\n", bank);
	// todo: implement the second baking register at $4000-$5FFF
}

uint8_t Cartridge::read(const uint16_t addr)
{
	// ROM Bank 0
	if (addr <= 0x3FFF)
	{
		return mData.at(addr);
	}

	// Rom Bank 01 - NN
	return mData.at(0x4000 * (bank - 1) + addr);
}