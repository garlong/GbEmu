#pragma once
#include "Mmu.hpp"
#include "Cartridge.hpp"
#include "../Timer.hpp"

class Bus
{
public:
	Bus(Mmu& mmu, Cartridge& cartridge, Timer& timer) : mMmu{ mmu }, mCartridge{ cartridge }, mTimer{ timer } {}
	std::uint8_t read(std::uint16_t addr);
	void write(std::uint16_t addr, std::uint8_t byte);
	Timer& mTimer;
	uint8_t& getIFRegister();
private:
	Mmu& mMmu;
	Cartridge& mCartridge;
};