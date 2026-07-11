#include "Executor.hpp"
#include "Cpu.hpp"
#include <stdexcept>
#include <print>

void Executor::LD(const Instruction& instr)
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
		if (instr.dst == Operand::HLMem)
		{
			mCpu.mBus.write(mCpu.getBigRegister(BigRegister::HL), mCpu.getImm8());
		}
		else
		{
			mCpu.getSmallRegister(instr.dst) = mCpu.getImm8();
		}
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

int Executor::CALL(const Instruction& instr)
{
	// CALL n16
	if (instr.dst == Operand::Imm16 && instr.src == Operand::None)
	{
		// Push the return address onto the stack then jump into the address pointed by n16
		uint16_t address = mCpu.getImm16();
		mCpu.saveReturnAdddress();
		mCpu.getBigRegister(BigRegister::PC) = address;
		return 6;
	}
	else
	{
		// CALL cc, n16
		uint16_t address = mCpu.getImm16();
		if (mCpu.checkCond(instr.src))
		{
			mCpu.saveReturnAdddress();
			mCpu.getBigRegister(BigRegister::PC) = address;
			return 6;
		}
		return 3;
	}

	throw std::runtime_error("Invalid CALL Instruction");
}

int Executor::JP(const Instruction& instr)
{
	//std::print("{}\n", instr);

	switch (instr.src)
	{
	case Operand::Imm16:
		mCpu.PC = mCpu.getImm16();
		return 4;

	case Operand::HL:
		mCpu.PC = mCpu.HL;
		return 1;

	default:
		// Assume it is jp cond, imm16
		uint16_t address = mCpu.getImm16();
		if (mCpu.checkCond(instr.src))
		{
			mCpu.PC = address;
			return 4;
		}
		return 3;
	}

	throw std::runtime_error("Invalid JP Instruction");
}

int Executor::JR(const Instruction& instr)
{
	int8_t address = static_cast<int8_t>(mCpu.getImm8());

	// JR Imm8
	if (instr.dst == Operand::Imm8 && instr.src == Operand::None)
	{
		mCpu.getBigRegister(BigRegister::PC) += address;
		return 3;
	}
	else
	{
		// JR cc, Imm8
		if (mCpu.checkCond(instr.src))
		{
			mCpu.getBigRegister(BigRegister::PC) += address;
			return 3;
		}
		return 2;
	}

	throw std::runtime_error("Invalid JR Instruction");
}

void Executor::LDH(const Instruction& instr)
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

void Executor::DI(const Instruction& instr)
{
	mCpu.IME = false;
	return;
}

void Executor::EI(const Instruction& instr)
{
	mCpu.turnOnIME = true;
	return;
}

void Executor::INC(const Instruction& instr)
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

void Executor::DEC(const Instruction& instr)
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

int Executor::RET(const Instruction& instr)
{
	if (instr.src != Operand::None)
	{
		if (!mCpu.checkCond(instr.src))
		{
			return 2;
		}
	}
	uint8_t low = mCpu.mBus.read(mCpu.SP++);
	uint8_t high = mCpu.mBus.read(mCpu.SP++);

	uint16_t returnAddress = (high << 8) | low;
	mCpu.PC = returnAddress;
	return (instr.src == Operand::None) ? 4 : 5;
}

void Executor::PUSH(const Instruction& instr)
{
	uint16_t val = mCpu.getBigRegister(instr.src);
	uint8_t lowVal = val & 0xFF;
	uint8_t highVal = val >> 8 & 0xFF;

	auto& SP = mCpu.getBigRegister(BigRegister::SP);
	mCpu.mBus.write(--SP, highVal);
	mCpu.mBus.write(--SP, lowVal);
}

void Executor::POP(const Instruction& instr)
{

	uint8_t lowVal = mCpu.mBus.read(mCpu.SP++);
	uint8_t highVal = mCpu.mBus.read(mCpu.SP++);
	uint16_t val = (highVal << 8) | lowVal;
	mCpu.getBigRegister(instr.dst) = val;

	if (instr.dst == Operand::AFStk)
	{
		mCpu.getSmallRegister(SmallRegister::FLAG) &= 0xF0;
	}
}

void Executor::OR(const Instruction& instr)
{
	// OR a, Imm8
	if (instr.dst == Operand::A && instr.src == Operand::Imm8)
	{
		uint8_t mask = mCpu.getImm8();

		auto& registerA = mCpu.getSmallRegister(SmallRegister::A);
		registerA |= mask;
		mCpu.setFlag(FlagCond::Z, registerA == 0);
		mCpu.setFlag(FlagCond::N, 0);
		mCpu.setFlag(FlagCond::H, 0);
		mCpu.setFlag(FlagCond::C, 0);
		return;
	}

	// OR a, r8
	if (instr.dst == Operand::A && operandIsR8(instr.src))
	{
		uint8_t mask{};
		if (instr.src == Operand::HLMem)
		{
			mask = mCpu.mBus.read(mCpu.getBigRegister(BigRegister::HL));
		}
		else
		{
			mask = mCpu.getSmallRegister(instr.src);
		}

		auto& registerA = mCpu.getSmallRegister(SmallRegister::A);
		registerA |= mask;
		mCpu.setFlag(FlagCond::Z, registerA == 0);
		mCpu.setFlag(FlagCond::N, 0);
		mCpu.setFlag(FlagCond::H, 0);
		mCpu.setFlag(FlagCond::C, 0);
		return;
	}

	throw std::runtime_error("Invalid OR Instruction");
}

void Executor::XOR(const Instruction& instr)
{
	// XOR a, Imm8
	if (instr.dst == Operand::A && instr.src == Operand::Imm8)
	{
		uint8_t mask = mCpu.getImm8();

		auto& registerA = mCpu.getSmallRegister(SmallRegister::A);
		registerA ^= mask;
		mCpu.setFlag(FlagCond::Z, registerA == 0);
		mCpu.setFlag(FlagCond::N, 0);
		mCpu.setFlag(FlagCond::H, 0);
		mCpu.setFlag(FlagCond::C, 0);
		return;
	}

	// XOR a, r8
	if (instr.dst == Operand::A && operandIsR8(instr.src))
	{
		uint8_t mask{};
		if (instr.src == Operand::HLMem)
		{
			mask = mCpu.mBus.read(mCpu.getBigRegister(BigRegister::HL));
		}
		else
		{
			mask = mCpu.getSmallRegister(instr.src);
		}

		auto& registerA = mCpu.getSmallRegister(SmallRegister::A);
		registerA ^= mask;
		mCpu.setFlag(FlagCond::Z, registerA == 0);
		mCpu.setFlag(FlagCond::N, 0);
		mCpu.setFlag(FlagCond::H, 0);
		mCpu.setFlag(FlagCond::C, 0);
		return;
	}

	throw std::runtime_error("Invalid XOR Instruction");
}

void Executor::AND(const Instruction& instr)
{
	// AND a, Imm8
	if (instr.dst == Operand::A && instr.src == Operand::Imm8)
	{
		uint8_t mask = mCpu.getImm8();

		auto& registerA = mCpu.getSmallRegister(SmallRegister::A);
		registerA &= mask;
		mCpu.setFlag(FlagCond::Z, registerA == 0);
		mCpu.setFlag(FlagCond::N, 0);
		mCpu.setFlag(FlagCond::H, 1);
		mCpu.setFlag(FlagCond::C, 0);
		return;
	}

	// AND a, r8
	if (instr.dst == Operand::A && operandIsR8(instr.src))
	{
		uint8_t mask{};
		if (instr.src == Operand::HLMem)
		{
			mask = mCpu.mBus.read(mCpu.getBigRegister(BigRegister::HL));
		}
		else
		{
			mask = mCpu.getSmallRegister(instr.src);
		}

		auto& registerA = mCpu.getSmallRegister(SmallRegister::A);
		registerA &= mask;
		mCpu.setFlag(FlagCond::Z, registerA == 0);
		mCpu.setFlag(FlagCond::N, 0);
		mCpu.setFlag(FlagCond::H, 1);
		mCpu.setFlag(FlagCond::C, 0);
		return;
	}

	throw std::runtime_error("Invalid AND Instruction");
}

void Executor::CP(const Instruction& instr)
{
	// CP a, Imm8
	if (instr.dst == Operand::A && instr.src == Operand::Imm8)
	{
		uint8_t val = mCpu.getImm8();

		uint8_t a = mCpu.getSmallRegister(SmallRegister::A);
		mCpu.setFlag(FlagCond::Z, a == val);
		mCpu.setFlag(FlagCond::N, 1);
		mCpu.setFlag(FlagCond::H, (val & 0x0F) > (a & 0x0F));
		mCpu.setFlag(FlagCond::C, val > a);
		return;
	}

	// CP a, r8
	if (instr.dst == Operand::A && operandIsR8(instr.src))
	{
		uint8_t val{};
		if (instr.src == Operand::HLMem)
		{
			val = mCpu.mBus.read(mCpu.getBigRegister(BigRegister::HL));
		}
		else
		{
			val = mCpu.getSmallRegister(instr.src);
		}

		uint8_t a = mCpu.getSmallRegister(SmallRegister::A);
		mCpu.setFlag(FlagCond::Z, a == val);
		mCpu.setFlag(FlagCond::N, 1);
		mCpu.setFlag(FlagCond::H, (val & 0x0F) > (a & 0x0F));
		mCpu.setFlag(FlagCond::C, val > a);
		return;
	}

	throw std::runtime_error("Invalid CP Instruction");
}

void Executor::ADD(const Instruction& instr)
{	
	// ADD sp, imm8
	if (instr.dst == Operand::SP && instr.src == Operand::Imm8 )
	{
		uint8_t imm8 = mCpu.getImm8();
		uint16_t sp = mCpu.getBigRegister(BigRegister::SP);

		mCpu.setFlag(FlagCond::Z, 0);
		mCpu.setFlag(FlagCond::N, 0);
		mCpu.setFlag(FlagCond::H, ((sp & 0x0F) + (imm8 & 0x0F)) > 0x0F);
		mCpu.setFlag(FlagCond::C, ((sp & 0xFF) + imm8) > 0xFF);
		mCpu.getBigRegister(BigRegister::SP) += static_cast<int8_t>(imm8);
		return;
	}

	// ADD a, imm8
	if (instr.dst == Operand::A && instr.src == Operand::Imm8)
	{
		uint8_t imm8 = mCpu.getImm8();
		uint8_t a = mCpu.getSmallRegister(SmallRegister::A);
		uint8_t result = mCpu.getSmallRegister(SmallRegister::A) + imm8;
		mCpu.setFlag(FlagCond::Z, result == 0);
		mCpu.setFlag(FlagCond::N, 0);
		mCpu.setFlag(FlagCond::H, ((a & 0x0F) + (imm8 & 0x0F)) > 0x0F);
		mCpu.setFlag(FlagCond::C, ((a & 0xFF) + imm8) > 0xFF);
		mCpu.getSmallRegister(SmallRegister::A) = result;
		return;
	}

	// ADD a, r8
	if (instr.dst == Operand::A && operandIsR8(instr.src))
	{
		uint8_t addend{};
		if (instr.src == Operand::HLMem)
		{
			addend = mCpu.mBus.read(mCpu.getBigRegister(BigRegister::HL));
		}
		else
		{
			addend = mCpu.getSmallRegister(instr.src);
		}

		uint8_t a = mCpu.getSmallRegister(SmallRegister::A);
		uint8_t result = mCpu.getSmallRegister(SmallRegister::A) + addend;
		mCpu.setFlag(FlagCond::Z, result == 0);
		mCpu.setFlag(FlagCond::N, 0);
		mCpu.setFlag(FlagCond::H, ((a & 0x0F) + (addend & 0x0F)) > 0x0F);
		mCpu.setFlag(FlagCond::C, ((a & 0xFF) + addend) > 0xFF);
		mCpu.getSmallRegister(SmallRegister::A) = result;
		return;
	}

	// ADD hl, r16
	if (instr.dst == Operand::HL && operandIsR16(instr.src))
	{
		uint16_t r16 = mCpu.getBigRegister(instr.src);
		uint16_t hl = mCpu.getBigRegister(BigRegister::HL);

		mCpu.setFlag(FlagCond::N, 0);
		mCpu.setFlag(FlagCond::H, ((hl & 0xFFF) + (r16 & 0xFFF)) > 0xFFF);
		mCpu.setFlag(FlagCond::C, ((hl & 0xFFFF) + (r16 & 0xFFFF)) > 0xFFFF);
		mCpu.getBigRegister(BigRegister::HL) += r16;
		return;
	}

	throw std::runtime_error("Invalid ADD Instruction");
}

void Executor::ADC(const Instruction& instr)
{
	uint8_t carry = mCpu.checkCond(FlagCond::C) ? 1 : 0;
	uint8_t addend{};
	if (instr.src == Operand::Imm8)
	{
		addend = mCpu.getImm8();
	}
	else if (instr.src == Operand::HLMem)
	{
		addend = mCpu.mBus.read(mCpu.getBigRegister(BigRegister::HL));
	}
	else if (operandIsR8(instr.src)) 
	{
		addend = mCpu.getSmallRegister(instr.src);
	}
	else 
	{
		throw std::runtime_error("Invalid ADC Instruction");
	}

	uint8_t a = mCpu.getSmallRegister(SmallRegister::A);
	uint16_t result = a + addend + carry;
	mCpu.setFlag(FlagCond::Z, (result & 0xFF) == 0);
	mCpu.setFlag(FlagCond::N, 0);
	mCpu.setFlag(FlagCond::H, ((a & 0x0F) + (addend & 0x0F) + carry) > 0x0F);
	mCpu.setFlag(FlagCond::C, result > 0xFF);
	mCpu.getSmallRegister(SmallRegister::A) = static_cast<uint8_t>(result);
}

void Executor::SUB(const Instruction& instr)
{
	// SUB a, imm8
	if (instr.dst == Operand::A && instr.src == Operand::Imm8)
	{
		uint8_t imm8 = mCpu.getImm8();
		uint8_t a = mCpu.getSmallRegister(SmallRegister::A);
		uint8_t result = mCpu.getSmallRegister(SmallRegister::A) - imm8;
		mCpu.setFlag(FlagCond::Z, result == 0);
		mCpu.setFlag(FlagCond::N, 1);
		mCpu.setFlag(FlagCond::H, (imm8 & 0xF) > (a & 0xF));
		mCpu.setFlag(FlagCond::C, imm8 > a);
		mCpu.getSmallRegister(SmallRegister::A) = result;
		return;
	}

	// SUB a, r8
	if (instr.dst == Operand::A && operandIsR8(instr.src))
	{
		uint8_t r8{};
		if (instr.src == Operand::HLMem)
		{
			r8 = mCpu.mBus.read(mCpu.getBigRegister(BigRegister::HL));
		}
		else
		{
			r8 = mCpu.getSmallRegister(instr.src);
		}

		uint8_t a = mCpu.getSmallRegister(SmallRegister::A);
		uint8_t result = mCpu.getSmallRegister(SmallRegister::A) - r8;
		mCpu.setFlag(FlagCond::Z, result == 0);
		mCpu.setFlag(FlagCond::N, 1);
		mCpu.setFlag(FlagCond::H, (r8 & 0xF) > (a & 0xF));
		mCpu.setFlag(FlagCond::C, r8 > a);
		mCpu.getSmallRegister(SmallRegister::A) = result;
		return;
	}

	throw std::runtime_error("Invalid SUB Instruction");
}

void Executor::SRL(const Instruction& instr)
{
	// SRL r8
	if (!operandIsR8(instr.dst)) { throw std::runtime_error("Invalid SRL Instruction"); }

	uint8_t val = (instr.dst == Operand::HLMem) ?
		mCpu.mBus.read(mCpu.getBigRegister(BigRegister::HL)) :
		mCpu.getSmallRegister(instr.dst);

	uint8_t res = val >> 1;
	mCpu.setFlag(FlagCond::Z, res == 0);
	mCpu.setFlag(FlagCond::N, 0);
	mCpu.setFlag(FlagCond::H, 0);
	mCpu.setFlag(FlagCond::C, (val & 0b1) != 0);

	if (instr.dst == Operand::HLMem)
	{
		mCpu.mBus.write(mCpu.getBigRegister(BigRegister::HL), res);
	}
	else
	{
		mCpu.getSmallRegister(instr.dst) = res;
	}

	return;
}

void Executor::SLA(const Instruction& instr)
{
	// SLA r8
	if (!operandIsR8(instr.dst)) { throw std::runtime_error("Invalid SLA Instruction"); }

	uint8_t val = (instr.dst == Operand::HLMem) ?
		mCpu.mBus.read(mCpu.getBigRegister(BigRegister::HL)) :
		mCpu.getSmallRegister(instr.dst);

	uint8_t res = val << 1;
	mCpu.setFlag(FlagCond::Z, res == 0);
	mCpu.setFlag(FlagCond::N, 0);
	mCpu.setFlag(FlagCond::H, 0);
	mCpu.setFlag(FlagCond::C, (val & 0x80) != 0);

	if (instr.dst == Operand::HLMem)
	{
		mCpu.mBus.write(mCpu.getBigRegister(BigRegister::HL), res);
	}
	else
	{
		mCpu.getSmallRegister(instr.dst) = res;
	}

	return;
}

void Executor::RR(const Instruction& instr)
{
	// RR r8
	if (!operandIsR8(instr.dst)) { throw std::runtime_error("Invalid RR Instruction"); }

	uint8_t val = (instr.dst == Operand::HLMem) ?
		mCpu.mBus.read(mCpu.getBigRegister(BigRegister::HL)) :
		mCpu.getSmallRegister(instr.dst);

	uint8_t oldCarry = mCpu.checkCond(FlagCond::C) ? 1 : 0;
	uint8_t oldBit0 = val & 0b1;
	uint8_t res = val >> 1;
	res |= (oldCarry << 7);

	mCpu.setFlag(FlagCond::Z, res == 0);
	mCpu.setFlag(FlagCond::N, 0);
	mCpu.setFlag(FlagCond::H, 0);
	mCpu.setFlag(FlagCond::C, oldBit0);

	if (instr.dst == Operand::HLMem)
	{
		mCpu.mBus.write(mCpu.getBigRegister(BigRegister::HL), res);
	}
	else
	{
		mCpu.getSmallRegister(instr.dst) = res;
	}

	return;
}

void Executor::RRA(const Instruction& instr)
{
	// RRA
	if (instr.dst != Operand::A) { throw std::runtime_error("Invalid RRA Instruction"); }
	RR(Instruction{ .type = InstructionType::RRA, .src = Operand::None, .dst = Operand::A, .cycles = 1, .bytes = 1, });
	mCpu.setFlag(FlagCond::Z, 0);

	return;
}

void Executor::SWAP(const Instruction& instr)
{
	if (!operandIsR8(instr.dst)) { throw std::runtime_error("Invalid SWAP Instruction"); }
	
	uint8_t val = instr.dst == Operand::HLMem ?
		mCpu.mBus.read(mCpu.getBigRegister(BigRegister::HL)) :
		mCpu.getSmallRegister(instr.dst);

	uint8_t low = val & 0xF;
	uint8_t high = (val >> 4) & 0xF;
	uint8_t res = (low << 4) | high;

	mCpu.setFlag(FlagCond::Z, res == 0);
	mCpu.setFlag(FlagCond::N, 0);
	mCpu.setFlag(FlagCond::H, 0);
	mCpu.setFlag(FlagCond::C, 0);


	if (instr.dst == Operand::HLMem)
	{
		mCpu.mBus.write(mCpu.getBigRegister(BigRegister::HL), res);
	}
	else
	{
		mCpu.getSmallRegister(instr.dst) = res;
	}
}

void Executor::RLCA(const Instruction& instr)
{
	uint8_t a = mCpu.getSmallRegister(SmallRegister::A);
	uint8_t bit7 = ((a >> 7) & 0b1);
	mCpu.setFlag(FlagCond::Z, 0);
	mCpu.setFlag(FlagCond::N, 0);
	mCpu.setFlag(FlagCond::H, 0);
	mCpu.setFlag(FlagCond::C, bit7 != 0);
	mCpu.getSmallRegister(SmallRegister::A) = (a << 1) | bit7;
}

void Executor::STOP(const Instruction& instr)
{
	// for now just increment pc
	mCpu.getNextByte();
}

void Executor::SBC(const Instruction& instr)
{
	uint8_t carry = mCpu.checkCond(FlagCond::C) ? 1 : 0;
	uint8_t subend{};
	if (instr.src == Operand::Imm8)
	{
		subend = mCpu.getImm8();
	}
	else if (instr.src == Operand::HLMem)
	{
		subend = mCpu.mBus.read(mCpu.getBigRegister(BigRegister::HL));
	}
	else if (operandIsR8(instr.src))
	{
		subend = mCpu.getSmallRegister(instr.src);
	}
	else
	{
		throw std::runtime_error("Invalid SUBC Instruction");
	}

	uint8_t a = mCpu.getSmallRegister(SmallRegister::A);
	uint16_t result = a - subend - carry;
	mCpu.setFlag(FlagCond::Z, (result & 0xFF) == 0);
	mCpu.setFlag(FlagCond::N, 1);
	mCpu.setFlag(FlagCond::H, ((a & 0x0F) - (subend & 0x0F) - carry) < 0);
	mCpu.setFlag(FlagCond::C, (subend + carry) > a);
	mCpu.getSmallRegister(SmallRegister::A) = static_cast<uint8_t>(result);
}

void Executor::DAA(const Instruction& instr)
{
	uint16_t adjustment{};
	uint16_t res{};
	auto a = mCpu.getSmallRegister(SmallRegister::A);

	if (mCpu.checkCond(FlagCond::N))
	{
		if (mCpu.checkCond(FlagCond::H)) { adjustment += 0x6; }
		if (mCpu.checkCond(FlagCond::C)) { adjustment += 0x60; }
		res = a - adjustment;
	}
	else 
	{
		if (mCpu.checkCond(FlagCond::H) || (a & 0xF) > 0x9) { adjustment += 0x6; }
		if (mCpu.checkCond(FlagCond::C) || (a > 0x99))
		{ 
			adjustment += 0x60; 
			mCpu.setFlag(FlagCond::C, 1);
		}
		res = a + adjustment;
	}
	mCpu.getSmallRegister(SmallRegister::A) = res;

	mCpu.setFlag(FlagCond::Z, mCpu.getSmallRegister(SmallRegister::A) == 0);
	mCpu.setFlag(FlagCond::H, 0);
}

void Executor::CPL(const Instruction& instr)
{
	uint8_t inverted = ~mCpu.getSmallRegister(SmallRegister::A);
	mCpu.setFlag(FlagCond::N, 1);
	mCpu.setFlag(FlagCond::H, 1);

	mCpu.getSmallRegister(SmallRegister::A) = inverted;
}

void Executor::BIT(const Instruction& instr)
{
	uint8_t value{};
	if (instr.src == Operand::HLMem)
	{
		value = mCpu.mBus.read(mCpu.getBigRegister(BigRegister::HL));
	}
	else
	{
		value = mCpu.getSmallRegister(instr.src);
	}

	uint8_t bit = Idx3ToBit(instr.dst);
	mCpu.setFlag(FlagCond::Z, ((value >> bit) & 0b1) == 0);
	mCpu.setFlag(FlagCond::N, 0);
	mCpu.setFlag(FlagCond::H, 1);
}

int Executor::RETI(const Instruction& instr)
{
	Instruction dummy = instr;
	dummy.src = Operand::None;
	EI(instr);
	RET(dummy);
	return 4;
}

void Executor::RST(const Instruction& instr)
{
	mCpu.saveReturnAdddress();
	uint8_t targetAddress{};
	switch (instr.dst)
	{
	case Operand::Idx0: targetAddress = 0x00; break;
	case Operand::Idx1: targetAddress = 0x08; break;
	case Operand::Idx2: targetAddress = 0x10; break;
	case Operand::Idx3: targetAddress = 0x18; break;
	case Operand::Idx4: targetAddress = 0x20; break;
	case Operand::Idx5: targetAddress = 0x28; break;
	case Operand::Idx6: targetAddress = 0x30; break;
	case Operand::Idx7: targetAddress = 0x38; break;
	default: throw std::runtime_error("Wrong instr.dst inputted into Executor::RST");
	};

	mCpu.getBigRegister(BigRegister::PC) = targetAddress;
}

void Executor::SCF(const Instruction& instr)
{
	mCpu.setFlag(FlagCond::N, 0);
	mCpu.setFlag(FlagCond::H, 0);
	mCpu.setFlag(FlagCond::C, 1);
}

void Executor::CCF(const Instruction& instr)
{
	mCpu.setFlag(FlagCond::N, 0);
	mCpu.setFlag(FlagCond::H, 0);
	mCpu.setFlag(FlagCond::C, !mCpu.checkCond(FlagCond::C));
}

void Executor::RLA(const Instruction& instr)
{
	uint8_t a = mCpu.getSmallRegister(SmallRegister::A);
	uint8_t newBit0 = mCpu.checkCond(FlagCond::C) ? 1 : 0;
	
	uint8_t res = a << 1;
	res |= newBit0;
	mCpu.getSmallRegister(SmallRegister::A) = res;

	mCpu.setFlag(FlagCond::Z, 0);
	mCpu.setFlag(FlagCond::N, 0);
	mCpu.setFlag(FlagCond::H, 0);
	mCpu.setFlag(FlagCond::C, (a >> 7) & 0b1);
}

void Executor::RRCA(const Instruction& instr)
{
	uint8_t a = mCpu.getSmallRegister(SmallRegister::A);
	uint8_t bit0 = a & 0b1;
	uint8_t newBit0 = mCpu.checkCond(FlagCond::C) ? 1 : 0;

	mCpu.getSmallRegister(SmallRegister::A) = (a >> 1) | (bit0 << 7);

	mCpu.setFlag(FlagCond::Z, 0);
	mCpu.setFlag(FlagCond::N, 0);
	mCpu.setFlag(FlagCond::H, 0);
	mCpu.setFlag(FlagCond::C, bit0);
}

void Executor::RLC(const Instruction& instr)
{
	uint8_t val{};
	if (instr.dst == Operand::HLMem)
	{
		val = mCpu.mBus.read(mCpu.getBigRegister(BigRegister::HL));
	}
	else
	{
		val = mCpu.getSmallRegister(instr.dst);
	}

	uint8_t bit7 = (val >> 7) & 0b1;
	uint8_t res = val << 1;
	res |= bit7;

	mCpu.setFlag(FlagCond::Z, res == 0);
	mCpu.setFlag(FlagCond::N, 0);
	mCpu.setFlag(FlagCond::H, 0);
	mCpu.setFlag(FlagCond::C, bit7);

	if (instr.dst == Operand::HLMem)
	{
		mCpu.mBus.write(mCpu.getBigRegister(BigRegister::HL), res);
	}
	else
	{
		mCpu.getSmallRegister(instr.dst) = res;
	}
}

void Executor::RRC(const Instruction& instr)
{
	uint8_t val{};
	if (instr.dst == Operand::HLMem)
	{
		val = mCpu.mBus.read(mCpu.getBigRegister(BigRegister::HL));
	}
	else
	{
		val = mCpu.getSmallRegister(instr.dst);
	}

	uint8_t bit0 = val & 0b1;
	uint8_t res = val >> 1;
	res |= (bit0 << 7);

	mCpu.setFlag(FlagCond::Z, res == 0);
	mCpu.setFlag(FlagCond::N, 0);
	mCpu.setFlag(FlagCond::H, 0);
	mCpu.setFlag(FlagCond::C, bit0);

	if (instr.dst == Operand::HLMem)
	{
		mCpu.mBus.write(mCpu.getBigRegister(BigRegister::HL), res);
	}
	else
	{
		mCpu.getSmallRegister(instr.dst) = res;
	}
}

void Executor::RL(const Instruction& instr)
{
	uint8_t val{};
	if (instr.dst == Operand::HLMem)
	{
		val = mCpu.mBus.read(mCpu.getBigRegister(BigRegister::HL));
	}
	else
	{
		val = mCpu.getSmallRegister(instr.dst);
	}
	uint8_t newBit0 = mCpu.checkCond(FlagCond::C) ? 1 : 0;

	uint8_t res = val << 1;
	res |= newBit0;
	mCpu.setFlag(FlagCond::Z, res == 0);
	mCpu.setFlag(FlagCond::N, 0);
	mCpu.setFlag(FlagCond::H, 0);
	mCpu.setFlag(FlagCond::C, (val >> 7) & 0b1);

	if (instr.dst == Operand::HLMem)
	{
		mCpu.mBus.write(mCpu.getBigRegister(BigRegister::HL), res);
	}
	else
	{
		mCpu.getSmallRegister(instr.dst) = res;
	}
}

void Executor::SRA(const Instruction& instr)
{
	uint8_t val{};
	if (instr.dst == Operand::HLMem)
	{
		val = mCpu.mBus.read(mCpu.getBigRegister(BigRegister::HL));
	}
	else
	{
		val = mCpu.getSmallRegister(instr.dst);
	}

	uint8_t bit7 = (val >> 7) & 0b1;
	uint8_t res = val >> 1;
	res |= (bit7 << 7);

	mCpu.setFlag(FlagCond::Z, res == 0);
	mCpu.setFlag(FlagCond::N, 0);
	mCpu.setFlag(FlagCond::H, 0);
	mCpu.setFlag(FlagCond::C, val & 0b1);


	if (instr.dst == Operand::HLMem)
	{
		mCpu.mBus.write(mCpu.getBigRegister(BigRegister::HL), res);
	}
	else
	{
		mCpu.getSmallRegister(instr.dst) = res;
	}
}

void Executor::RES(const Instruction& instr)
{
	uint8_t value{};
	if (instr.src == Operand::HLMem)
	{
		value = mCpu.mBus.read(mCpu.getBigRegister(BigRegister::HL));
	}
	else
	{
		value = mCpu.getSmallRegister(instr.src);
	}

	uint8_t bit = Idx3ToBit(instr.dst);
	uint8_t res = value & ~(0b1 << bit);

	if (instr.src == Operand::HLMem)
	{
		mCpu.mBus.write(mCpu.getBigRegister(BigRegister::HL), res);
	}
	else
	{
		mCpu.getSmallRegister(instr.src) = res;
	}
}

void Executor::SET(const Instruction& instr)
{
	uint8_t value{};
	if (instr.src == Operand::HLMem)
	{
		value = mCpu.mBus.read(mCpu.getBigRegister(BigRegister::HL));
	}
	else
	{
		value = mCpu.getSmallRegister(instr.src);
	}

	uint8_t bit = Idx3ToBit(instr.dst);
	uint8_t res = value | (0b1 << bit);

	if (instr.src == Operand::HLMem)
	{
		mCpu.mBus.write(mCpu.getBigRegister(BigRegister::HL), res);
	}
	else
	{
		mCpu.getSmallRegister(instr.src) = res;
	}
}

void Executor::HALT(const Instruction& instr)
{
	mCpu.isHalted = true;
}

int Executor::execute(const Instruction& instr)
{
	int mCycles = instr.cycles;
	switch (instr.type)
	{
	case InstructionType::NOP: break;
	case InstructionType::LD: LD(instr); break;
	case InstructionType::LDH: LDH(instr); break;
	case InstructionType::CALL: mCycles = CALL(instr); break;
	case InstructionType::JP: mCycles = JP(instr); break;
	case InstructionType::JR: mCycles = JR(instr); break;
	case InstructionType::EI: EI(instr); break;
	case InstructionType::DI: DI(instr); break;
	case InstructionType::INC: INC(instr); break;
	case InstructionType::DEC: DEC(instr); break;
	case InstructionType::RET: mCycles = RET(instr); break;
	case InstructionType::PUSH: PUSH(instr); break;
	case InstructionType::POP: POP(instr); break;
	case InstructionType::OR: OR(instr); break;
	case InstructionType::XOR: XOR(instr); break;
	case InstructionType::AND: AND(instr); break;
	case InstructionType::CP: CP(instr); break;
	case InstructionType::ADD: ADD(instr); break;
	case InstructionType::ADC: ADC(instr); break;
	case InstructionType::SUB: SUB(instr); break;
	case InstructionType::SRL: SRL(instr); break;
	case InstructionType::SLA: SLA(instr); break;
	case InstructionType::RR: RR(instr); break;
	case InstructionType::RRA: RRA(instr); break;
	case InstructionType::SWAP: SWAP(instr); break;
	case InstructionType::RLCA: RLCA(instr); break;
	case InstructionType::STOP: STOP(instr); break;
	case InstructionType::SBC: SBC(instr); break;
	case InstructionType::DAA: DAA(instr); break;
	case InstructionType::CPL: CPL(instr); break;
	case InstructionType::BIT: BIT(instr); break;
	case InstructionType::RETI: mCycles = RETI(instr); break;
	case InstructionType::RST: RST(instr); break;
	case InstructionType::SCF: SCF(instr); break;
	case InstructionType::CCF: CCF(instr); break;
	case InstructionType::RLA: RLA(instr); break;
	case InstructionType::RRCA: RRCA(instr); break;
	case InstructionType::RLC: RLC(instr); break;
	case InstructionType::RRC: RRC(instr); break;
	case InstructionType::RL: RL(instr); break;
	case InstructionType::SRA: SRA(instr); break;
	case InstructionType::RES: RES(instr); break;
	case InstructionType::SET: SET(instr); break;
	case InstructionType::HALT: HALT(instr); break;
	default: throw std::runtime_error("Instruction Type not recognized"); break;
	}
	return mCycles * 4;
}