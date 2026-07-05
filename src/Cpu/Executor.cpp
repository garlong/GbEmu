#include "Executor.hpp"
#include "Cpu.hpp"
#include <stdexcept>
#include <print>

void Executor::ld(const Instruction& instr)
{
	// ld r8, r8
	if (operandIsR8(instr.dst) && operandIsR8(instr.src))
	{
		mCpu.getSmallRegister(instr.dst) = mCpu.getSmallRegister(instr.src);
		return;
 	}

	// ld r8, imm8
	if (operandIsR8(instr.dst) && instr.src == Operand::Imm8)
	{
		mCpu.getSmallRegister(instr.dst) = mCpu.getImm8();
		return;
	}

	// ld r16, imm16
	if (operandIsR16(instr.dst) && instr.src == Operand::Imm16)
	{
		mCpu.getBigRegister(instr.dst) = mCpu.getImm16();
		return;
	}

	// ld [imm16], a
	if (instr.dst == Operand::Imm16Mem && instr.src == Operand::A)
	{
		mCpu.mBus.write(
			mCpu.getImm16(),
			mCpu.getSmallRegister(SmallRegister::A)
		);
		return;
	}

	// ld a, [imm16]
	if (instr.dst == Operand::A && instr.src == Operand::Imm16Mem)
	{
		mCpu.getSmallRegister(SmallRegister::A) = mCpu.mBus.read(mCpu.getImm16());
		return;
	}
}

void Executor::ldh(const Instruction& instr)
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
	case InstructionType::LDH: ldh(instr); return;
	case InstructionType::CALL: call(instr); return;
	case InstructionType::JP: jp(instr); return;
	case InstructionType::JR: jr(instr); return;
	default: throw std::runtime_error("Instruction Type not recognized"); return;
	}
}