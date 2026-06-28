#include "Common.hpp"

Operand byteToR8(const uint8_t byte)
{
    switch (byte)
    {
    case 0: return Operand::B;
    case 1: return Operand::C;
    case 2: return Operand::D;
    case 3: return Operand::E;
    case 4: return Operand::H;
    case 5: return Operand::L;
    case 6: return Operand::HL;
    case 7: return Operand::A;
    default: return Operand::None;
    }
}

Operand byteToR16(const uint8_t byte)
{
    switch (byte)
    {
    case 0: return Operand::BC;
    case 1: return Operand::DE;
    case 2: return Operand::HL;
    case 3: return Operand::SP;
    default: return Operand::None;
    }
}

Operand byteToR16Stk(const uint8_t byte)
{
    switch (byte)
    {
    case 0: return Operand::BC;
    case 1: return Operand::DE;
    case 2: return Operand::HL;
    case 3: return Operand::AF;
    default: return Operand::None;
    }
}

Operand byteToR16Mem(const uint8_t byte)
{
    switch (byte)
    {
    case 0: return Operand::BC;
    case 1: return Operand::DE;
    case 2: return Operand::HLPlus;
    case 3: return Operand::HLMinus;
    default: return Operand::None;
    }
}

Operand byteToCond(const uint8_t byte)
{
    switch (byte)
    {
    case 0: return Operand::NZ;
    case 1: return Operand::Z;
    case 2: return Operand::NC;
    case 3: return Operand::C;
    default: return Operand::None;
    }
}

Operand byteToIdx3(const uint8_t byte)
{
    switch (byte)
    {
    case 0b000: return Operand::Idx0;
    case 0b001: return Operand::Idx1;
    case 0b010: return Operand::Idx2;
    case 0b011: return Operand::Idx3;
    case 0b100: return Operand::Idx4;
    case 0b101: return Operand::Idx5;
    case 0b110: return Operand::Idx6;
    case 0b111: return Operand::Idx7;
    }
}