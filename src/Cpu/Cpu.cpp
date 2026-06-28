#include "Cpu.hpp"

uint8_t Cpu::getNextByte()
{
	return mBus.read(PC++);
}

Instruction Cpu::decode(const uint8_t byte)
{
	return mDecoder.decode(byte);
}

void Cpu::execute(const Instruction& instr)
{
	mExecutor.execute(instr);
}

// FDE cycle
void Cpu::tick()
{
	Instruction instr = decode(getNextByte());
	
}