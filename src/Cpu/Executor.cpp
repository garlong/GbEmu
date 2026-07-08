#include "Executor.hpp"
#include "Cpu.hpp"
#include <stdexcept>
#include <print>

void Executor::ld(const Instruction& instr)
{
	// ld r8, r8
	if (operandIsR8(instr.dst) && operandIsR8(instr.src))
	{
		if (instr.dst != Operand::HLMem && instr.src != Operand::HLMem)
		{
			mCpu.getSmallRegister(instr.dst) = mCpu.getSmallRegister(instr.src);
		}
		else
		{
			if (instr.dst == Operand::HLMem)
			{
				// ld [hl], r8
				mCpu.mBus.write(mCpu.getBigRegister(BigRegister::HL), mCpu.getSmallRegister(instr.src));
			}
			else if (instr.src == Operand::HLMem)
			{
				// ld r8, [hl]
				mCpu.getSmallRegister(instr.dst) = mCpu.mBus.read(mCpu.getBigRegister(BigRegister::HL));
			}
		}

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

	// ld [r16mem], a
	if (operandIsR16Mem(instr.dst) && instr.src == Operand::A)
	{
		mCpu.mBus.write(mCpu.getBigRegister(instr.dst), mCpu.getSmallRegister(SmallRegister::A));
		
		if (instr.dst == Operand::HLMinus)
		{
			mCpu.getBigRegister(BigRegister::HL) -= 1;
		}
		else if (instr.dst == Operand::HLPlus)
		{
			mCpu.getBigRegister(BigRegister::HL) += 1;
		}
		
		return;
	}

	// ld a, [r16mem]
	if (instr.dst == Operand::A && operandIsR16Mem(instr.src))
	{
		mCpu.getSmallRegister(SmallRegister::A) = mCpu.mBus.read(mCpu.getBigRegister(instr.src));

		if (instr.src == Operand::HLMinus)
		{
			mCpu.getBigRegister(BigRegister::HL) -= 1;
		}
		else if (instr.src == Operand::HLPlus)
		{
			mCpu.getBigRegister(BigRegister::HL) += 1;
		}
		return;
	}

	// ld [imm16], sp
	if (instr.dst == Operand::Imm16Mem && instr.src == Operand::SP)
	{
		uint16_t memAddress = mCpu.getImm16();
		mCpu.mBus.write(memAddress, mCpu.SP & 0xFF );
		mCpu.mBus.write(memAddress + 1, mCpu.SP >> 8);
		return;
	}

	// ld sp, hl
	if (instr.dst == Operand::SP && instr.src == Operand::HL)
	{
		mCpu.getBigRegister(BigRegister::SP) = mCpu.getBigRegister(BigRegister::HL);
		return;
	}

	// ld hl, sp + imm8
	if (instr.dst == Operand::HL && instr.src == Operand::Imm8)
	{
		uint8_t imm8 = mCpu.getImm8();
		uint16_t sum = mCpu.SP + static_cast<int8_t>(imm8);
		mCpu.getBigRegister(BigRegister::HL) = sum;

		mCpu.setFlag(FlagCond::Z, 0);
		mCpu.setFlag(FlagCond::N, 0);
		mCpu.setFlag(FlagCond::H, ((mCpu.SP & 0xF) + (imm8 & 0xF)) > 0xF);
		mCpu.setFlag(FlagCond::C, ((mCpu.SP & 0xFF) + imm8) > 0xFF);
		return;
	}

	throw std::runtime_error("Invalid LD Instruction");
}

void Executor::call(const Instruction& instr)
{
	// CALL n16
	if (instr.dst == Operand::Imm16 && instr.src == Operand::None)
	{
		// Push the return address onto the stack then jump into the address pointed by n16
		uint16_t address = mCpu.getImm16();
		mCpu.saveReturnAdddress();
		mCpu.getBigRegister(BigRegister::PC) = address;
		return;
	}
	else
	{
		// CALL cc, n16
		uint16_t address = mCpu.getImm16();
		if (mCpu.checkCond(instr.src))
		{
			mCpu.saveReturnAdddress();
			mCpu.getBigRegister(BigRegister::PC) = address;
		}
		return;
	}

	throw std::runtime_error("Invalid CALL Instruction");
}

void Executor::jp(const Instruction& instr)
{
	//std::print("{}\n", instr);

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

	throw std::runtime_error("Invalid JP Instruction");
}

void Executor::jr(const Instruction& instr)
{
	int8_t address = static_cast<int8_t>(mCpu.getImm8());
	// JR Imm8
	if (instr.dst == Operand::Imm8 && instr.src == Operand::None)
	{
		mCpu.getBigRegister(BigRegister::PC) += address;
		return;
	}
	else
	{
		// JR cc, Imm8
		if (mCpu.checkCond(instr.src))
		{
			mCpu.getBigRegister(BigRegister::PC) += address;
		}
		return;
	}

	throw std::runtime_error("Invalid JR Instruction");
}

void Executor::ldh(const Instruction& instr)
{
	// ldh a, [Imm8] 
	if (instr.dst == Operand::A && instr.src == Operand::Imm8)
	{
		uint16_t address = 0xFF00 + mCpu.getImm8();
		mCpu.getSmallRegister(SmallRegister::A) = mCpu.mBus.read(address);
		return;
	}

	// ldh [Imm8], a
	if (instr.dst == Operand::Imm8 && instr.src == Operand::A)
	{
		mCpu.mBus.write(0xFF00 + mCpu.getImm8(), mCpu.getSmallRegister(SmallRegister::A));
		return;
	}

	// ldh a, [c]
	if (instr.dst == Operand::A && instr.src == Operand::C)
	{
		// Copy byte at 0xFF00 + C into A
		mCpu.getSmallRegister(SmallRegister::A) = mCpu.mBus.read(mCpu.getSmallRegister(SmallRegister::C) + 0xFF00);
		return;
	}

	// ldh [c], a
	if (instr.dst == Operand::C && instr.src == Operand::A)
	{
		// Copy into 0xFF00 + C the value of A
		uint16_t address = mCpu.getSmallRegister(SmallRegister::C) + 0xFF00;
		mCpu.mBus.write(address, mCpu.getSmallRegister(SmallRegister::A));
		return;
	}

	throw std::runtime_error("Invalid LDH Instruction");
}

void Executor::di(const Instruction& instr)
{
	mCpu.IME = false;
	return;
}

void Executor::ei(const Instruction& instr)
{
	// todo: add a one-instruction delay to this instruction
	mCpu.IME = true;
	return;
}

void Executor::inc(const Instruction& instr)
{
	// INC r16
	if (operandIsR16(instr.dst))
	{
		mCpu.getBigRegister(instr.dst) += 1;
		return;
	}

	// INC r8
	if (operandIsR8(instr.dst))
	{
		uint16_t address{};
		uint8_t val{};

		if (instr.dst == Operand::HLMem)
		{
			address = mCpu.getBigRegister(BigRegister::HL);
			val = mCpu.mBus.read(address);
		}
		else
		{
			val = mCpu.getSmallRegister(instr.dst);
		}

		uint8_t res = val + 1;
		mCpu.setFlag(FlagCond::Z, res == 0);
		mCpu.setFlag(FlagCond::N, false);
		mCpu.setFlag(FlagCond::H, (val & 0x0F) == 0x0F);

		if (instr.dst == Operand::HLMem) {
			mCpu.mBus.write(address, res);
		}
		else {
			mCpu.getSmallRegister(instr.dst) = res;
		}

		return;
	}

	throw std::runtime_error("Invalid INC Instruction");
}

void Executor::dec(const Instruction& instr)
{
	// DEC r16
	if (operandIsR16(instr.dst))
	{
		mCpu.getBigRegister(instr.dst) -= 1;
		return;
	}

	// DEC r8
	if (operandIsR8(instr.dst))
	{
		uint16_t address{};
		uint8_t val{};
		
		if (instr.dst == Operand::HLMem)
		{
			address = mCpu.getBigRegister(BigRegister::HL);
			val = mCpu.mBus.read(address);
		}
		else 
		{
			val = mCpu.getSmallRegister(instr.dst);
		}

		uint8_t res = val - 1;
		mCpu.setFlag(FlagCond::Z, res == 0);
		mCpu.setFlag(FlagCond::N, true);
		mCpu.setFlag(FlagCond::H, (val & 0x0F) == 0x00);

		if (instr.dst == Operand::HLMem) {
			mCpu.mBus.write(address, res);
		}
		else {
			mCpu.getSmallRegister(instr.dst) = res;
		}

		return;
	}

	throw std::runtime_error("Invalid DEC Instruction");
}

void Executor::ret(const Instruction& instr)
{
	if (instr.src != Operand::None)
	{
		if (!mCpu.checkCond(instr.src))
		{
			return;
		}
	}
	uint8_t low = mCpu.mBus.read(mCpu.SP++);
	uint8_t high = mCpu.mBus.read(mCpu.SP++);

	uint16_t returnAddress = (high << 8) | low;
	mCpu.PC = returnAddress;
	return;
}

void Executor::push(const Instruction& instr)
{
	uint16_t val = mCpu.getBigRegister(instr.src);
	uint8_t lowVal = val & 0xFF;
	uint8_t highVal = val >> 8 & 0xFF;

	auto& SP = mCpu.getBigRegister(BigRegister::SP);
	mCpu.mBus.write(--SP, highVal);
	mCpu.mBus.write(--SP, lowVal);
}

void Executor::pop(const Instruction& instr)
{
	uint8_t lowVal = mCpu.mBus.read(mCpu.SP++);
	uint8_t highVal = mCpu.mBus.read(mCpu.SP++);
	uint16_t val = (highVal << 8) | lowVal;

	mCpu.getBigRegister(instr.dst) = val;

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
	case InstructionType::EI: ei(instr); return;
	case InstructionType::DI: di(instr); return;
	case InstructionType::INC: inc(instr); return;
	case InstructionType::DEC: dec(instr); return;
	case InstructionType::RET: ret(instr); return;
	case InstructionType::PUSH: push(instr); return;
	case InstructionType::POP: pop(instr); return;
	default: throw std::runtime_error("Instruction Type not recognized"); return;
	}
}