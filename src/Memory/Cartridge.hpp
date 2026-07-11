#pragma once
#include "Mmu.hpp"
#include <vector>
#include <string>

class Cartridge
{
public:
	Cartridge(Mmu& mmu) : mMmu{ mmu } {}
	void loadRom(const std::string dir);
	void setROMBank(uint8_t bankNo);
	uint8_t read(const uint16_t addr);

	int type{};
	int size{};
	int noBanks{};
	int bank{ 1 };
private:
	Mmu& mMmu;
	std::vector<std::uint8_t> mData{};
};