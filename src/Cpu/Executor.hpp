#pragma once
#include "Common.hpp"

class Cpu;

class Executor
{
public:
	Executor(Cpu& cpu) : mCpu{ cpu } {};
	void execute(const Instruction& instr);
private:
	Cpu& mCpu;

};