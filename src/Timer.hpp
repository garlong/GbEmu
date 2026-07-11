#pragma once
#include <cstdint>

class Timer
{
public:
	std::uint8_t DIV{};
	std::uint8_t TIMA{};
	std::uint8_t TMA{};
	std::uint8_t TAC{};

	void write(std::uint16_t addr, std::uint8_t byte);
	void tick(int cycles, uint8_t& IF);
private:
	int mDivCounter{};
	int mTimerCounter{};

	int getFrequency();
};