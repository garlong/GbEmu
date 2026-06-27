#include "Cpu.hpp"

Instruction Cpu::decode(const uint8_t byte)
{
	// info taken from https://gbdev.io/pandocs/CPU_Instruction_Set.html
	uint8_t opcode = byte >> 6;

	switch (opcode)
	{
	case 0:
		return decodeBlock0(byte);
		break;

	case 1:
		break;

	case 2:
		break;

	case 3:
		break;

	default:
		break;
	}
}

Instruction decodeBlock0_000(const uint8_t byte)
{
	uint8_t bit5 = (byte >> 5) & 0b1;
	uint8_t bit43 = (byte >> 3) & 0b11;
	if (bit5 == 0b0)
	{
		switch (bit43)
		{
		case 0b00:
			// nop
			break;

		case 0b10:
			// stop
			break;

		case 0b11:
			// jr cond, imm8
			break;

		default:
			// invalid
			break;
		}
	}
	else
	{
		// jr cond, imm8

	}
}

Instruction decodeBlock0_001(const uint8_t byte)
{
	uint8_t bit3 = (byte >> 3) & 0b1;
	if (bit3 == 0b0)
	{
		// ld r16, imm16
	}
	else
	{
		// add hl, r16
	}
}

Instruction decodeBlock0_010(const uint8_t byte)
{
	uint8_t bit3 = (byte >> 3) & 0b1;
	if (bit3 == 0b0)
	{
		// ld [r16mem], a
	}
	else
	{
		// ld a, [r16mem]
	}
}

Instruction decodeBlock0_011(const uint8_t byte)
{
}

Instruction decodeBlock0_100(const uint8_t byte)
{
}

Instruction decodeBlock0_101(const uint8_t byte)
{
}

Instruction decodeBlock0_110(const uint8_t byte)
{
}

Instruction decodeBlock0_111(const uint8_t byte)
{
}

Instruction decodeBlock0(const uint8_t byte)
{
	// Block 0 is further seperated by the first 3 bits
	uint8_t lowNibble = byte & 0x0F;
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