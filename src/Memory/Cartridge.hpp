#pragma once
#include "Mmu.hpp"
#include <vector>
#include <string>

class Cartridge
{
public:
	Cartridge(Mmu& mmu) : mMmu{ mmu } {}
	void loadRom(const std::string dir);

	int size{};
	int noBanks{};
private:
	Mmu& mMmu;
	std::vector<std::uint8_t> mData{};
};