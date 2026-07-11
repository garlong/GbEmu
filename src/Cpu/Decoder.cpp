#include <stdexcept>
#include "Decoder.hpp"
#include "Cpu.hpp"

static uint8_t getBits(const uint8_t byte, const uint8_t shift, const uint8_t mask)
{
	return (byte >> shift) & mask;
}

Instruction Decoder::decodeBlock0_000(const uint8_t byte)
{
	uint8_t bit5 = getBits(byte, 5, 0b1);
	uint8_t bit43 = getBits(byte, 3, 0b11);
	if (bit5 == 0b0)
	{
		switch (bit43)
		{
		case 0b00:
			// nop
			return Instruction
			{
				.type = InstructionType::NOP,
				.src = Operand::None,
				.dst = Operand::None,
				.cycles = 1,
				.bytes = 1,
			};

		case 0b01:
			// ld [imm16], sp
			return Instruction
			{
				.type = InstructionType::LD,
				.src = Operand::SP,
				.dst = Operand::Imm16Mem,
				.cycles = 5,
				.bytes = 3,
			};
		case 0b10:
			// stop
			return Instruction
			{
				.type = InstructionType::STOP,
				.src = Operand::None,
				.dst = Operand::None,
				.cycles = 1,
				.bytes = 2,
			};

		case 0b11:
			// jr imm8	
			return Instruction
			{
				.type = InstructionType::JR,
				.src = Operand::None,
				.dst = Operand::Imm8,
				.cycles = 3,
				.bytes = 2,
			};

		default: throw std::runtime_error("Invalid Opcode for Block 0");
		}
	}
	else
	{
		// jr cond, imm8
		return Instruction
		{
			.type = InstructionType::JR,
			.src = byteToCond(bit43),
			.dst = Operand::Imm8,
			.cycles = 3,
			.bytes = 2,
		};
	}
}

Instruction Decoder::decodeBlock0_001(const uint8_t byte)
{
	uint8_t bit3 = getBits(byte, 3, 0b1);
	uint8_t bit54 = getBits(byte, 4, 0b11);
	if (bit3 == 0b0)
	{
		// ld r16, imm16
		return Instruction
		{
			.type = InstructionType::LD,
			.src = Operand::Imm16,
			.dst = byteToR16(bit54),
			.cycles = 3,
			.bytes = 3,
		};
	}
	else
	{
		// add hl, r16
		return Instruction
		{
			.type = InstructionType::ADD,
			.src = byteToR16(bit54),
			.dst = Operand::HL,
			.cycles = 2,
			.bytes = 1,
		};
	}
}

Instruction Decoder::decodeBlock0_010(const uint8_t byte)
{
	uint8_t bit3 = getBits(byte, 3, 0b1);
	uint8_t bit54 = getBits(byte, 4, 0b11);
	if (bit3 == 0b0)
	{
		// ld [r16mem], a
		return Instruction
		{
			.type = InstructionType::LD,
			.src = Operand::A,
			.dst = byteToR16Mem(bit54),
			.cycles = 2,
			.bytes = 1,
		};
	}
	else
	{
		// ld a, [r16mem]
		return Instruction
		{
			.type = InstructionType::LD,
			.src = byteToR16Mem(bit54),
			.dst = Operand::A,
			.cycles = 2,
			.bytes = 1,
		};
	}
}

Instruction Decoder::decodeBlock0_011(const uint8_t byte)
{
	uint8_t bit3 = getBits(byte, 3, 0b1);
	uint8_t bit54 = getBits(byte, 4, 0b11);
	if (bit3 == 0b0)
	{
		// inc r16
		return Instruction
		{
			.type = InstructionType::INC,
			.src = Operand::None,
			.dst = byteToR16(bit54),
			.cycles = 2,
			.bytes = 1,
		};
	}
	else
	{
		// dec r16
		return Instruction
		{
			.type = InstructionType::DEC,
			.src = Operand::None,
			.dst = byteToR16(bit54),
			.cycles = 2,
			.bytes = 1,
		};
	}
}

Instruction Decoder::decodeBlock0_100(const uint8_t byte)
{
	// inc r8
	Operand dstOp = byteToR8(getBits(byte, 3, 0b111));
	return Instruction
	{
		.type = InstructionType::INC,
		.src = Operand::None,
		.dst = dstOp,
		.cycles = static_cast<size_t>((dstOp == Operand::HLMem) ? 3 : 1),
		.bytes = 1,
	};
}

Instruction Decoder::decodeBlock0_101(const uint8_t byte)
{
	// dec r8
	Operand dstOp = byteToR8(getBits(byte, 3, 0b111));
	return Instruction
	{
		.type = InstructionType::DEC,
		.src = Operand::None,
		.dst = dstOp,
		.cycles = static_cast<size_t>((dstOp == Operand::HLMem) ? 3 : 1),
		.bytes = 1,
	};
}

Instruction Decoder::decodeBlock0_110(const uint8_t byte)
{
	// ld r8, imm8
	Operand dstOp = byteToR8(getBits(byte, 3, 0b111));
	return Instruction
	{
		.type = InstructionType::LD,
		.src = Operand::Imm8,
		.dst = dstOp,
		.cycles = static_cast<size_t>((dstOp == Operand::HLMem) ? 3 : 2),
		.bytes = 2,
	};
}

Instruction Decoder::decodeBlock0_111(const uint8_t byte)
{
	uint8_t bit543 = getBits(byte, 3, 0b111);

	constexpr Instruction table[8] =
	{
		Instruction {.type = InstructionType::RLCA, .src = Operand::None, .dst = Operand::A, .cycles = 1, .bytes = 1, },
		Instruction {.type = InstructionType::RRCA, .src = Operand::None, .dst = Operand::A, .cycles = 1, .bytes = 1, },
		Instruction {.type = InstructionType::RLA, .src = Operand::None, .dst = Operand::A, .cycles = 1, .bytes = 1, },
		Instruction {.type = InstructionType::RRA, .src = Operand::None, .dst = Operand::A, .cycles = 1, .bytes = 1, },
		Instruction {.type = InstructionType::DAA, .src = Operand::None, .dst = Operand::None, .cycles = 1, .bytes = 1, },
		Instruction {.type = InstructionType::CPL, .src = Operand::A, .dst = Operand::A, .cycles = 1, .bytes = 1, },
		Instruction {.type = InstructionType::SCF, .src = Operand::None, .dst = Operand::None, .cycles = 1, .bytes = 1, },
		Instruction {.type = InstructionType::CCF, .src = Operand::None, .dst = Operand::None, .cycles = 1, .bytes = 1, },
	};

	return table[bit543];
}

Instruction Decoder::decodeBlock0(const uint8_t byte)
{
	// Block 0 is further seperated by the first 3 bits
	uint8_t tribble = byte & 0b111;

	switch (tribble)
	{
	case 0b000: return decodeBlock0_000(byte);
	case 0b001: return decodeBlock0_001(byte);
	case 0b010: return decodeBlock0_010(byte);
	case 0b011: return decodeBlock0_011(byte);
	case 0b100: return decodeBlock0_100(byte);
	case 0b101: return decodeBlock0_101(byte);
	case 0b110: return decodeBlock0_110(byte);
	case 0b111: return decodeBlock0_111(byte);
	}
}

Instruction Decoder::decodeBlock1(const uint8_t byte)
{
	uint8_t bit543210 = getBits(byte, 0, 0b111111);

	if (bit543210 == 0b110110)
	{
		// halt
		return Instruction
		{
			.type = InstructionType::HALT,
			.src = Operand::None,
			.dst = Operand::None,
			.cycles = 1,
			.bytes = 1,
		};
	}

	uint8_t bit543 = getBits(byte, 3, 0b111);
	uint8_t bit210 = getBits(byte, 0, 0b111);

	Operand srcOp = byteToR8(bit210);
	Operand dstOp = byteToR8(bit543);

	// ld r8, r8
	size_t mCycles = (srcOp == Operand::HLMem || dstOp == Operand::HLMem) ? 2 : 1;
	return Instruction
	{
		.type = InstructionType::LD,
		.src = srcOp,
		.dst = dstOp,
		.cycles = mCycles,
		.bytes = 1,
	};
}

Instruction Decoder::decodeBlock2(const uint8_t byte)
{
	uint8_t bit543 = getBits(byte, 3, 0b111);
	uint8_t bit321 = getBits(byte, 0, 0b111);

	Operand srcOp = byteToR8(bit321);
	size_t cycles = (srcOp == Operand::HLMem) ? 2 : 1;

	switch (bit543)
	{
	case 0b000:
		return Instruction{ .type = InstructionType::ADD, .src = srcOp, .dst = Operand::A, .cycles = cycles, .bytes = 1, };
	case 0b001:
		return Instruction{ .type = InstructionType::ADC, .src = srcOp, .dst = Operand::A, .cycles = cycles, .bytes = 1, };
	case 0b010:
		return Instruction{ .type = InstructionType::SUB, .src = srcOp, .dst = Operand::A, .cycles = cycles, .bytes = 1, };
	case 0b011:
		return Instruction{ .type = InstructionType::SBC, .src = srcOp, .dst = Operand::A, .cycles = cycles, .bytes = 1, };
	case 0b100:
		return Instruction{ .type = InstructionType::AND, .src = srcOp, .dst = Operand::A, .cycles = cycles, .bytes = 1, };
	case 0b101:
		return Instruction{ .type = InstructionType::XOR, .src = srcOp, .dst = Operand::A, .cycles = cycles, .bytes = 1, };
	case 0b110:
		return Instruction{ .type = InstructionType::OR, .src = srcOp, .dst = Operand::A, .cycles = cycles, .bytes = 1, };
	case 0b111:
		return Instruction{ .type = InstructionType::CP, .src = srcOp, .dst = Operand::A, .cycles = cycles, .bytes = 1, };
	}
}

Instruction Decoder::decodeBlockPrefix(const uint8_t byte)
{
	uint8_t bit76 = getBits(byte, 6, 0b11);
	if (bit76 == 0b00)
	{
		uint8_t bit543 = getBits(byte, 3, 0b111);
		switch (bit543)
		{
		case 0b000: return Instruction{ .type = InstructionType::RLC, .src = Operand::None, .dst = byteToR8(getBits(byte, 0, 0b111)), .cycles = 2, .bytes = 2, };
		case 0b001: return Instruction{ .type = InstructionType::RRC, .src = Operand::None, .dst = byteToR8(getBits(byte, 0, 0b111)), .cycles = 2, .bytes = 2, };
		case 0b010: return Instruction{ .type = InstructionType::RL, .src = Operand::None, .dst = byteToR8(getBits(byte, 0, 0b111)), .cycles = 2, .bytes = 2, };
		case 0b011: return Instruction{ .type = InstructionType::RR, .src = Operand::None, .dst = byteToR8(getBits(byte, 0, 0b111)), .cycles = 2, .bytes = 2, };
		case 0b100: return Instruction{ .type = InstructionType::SLA, .src = Operand::None, .dst = byteToR8(getBits(byte, 0, 0b111)), .cycles = 2, .bytes = 2, };
		case 0b101: return Instruction{ .type = InstructionType::SRA, .src = Operand::None, .dst = byteToR8(getBits(byte, 0, 0b111)), .cycles = 2, .bytes = 2, };
		case 0b110: return Instruction{ .type = InstructionType::SWAP, .src = Operand::None, .dst = byteToR8(getBits(byte, 0, 0b111)), .cycles = 2, .bytes = 2, };
		case 0b111: return Instruction{ .type = InstructionType::SRL, .src = Operand::None, .dst = byteToR8(getBits(byte, 0, 0b111)), .cycles = 2, .bytes = 2, };
		}
	}
	else
	{
		switch (bit76)
		{
		case 0b01: return Instruction{ .type = InstructionType::BIT, .src = byteToR8(getBits(byte, 0, 0b111)), .dst = byteToIdx3(getBits(byte, 3, 0b111)), .cycles = 2, .bytes = 2, };
		case 0b10: return Instruction{ .type = InstructionType::RES, .src = byteToR8(getBits(byte, 0, 0b111)), .dst = byteToIdx3(getBits(byte, 3, 0b111)), .cycles = 2, .bytes = 2, };
		case 0b11: return Instruction{ .type = InstructionType::SET, .src = byteToR8(getBits(byte, 0, 0b111)), .dst = byteToIdx3(getBits(byte, 3, 0b111)), .cycles = 2, .bytes = 2, };
		}
	}
}

Instruction Decoder::decodeBlock3_000(const uint8_t byte)
{
	uint8_t bit5 = getBits(byte, 5, 0b1);
	if (bit5 == 0b0)
	{
		return Instruction{ .type = InstructionType::RET, .src = byteToCond(getBits(byte, 3, 0b11)), .dst = Operand::None, .cycles = 2, .bytes = 1, };
	}

	uint8_t bit43 = getBits(byte, 3, 0b11);
	switch (bit43)
	{
	case 0b00: return Instruction{ .type = InstructionType::LDH, .src = Operand::A, .dst = Operand::Imm8, .cycles = 3, .bytes = 2, };
	case 0b01: return Instruction{ .type = InstructionType::ADD, .src = Operand::Imm8, .dst = Operand::SP, .cycles = 4, .bytes = 2, };
	case 0b10: return Instruction{ .type = InstructionType::LDH, .src = Operand::Imm8, .dst = Operand::A, .cycles = 3, .bytes = 2, };
	case 0b11: return Instruction{ .type = InstructionType::LD, .src = Operand::Imm8, .dst = Operand::HL, .cycles = 3, .bytes = 2, };
	}
}

Instruction Decoder::decodeBlock3_001(const uint8_t byte)
{
	uint8_t bit3 = getBits(byte, 3, 0b1);
	if (bit3 == 0b0)
	{
		return Instruction{ .type = InstructionType::POP, .src = Operand::None, .dst = byteToR16Stk(getBits(byte, 4, 0b11)), .cycles = 3, .bytes = 1, };
	}

	uint8_t bit543 = getBits(byte, 3, 0b111);
	switch (bit543)
	{
	case 0b001: return Instruction{ .type = InstructionType::RET, .src = Operand::None, .dst = Operand::None, .cycles = 4, .bytes = 1, };
	case 0b011: return Instruction{ .type = InstructionType::RETI, .src = Operand::None, .dst = Operand::None, .cycles = 4, .bytes = 1, };
	case 0b101: return Instruction{ .type = InstructionType::JP, .src = Operand::HL, .dst = Operand::PC, .cycles = 1, .bytes = 1, };
	case 0b111: return Instruction{ .type = InstructionType::LD, .src = Operand::HL, .dst = Operand::SP, .cycles = 2, .bytes = 1, };
	}
}

Instruction Decoder::decodeBlock3_010(const uint8_t byte)
{
	uint8_t bit5 = getBits(byte, 5, 0b1);
	if (bit5 == 0b0)
	{
		return Instruction{ .type = InstructionType::JP, .src = byteToCond(getBits(byte, 3, 0b11)), .dst = Operand::Imm16, .cycles = 3, .bytes = 3, };
	}

	uint8_t bit43 = getBits(byte, 3, 0b11);
	switch (bit43)
	{
	case 0b00: return Instruction{ .type = InstructionType::LDH, .src = Operand::A, .dst = Operand::C, .cycles = 2, .bytes = 1, };
	case 0b01: return Instruction{ .type = InstructionType::LD, .src = Operand::A, .dst = Operand::Imm16Mem, .cycles = 4, .bytes = 3, };
	case 0b10: return Instruction{ .type = InstructionType::LDH, .src = Operand::C, .dst = Operand::A, .cycles = 2, .bytes = 1, };
	case 0b11: return Instruction{ .type = InstructionType::LD, .src = Operand::Imm16Mem, .dst = Operand::A, .cycles = 4, .bytes = 3, };
	}
}

Instruction Decoder::decodeBlock3_011(const uint8_t byte)
{
	uint8_t bit543 = getBits(byte, 3, 0b111);

	switch (bit543)
	{
	case 0b000: return Instruction{ .type = InstructionType::JP, .src = Operand::Imm16, .dst = Operand::PC, .cycles = 4, .bytes = 3, };
	case 0b001: return decodeBlockPrefix(mCpu.getNextByte());
	case 0b110: return Instruction{ .type = InstructionType::DI, .src = Operand::None, .dst = Operand::None, .cycles = 1, .bytes = 1, };
	case 0b111: return Instruction{ .type = InstructionType::EI, .src = Operand::None, .dst = Operand::None, .cycles = 1, .bytes = 1, };
	default: throw std::runtime_error("Invalid Opcode for Block 3");
	}
}

Instruction Decoder::decodeBlock3_100(const uint8_t byte)
{
	return Instruction{ .type = InstructionType::CALL, .src = byteToCond(getBits(byte, 3, 0b11)), .dst = Operand::Imm16, .cycles = 3, .bytes = 3, };
}

Instruction Decoder::decodeBlock3_101(const uint8_t byte)
{
	uint8_t bit3 = getBits(byte, 3, 0b1);

	if (bit3 == 0b1)
	{
		return Instruction{ .type = InstructionType::CALL, .src = Operand::None, .dst = Operand::Imm16, .cycles = 6, .bytes = 3, };
	}

	return Instruction{ .type = InstructionType::PUSH, .src = byteToR16Stk(getBits(byte, 4, 0b11)), .dst = Operand::None, .cycles = 4, .bytes = 1, };
}

Instruction Decoder::decodeBlock3_110(const uint8_t byte)
{
	uint8_t bit543 = getBits(byte, 3, 0b111);
	switch (bit543)
	{
	case 0b000:
		return Instruction{ .type = InstructionType::ADD, .src = Operand::Imm8, .dst = Operand::A, .cycles = 2, .bytes = 2, };
	case 0b001:
		return Instruction{ .type = InstructionType::ADC, .src = Operand::Imm8, .dst = Operand::A, .cycles = 2, .bytes = 2, };
	case 0b010:
		return Instruction{ .type = InstructionType::SUB, .src = Operand::Imm8, .dst = Operand::A, .cycles = 2, .bytes = 2, };
	case 0b011:
		return Instruction{ .type = InstructionType::SBC, .src = Operand::Imm8, .dst = Operand::A, .cycles = 2, .bytes = 2, };
	case 0b100:
		return Instruction{ .type = InstructionType::AND, .src = Operand::Imm8, .dst = Operand::A, .cycles = 2, .bytes = 2, };
	case 0b101:
		return Instruction{ .type = InstructionType::XOR, .src = Operand::Imm8, .dst = Operand::A, .cycles = 2, .bytes = 2, };
	case 0b110:
		return Instruction{ .type = InstructionType::OR, .src = Operand::Imm8, .dst = Operand::A, .cycles = 2, .bytes = 2, };
	case 0b111:
		return Instruction{ .type = InstructionType::CP, .src = Operand::Imm8, .dst = Operand::A, .cycles = 2, .bytes = 2, };
	}
}

Instruction Decoder::decodeBlock3_111(const uint8_t byte)
{
	return Instruction{ .type = InstructionType::RST, .src = Operand::None, .dst = byteToIdx3(getBits(byte, 3, 0b111)), .cycles = 4, .bytes = 1, };
}

Instruction Decoder::decodeBlock3(const uint8_t byte)
{
	// Block 3 is further seperated by the first 3 bits
	uint8_t tribble = byte & 0b111;

	switch (tribble)
	{
	case 0b000: return decodeBlock3_000(byte);
	case 0b001: return decodeBlock3_001(byte);
	case 0b010: return decodeBlock3_010(byte);
	case 0b011: return decodeBlock3_011(byte);
	case 0b100: return decodeBlock3_100(byte);
	case 0b101: return decodeBlock3_101(byte);
	case 0b110: return decodeBlock3_110(byte);
	case 0b111: return decodeBlock3_111(byte);
	}
}

Instruction Decoder::decode(const uint8_t byte)
{
	// info taken from https://gbdev.io/pandocs/CPU_Instruction_Set.html
	uint8_t opcode = getBits(byte, 6, 0b11);

	switch (opcode)
	{
	case 0:
		return decodeBlock0(byte);

	case 1:
		return decodeBlock1(byte);

	case 2:
		return decodeBlock2(byte);

	case 3:
		return decodeBlock3(byte);

	default:
		throw std::runtime_error("Invalid Opcode");
	}
}