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

	void ld(const Instruction& instr);
	void call(const Instruction& instr);
	void jp(const Instruction& instr);
	void jr(const Instruction& instr);
	void ldh(const Instruction& instr);
	void di(const Instruction& instr);
	void ei(const Instruction& instr);
	void inc(const Instruction& instr);
	void dec(const Instruction& instr);
	void ret(const Instruction& instr);
	void push(const Instruction& instr);
	void pop(const Instruction& instr);
};