#include "Cartridge.hpp"
#include <fstream>
#include <stdexcept>
#include <algorithm>

void Cartridge::loadRom(const std::string dir)
{
	std::ifstream file{ dir, std::ios::binary | std::ios::ate };
	if (!file) { throw std::runtime_error("Failed to open file"); }
	auto size = file.tellg();
	file.seekg(0);

	mData.resize(size);
	file.read(reinterpret_cast<char*>(mData.data()), size);

	// Load the Bank 0 & 1 into memory
	std::copy_n(mData.begin(), 0x7FFF, mMmu.mMemory.begin());
}