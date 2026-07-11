#pragma once
#include "Common.hpp"
#include "Decoder.hpp"
#include "Executor.hpp"
#include "../Memory/Bus.hpp"
#include <variant>

class Cpu
{
friend class Decoder;
friend class Executor;
public:
	Cpu(Bus& bus) : mBus{ bus }, mDecoder{ *this }, mExecutor{ *this } {}
	void tick();
private:
	uint16_t AF{ 0x01B0 };
	uint16_t BC{ 0x0013 };
	uint16_t DE{ 0x00D8 };
	uint16_t HL{ 0x014D };
	uint16_t SP{ 0xFFFE };
	uint16_t PC{ 0x0100 };
	bool IME{ false };
	bool turnOnIME{ false };
	bool isHalted{ false };

	uint8_t& getSmallRegister(std::variant<SmallRegister, Operand> reg);
	uint16_t& getBigRegister(std::variant<BigRegister, Operand> reg);
	bool checkCond(std::variant<FlagCond, Operand> cond);
	void setFlag(FlagCond flag, bool value);
	void saveReturnAdddress();

	Bus& mBus;
	Decoder mDecoder;
	Executor mExecutor;
	
	uint8_t getNextByte();
	Instruction decode(const uint8_t byte);
	int execute(const Instruction& instr);
	void handleInterrupts();

	uint8_t getImm8();
	uint16_t getImm16();
};