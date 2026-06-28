#pragma once
#include "Mmu.hpp"

class Bus
{
public:
	Bus(Mmu& mmu) : mMmu{mmu} {}
private:
	Mmu& mMmu;
};