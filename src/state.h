#pragma once

#include <stdint.h>

// refer to https://github.com/trapexit/chip-8_documentation/blob/master/Misc/Cowgod's%20CHIP-8%20Technical%20Reference.pdf
#define MEMORY_SIZE 4096
#define PROGRAM_START 512

struct State {
	uint8_t memory[MEMORY_SIZE];
	// f should also not be used by programs
	uint8_t gp_registers[16];
	uint16_t I_register;
	// decrement at 60hz
	uint8_t delay;
	uint8_t sound;
	uint16_t _program_counter;
	uint8_t _stack_pointer;
	uint8_t _stack[16];
	uint16_t input;

	// row first format
	uint64_t display[32];
};

// consider creating a process function somewhere, with drop in get input or draw functions (important to minimise what is in main.c as it will be harder to switch out)
