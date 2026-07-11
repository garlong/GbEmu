#pragma once
#include "Common.hpp"

class Cpu;

class Executor
{
public:
	Executor(Cpu& cpu) : mCpu{ cpu } {};
	int execute(const Instruction& instr);
private:
	Cpu& mCpu;

	void LD(const Instruction& instr);
	int CALL(const Instruction& instr);
	int JP(const Instruction& instr);
	int JR(const Instruction& instr);
	void LDH(const Instruction& instr);
	void DI(const Instruction& instr);
	void EI(const Instruction& instr);
	void INC(const Instruction& instr);
	void DEC(const Instruction& instr);
	int RET(const Instruction& instr);
	void PUSH(const Instruction& instr);
	void POP(const Instruction& instr);
	void OR(const Instruction& instr);
	void XOR(const Instruction& instr);
	void AND(const Instruction& instr);
	void CP(const Instruction& instr);
	void ADD(const Instruction& instr);
	void ADC(const Instruction& instr);
	void SUB(const Instruction& instr);
	void SRL(const Instruction& instr);
	void SLA(const Instruction& instr);
	void RR(const Instruction& instr);
	void RRA(const Instruction& instr);
	void SWAP(const Instruction& instr);
	void RLCA(const Instruction& instr);
	void STOP(const Instruction& instr);
	void SBC(const Instruction& instr);
	void DAA(const Instruction& instr);
	void CPL(const Instruction& instr);
	void BIT(const Instruction& instr);
	int RETI(const Instruction& instr);
	void RST(const Instruction& instr);
	void SCF(const Instruction& instr);
	void CCF(const Instruction& instr);
	void RLA(const Instruction& instr);
	void RRCA(const Instruction& instr);
	void RLC(const Instruction& instr);
	void RRC(const Instruction& instr);
	void RL(const Instruction& instr);
	void SRA(const Instruction& instr);
	void RES(const Instruction& instr);
	void SET(const Instruction& instr);
	void HALT(const Instruction& instr);
};