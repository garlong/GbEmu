#include "Cpu.hpp"
#include <print>
#include <bit>

uint8_t Cpu::getNextByte()
{
	return mBus.read(PC++);
}

Instruction Cpu::decode(const uint8_t byte)
{
	return mDecoder.decode(byte);
}

int Cpu::execute(const Instruction& instr)
{
	return mExecutor.execute(instr);
}

uint8_t Cpu::getImm8()
{
	uint8_t val = mBus.read(PC++);
	//std::print("getImm8() -> {}\n", val);
	return val;
}

uint16_t Cpu::getImm16()
{
	uint8_t low = mBus.read(PC++);
	uint8_t high = mBus.read(PC++);

	uint16_t val = 0 | (low) | (high << 8);
	//std::print("getImm16() -> {}\n", val);
	return val;
}

uint8_t& Cpu::getSmallRegister(std::variant<SmallRegister, Operand> reg)
{
	// DMG Registers are Big Endian
	if (std::holds_alternative<SmallRegister>(reg))
	{
		if constexpr (std::endian::native == std::endian::little)
		{
			switch (std::get<SmallRegister>(reg))
			{
			case SmallRegister::A: return reinterpret_cast<uint8_t*>(&AF)[1];
			case SmallRegister::FLAG: return reinterpret_cast<uint8_t&>(AF);
			case SmallRegister::B: return reinterpret_cast<uint8_t*>(&BC)[1];
			case SmallRegister::C: return reinterpret_cast<uint8_t&>(BC);
			case SmallRegister::D: return reinterpret_cast<uint8_t*>(&DE)[1];
			case SmallRegister::E: return reinterpret_cast<uint8_t&>(DE);
			case SmallRegister::H: return reinterpret_cast<uint8_t*>(&HL)[1];
			case SmallRegister::L: return reinterpret_cast<uint8_t&>(HL);
			}
		}
		else
		{
			switch (std::get<SmallRegister>(reg))
			{
			case SmallRegister::A: return reinterpret_cast<uint8_t&>(AF);
			case SmallRegister::FLAG: return reinterpret_cast<uint8_t*>(&AF)[1];
			case SmallRegister::B: return reinterpret_cast<uint8_t&>(BC);
			case SmallRegister::C: return reinterpret_cast<uint8_t*>(&BC)[1];
			case SmallRegister::D: return reinterpret_cast<uint8_t&>(DE);
			case SmallRegister::E: return reinterpret_cast<uint8_t*>(&DE)[1];
			case SmallRegister::H: return reinterpret_cast<uint8_t&>(HL);
			case SmallRegister::L: return reinterpret_cast<uint8_t*>(&HL)[1];
			}
		}
	}
	else if (std::holds_alternative<Operand>(reg))
	{
		if constexpr (std::endian::native == std::endian::little)
		{
			switch (std::get<Operand>(reg))
			{
			case Operand::A: return reinterpret_cast<uint8_t*>(&AF)[1];
			case Operand::B: return reinterpret_cast<uint8_t*>(&BC)[1];
			case Operand::C: return reinterpret_cast<uint8_t&>(BC);
			case Operand::D: return reinterpret_cast<uint8_t*>(&DE)[1];
			case Operand::E: return reinterpret_cast<uint8_t&>(DE);
			case Operand::H: return reinterpret_cast<uint8_t*>(&HL)[1];
			case Operand::L: return reinterpret_cast<uint8_t&>(HL);
			}
		}
		else
		{
			switch (std::get<Operand>(reg))
			{
			case Operand::A: return reinterpret_cast<uint8_t*>(&BC)[1];
			case Operand::B: return reinterpret_cast<uint8_t*>(&AF)[1];
			case Operand::D: return reinterpret_cast<uint8_t&>(BC);
			case Operand::E: return reinterpret_cast<uint8_t&>(DE);
			case Operand::C: return reinterpret_cast<uint8_t*>(&DE)[1];
			case Operand::H: return reinterpret_cast<uint8_t&>(DE);
			case Operand::L: return reinterpret_cast<uint8_t*>(&HL)[1];
			}
		}
	}

	throw std::runtime_error("Invalid input into getSmallRegister");
}

uint16_t& Cpu::getBigRegister(std::variant<BigRegister, Operand> reg)
{
	if (std::holds_alternative<BigRegister>(reg))
	{
		switch (std::get<BigRegister>(reg))
		{
		case BigRegister::AF: return AF;
		case BigRegister::BC: return BC;
		case BigRegister::DE: return DE;
		case BigRegister::HL: return HL;
		case BigRegister::SP: return SP;
		case BigRegister::PC: return PC;
		}
	}
	else if (std::holds_alternative<Operand>(reg))
	{
		switch (std::get<Operand>(reg))
		{
		case Operand::AF: return AF;
		case Operand::AFStk: return AF;
		case Operand::BC: return BC;
		case Operand::BCStk: return BC;
		case Operand::BCMem: return BC;
		case Operand::DE: return DE;
		case Operand::DEStk: return DE;
		case Operand::DEMem: return DE;
		case Operand::HL: return HL;
		case Operand::HLStk: return HL;
		case Operand::HLMem: return HL;
		case Operand::HLPlus: return HL;
		case Operand::HLMinus: return HL;
		case Operand::SP: return SP;
		case Operand::PC: return PC;
		}
	}

	throw std::runtime_error("Invalid input into getBigRegister");
}

bool Cpu::checkCond(std::variant<FlagCond, Operand> cond)
{
	uint8_t flagReg = getSmallRegister(SmallRegister::FLAG);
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
		case Operand::NZ: return !(flagReg >> 7 & 0b1);
		case Operand::C: return flagReg >> 4 & 0b1;
		case Operand::NC: return !(flagReg >> 4 & 0b1);
		default: throw std::runtime_error("Invalid Arugment for Cpu::checkCond");
		}
	}
}

void Cpu::setFlag(FlagCond flag, bool value)
{
	uint8_t shift{};
	switch (flag)
	{
	case FlagCond::Z: shift = 7; break;
	case FlagCond::N: shift = 6; break;
	case FlagCond::H: shift = 5; break;
	case FlagCond::C: shift = 4; break;
	}

	if (value)
	{
		getSmallRegister(SmallRegister::FLAG) |= (1 << shift);
	}
	else
	{
		getSmallRegister(SmallRegister::FLAG) &= ~(1 << shift);
	}
}

// Pushes the current value of PC onto the stack
void Cpu::saveReturnAdddress()
{
	uint16_t returnAddress = PC;
	uint8_t lowReturnAddress = returnAddress & 0xFF;
	uint8_t highReturnAddress = returnAddress >> 8 & 0xFF;

	auto& SP = getBigRegister(BigRegister::SP);
	mBus.write(--SP, highReturnAddress);
	mBus.write(--SP, lowReturnAddress);

}

void Cpu::handleInterrupts()
{
	if (!IME) { return;  }

	uint8_t IF = mBus.read(0xFF0F);
	uint8_t IE = mBus.read(0xFFFF);
	uint8_t pending = IF & IE & 0x1F;
	if (pending == 0) {
		return;
	}

	// Interrupt category are in bits 4 - 0 and the lower bit has the highest priority
	// Joypad | Serial | Timer | LCD | VBlank
	for (int i{}; i < 5; i++)
	{
		if ((pending >> i) & 0b1)
		{
			IME = false;
			turnOnIME = false;
			mBus.write(0xFF0F, IF & ~(0b1 << i));
			saveReturnAdddress();

			// jump to interrupt vector
			// VBlank: 0x40
			// LCDStat: 0x48
			// Timer: 0x50
			// Serial: 0x58
			// Joypad: 0x60
			PC = 0x0040 + (i * 8);

			return;
		}
	}
}

void Cpu::tick()
{
	if (isHalted)
	{
		uint8_t pending = mBus.read(0xFF0F) & mBus.read(0xFFFF) & 0x1F;
		if (pending > 0)
		{
			isHalted = false;
		}
	}

	handleInterrupts();

	int cycles = 0;
	if (isHalted) 
	{
		cycles = 4;
	}
	else
	{
		auto savedPC = PC;
		Instruction instr = decode(getNextByte());
		if (instr.type != InstructionType::NOP)
		{
			//std::print("0x{:x} -> {}\n", savedPC, instr);
		}

		if (turnOnIME)
		{
			turnOnIME = false;
			IME = true;
		}
		cycles = execute(instr);
	}
	mBus.mTimer.tick(cycles, mBus.getIFRegister());
}