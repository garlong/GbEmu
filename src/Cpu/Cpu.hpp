#pragma once
#include "Common.hpp"
#include "Decoder.hpp"
#include "Executor.hpp"
#include "../Memory/Bus.hpp"

class Cpu
{
public:
	Cpu(Bus& bus) : mBus{ bus }, mDecoder{ *this }, mExecutor{ *this } {}
	void tick();


	friend class Decoder;
	friend class Executor;
private:
	uint16_t AF{};
	uint16_t BC{};
	uint16_t DE{};
	uint16_t HL{};
	uint16_t SP{};
	uint16_t PC{0x100};

	Bus& mBus;
	Decoder mDecoder;
	Executor mExecutor;

	uint8_t getNextByte();
	void read(Register reg);
	void write(Register reg);
	Instruction decode(const uint8_t byte);
	void execute(const Instruction& instr);
};