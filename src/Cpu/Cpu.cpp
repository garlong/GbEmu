#include "Cpu.hpp"
#include <print>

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

uint8_t Cpu::getImm8()
{
	return mBus.read(PC++);
}

uint16_t Cpu::getImm16()
{
	uint8_t low = mBus.read(PC++);
	uint8_t high = mBus.read(PC++);
	uint16_t res = 0 | (low) | (high << 8);
	std::print("Retruned Imm16 value 0x{:x}\n", res);
	return res;
}

uint8_t Cpu::getLowRegister(LowRegister reg)
{
	// DMG Registers are Big Endian
	switch (reg)
	{
	case LowRegister::A: return getHighRegister(HighRegister::AF) >> 8 & 0xFF;
	case LowRegister::FLAG: return getHighRegister(HighRegister::AF) & 0xFF;
	case LowRegister::B: return getHighRegister(HighRegister::BC) >> 8 & 0xFF;
	case LowRegister::C: return getHighRegister(HighRegister::BC) & 0xFF;
	case LowRegister::D: return getHighRegister(HighRegister::DE) >> 8 & 0xFF;
	case LowRegister::E: return getHighRegister(HighRegister::DE) & 0xFF;
	case LowRegister::H: return getHighRegister(HighRegister::HL) >> 8 & 0xFF;
	case LowRegister::L: return getHighRegister(HighRegister::HL) & 0xFF;
	}
}

bool Cpu::checkCond(std::variant<FlagCond, Operand> cond)
{
	uint8_t flagReg = getLowRegister(LowRegister::FLAG);
	if (std::holds_alternative<FlagCond>(cond))
	{
		switch (std::get<FlagCond>(cond))
		{
		case FlagCond::Z: return flagReg >> 7 & 0b1;
		case FlagCond::N: return flagReg >> 6 & 0b1;
		case FlagCond::H: return flagReg >> 5 & 0b1;
		case FlagCond::C: return flagReg >> 4 & 0b1;
		}
	}
	else
	{
		switch (std::get<Operand>(cond))
		{
		case Operand::Z: return flagReg >> 7 & 0b1;
		case Operand::NZ: return !flagReg >> 7 & 0b1;
		case Operand::C: return flagReg >> 4 & 0b1;
		case Operand::NC: return !flagReg >> 4 & 0b1;
		default: throw std::runtime_error("Invalid Arugment for Cpu::checkCond");
		}
	}
}

uint16_t Cpu::getHighRegister(HighRegister reg)
{
	switch (reg)
	{
	case HighRegister::AF: return AF;
	case HighRegister::BC: return BC;
	case HighRegister::DE: return DE;
	case HighRegister::HL: return HL;
	case HighRegister::SP: return SP;
	case HighRegister::PC: return PC;
	}
}

// FDE cycle
void Cpu::tick()
{
	auto savedPC = PC;
	Instruction instr = decode(getNextByte());
	std::print("0x{:x} -> {}\n", savedPC, instr);

	execute(instr);
}