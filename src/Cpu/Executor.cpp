#include "Executor.hpp"
#include "Cpu.hpp"
#include <stdexcept>
#include <print>

void Executor::ld(const Instruction& instr)
{
}

void Executor::call(const Instruction& instr)
{
}

void Executor::jp(const Instruction& instr)
{
	std::print("{}\n", instr);

	switch (instr.src)
	{
	case Operand::Imm16:
		mCpu.PC = mCpu.getImm16();
		return;

	case Operand::HL:
		mCpu.PC = mCpu.HL;
		return;

	default:
		// Assume it is jp cond, imm16
		if (mCpu.checkCond(instr.src))
		{
			mCpu.PC = mCpu.getImm16();
		}
		return;
	}
}

void Executor::jr(const Instruction& instr)
{
}

void Executor::execute(const Instruction& instr)
{
	switch (instr.type)
	{
	case InstructionType::NOP: return;
	case InstructionType::LD: ld(instr); return;
	case InstructionType::CALL: call(instr); return;
	case InstructionType::JP: jp(instr); return;
	case InstructionType::JR: jr(instr); return;
	default: throw std::runtime_error("Instruction Type not recognized"); return;
	}
}