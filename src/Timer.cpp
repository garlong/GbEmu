#include "Timer.hpp"

void Timer::tick(int cycles, uint8_t& IF)
{
    mDivCounter += cycles;
    if (mDivCounter >= 256)
    {
        mDivCounter -= 256;
        DIV++;
    }

    if (TAC & 0b100)
    {
        mTimerCounter += cycles;
        int freq = getFrequency();
        while (mTimerCounter >= freq)
        {
            mTimerCounter -= freq;
            TIMA++;
            if (TIMA == 0)
            {
                TIMA = TMA;
                IF |= 0x04;
            }
        }
    }
}

void Timer::write(std::uint16_t addr, std::uint8_t byte)
{
    switch (addr) 
    {
    case 0xFF04: DIV = 0; mDivCounter = 0; break;
    case 0xFF05: TIMA = byte; break;
    case 0xFF06: TMA = byte; break;
    case 0xFF07: TAC = byte; break;
    }
}

int Timer::getFrequency()
{
    switch (TAC & 0b11)
    {
    case 0b00: return 1024;
    case 0b01: return 16;
    case 0b10: return 64;
    case 0b11: return 256;
    }

    return 1024;
}