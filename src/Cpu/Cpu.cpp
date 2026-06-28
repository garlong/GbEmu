#include "Cpu.hpp"


uint8_t Cpu::getNextInstruction()
{
	return 2;
}

Instruction Cpu::decode(const uint8_t byte)
{
	return mDecoder.decode(byte);
}

void Cpu::execute(const Instruction& instr)
{
	mExecutor.execute(instr);
}