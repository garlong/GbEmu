#include "Bus.hpp"
#include <print>
#include <stdexcept>

uint8_t& Bus::getIFRegister() { return mMmu.mMemory.at(0xFF0F); }

std::uint8_t Bus::read(std::uint16_t addr)
{
    // Trying to read from ROM Bank 0 - NN
    if (addr <= 0x7FFF)
    {
        return mCartridge.read(addr);
    }

	return mMmu.mMemory.at(addr);
}

void Bus::write(std::uint16_t addr, std::uint8_t byte)
{
    mMmu.mMemory.at(addr) = byte;

    if (addr <= 0x1FFF)
    {
        std::print("0x{:x} - RAM Enable\n", addr);
        std::print("Wrote Byte 0b{:b} \n", byte);
    } 
    else if (addr >= 0x2000 && addr <= 0x3FFF)
    {
        mCartridge.setROMBank(byte);
    }
    else if (addr >= 0x4000 && addr <= 0x5FFF)
    {
        std::print("0x{:x} - RAM Bank Number - or - Upper Bits of ROM Bank Number\n", addr);
        std::print("Wrote Byte 0b{:b} \n", byte);
    }
    else if (addr >= 0x6000 && addr <= 0x7FFF)
    {
        std::print("0x{:x} - Banking Mode Select\n", addr);
        std::print("Wrote Byte 0b{:b} \n", byte);

    }
    else if (addr >= 0xFF04 && addr <= 0xFF07)
    {
        mTimer.write(addr, byte);
    }

    // Blaarg tests will output test result to serial port
    if (addr == 0xFF02 && byte == 0x81) {
        std::fflush(stdout);
        char c = static_cast<char>(mMmu.mMemory.at(0xFF01));
        std::print("{}", c);
        std::fflush(stdout);
    }
}