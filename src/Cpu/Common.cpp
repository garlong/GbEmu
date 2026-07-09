#include "Common.hpp"

bool operandIsR8(const Operand& op)
{
    switch (op)
    {
    case Operand::A: return true;
    case Operand::B: return true;
    case Operand::C: return true;
    case Operand::D: return true;
    case Operand::E: return true;
    case Operand::H: return true;
    case Operand::L: return true;
    case Operand::HLMem: return true;
    default: return false;
    }
}

bool operandIsR16Stk(const Operand& op)
{
    switch (op)
    {
    case Operand::BCStk: return true;
    case Operand::DEStk: return true;
    case Operand::HLStk: return true;
    case Operand::AFStk: return true;
    default: return false;
    }
}

bool operandIsR16Mem(const Operand& op)
{
    switch (op)
    {
    case Operand::BCMem: return true;
    case Operand::DEMem: return true;
    case Operand::HLPlus: return true;
    case Operand::HLMinus: return true;
    default: return false;
    }
}

bool operandIsR16(const Operand& op)
{
    switch (op)
    {
    case Operand::BC: return true;
    case Operand::DE: return true;
    case Operand::HL: return true;
    case Operand::SP: return true;
    default: return false;
    }
}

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
    case 6: return Operand::HLMem;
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
    case 0: return Operand::BCStk;
    case 1: return Operand::DEStk;
    case 2: return Operand::HLStk;
    case 3: return Operand::AFStk;
    default: return Operand::None;
    }
}

Operand byteToR16Mem(const uint8_t byte)
{
    switch (byte)
    {
    case 0: return Operand::BCMem;
    case 1: return Operand::DEMem;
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

uint8_t Idx3ToBit(const Operand Idx)
{
    switch (Idx)
    {
    case Operand::Idx0: return 0b000;
    case Operand::Idx1: return 0b001;
    case Operand::Idx2: return 0b010;
    case Operand::Idx3: return 0b011;
    case Operand::Idx4: return 0b100;
    case Operand::Idx5: return 0b101;
    case Operand::Idx6: return 0b110;
    case Operand::Idx7: return 0b111;
    }

    throw std::runtime_error("Wrong Idx inputted into Idx3ToBit");
}