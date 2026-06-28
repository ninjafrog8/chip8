#pragma once

#include <stdint.h>

// refer to https://github.com/trapexit/chip-8_documentation/blob/master/Misc/Cowgod's%20CHIP-8%20Technical%20Reference.pdf
#define MEMORY_SIZE 4096
#define PROGRAM_START 512

#define DISPLAY_HEIGHT 32
#define DISPLAY_WIDTH 64

typedef struct {
	uint8_t memory[MEMORY_SIZE];
	// f should also not be used by programs
	uint8_t registers[16];
	uint16_t I_register;
	// decrement at 60hz
	uint8_t delay;
	uint8_t sound;
	uint16_t _program_counter;
	uint8_t _stack_pointer;
	uint16_t _stack[16];
	uint16_t input;
	uint16_t last_input;

	// row first format
	uint64_t display[DISPLAY_HEIGHT];
} State;

void CLS(State *state);
void RET(State *state);
void JP(State *state, uint16_t addr);
void CALL(State *state, uint16_t addr);
void SE_immediate(State *state, uint8_t Vx, uint8_t kk);
void SNE_immediate(State *state, uint8_t Vx, uint8_t kk);
void SE_direct(State *state, uint8_t Vx, uint8_t Vy);
void LD_immediate(State *state, uint8_t Vx, uint8_t byte);
void ADD(State *state, uint8_t Vx, uint8_t byte);
void LD_direct(State *state, uint8_t Vx, uint8_t Vy);
void OR_direct(State *state, uint8_t Vx, uint8_t Vy);
void AND_direct(State *state, uint8_t Vx, uint8_t Vy);
void XOR_direct(State *state, uint8_t Vx, uint8_t Vy);
void ADD_direct(State *state, uint8_t Vx, uint8_t Vy);
void SUB_direct(State *state, uint8_t Vx, uint8_t Vy);
void SHR(State *state, uint8_t Vx);
void SUBN(State *state, uint8_t Vx, uint8_t Vy);
void SHL(State *state, uint8_t Vx);
void SNE_direct(State *state, uint8_t Vx, uint8_t Vy);
void LD_I(State *state, uint16_t addr);
void JP_V0(State *state, uint16_t nnn);
void RND(State *state, uint8_t Vx, uint8_t mask);
void DRW(State *state, uint8_t Vx, uint8_t Vy, uint8_t n);
void SKP(State *state, uint8_t key_number);
void SKNP(State *state, uint8_t key_number);
void LD_Vx_DT(State *state, uint8_t Vx);
void LD_K(State *state, uint8_t Vx);
void LD_DT_Vx(State *state, uint8_t Vx);
void LD_ST_Vx(State *state, uint8_t Vx);
void ADD_I_Vx(State *state, uint8_t Vx);
void LD_F_Vx(State *state, uint8_t hex_digit);
void LD_B_Vx(State *state, uint8_t Vx);
void LD_I_Vx(State *state, uint8_t Vx);
void LD_Vx_I(State *state, uint8_t Vx);
