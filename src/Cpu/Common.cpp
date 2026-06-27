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
