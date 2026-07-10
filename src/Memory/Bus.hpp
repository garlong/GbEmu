#pragma once
#include "Mmu.hpp"
#include "Cartridge.hpp"

class Bus
{
public:
	Bus(Mmu& mmu, Cartridge& cartridge) : mMmu{ mmu }, mCartridge{ cartridge }  {}
	std::uint8_t read(std::uint16_t addr);
	void write(std::uint16_t addr, std::uint8_t byte);
private:
	Mmu& mMmu;
	Cartridge& mCartridge;
};