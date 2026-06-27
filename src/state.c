#include "./state.h"
#include "masks.h"
#include <stdint.h>
#include <stdlib.h>
#include <time.h>

// clear screen
void CLS(State *state) {
	for (int i = 0; i < DISPLAY_HEIGHT; i++) {
		state->display[i] = 0;
	}
}

// return from function
void RET(State *state) {
	state->_program_counter = state->_stack[state->_stack_pointer];
	state->_stack_pointer--;
}

// jump to instruction
void JP(State *state, uint16_t addr) {
	state->_program_counter = addr;
}

void CALL(State *state, uint16_t addr) {
	state->_stack[++state->_stack_pointer] = state->_program_counter;
	state->_program_counter = addr;
}

void SE_immediate(State *state, uint8_t Vx, uint8_t kk) {
	if (state->registers[Vx] == kk) {
		state->_program_counter += 2;
	}
}

void SNE_immediate(State *state, uint8_t Vx, uint8_t kk) {
	if (state->registers[Vx] != kk) {
		state->_program_counter += 2;
	}
}

void SE_direct(State *state, uint8_t Vx, uint8_t Vy) {
	if (state->registers[Vx] == state->registers[Vy]) {
		state->_program_counter += 2;
	}
}

void LD_immediate(State *state, uint8_t Vx, uint8_t byte) {
	state->registers[Vx] = byte;
}

void ADD(State *state, uint8_t Vx, uint8_t byte) {
	uint8_t result = state->registers[Vx] + byte;
	state->registers[Vx] = result;
}

void LD_direct(State *state, uint8_t Vx, uint8_t Vy) {
	state->registers[Vx] = state->registers[Vy];
}

void OR_direct(State *state, uint8_t Vx, uint8_t Vy) {
	state->registers[Vx] = state->registers[Vx] | state->registers[Vy];
}

void AND_direct(State *state, uint8_t Vx, uint8_t Vy) {
	state->registers[Vx] = state->registers[Vx] & state->registers[Vy];
}

void XOR_direct(State *state, uint8_t Vx, uint8_t Vy) {
	state->registers[Vx] = state->registers[Vx] ^ state->registers[Vy];
}

void ADD_direct(State *state, uint8_t Vx, uint8_t Vy) {
	uint16_t sum = state->registers[Vx] + state->registers[Vy];
	if (sum > 0xFF) {
		state->registers[0xF] = 1;
	} else {
		state->registers[0xF] = 0;
	}
	state->registers[Vx] = XXnn(sum);
}

void SUB_direct(State *state, uint8_t Vx, uint8_t Vy) {
	if (state->registers[Vx] > state->registers[Vy]) {
		state->registers[0xF] = 1;
	} else {
		state->registers[0xF] = 0;
	}
	uint8_t sub = state->registers[Vx] - state->registers[Vy];
	state->registers[Vx] = sub;
}

void SHR(State *state, uint8_t Vx) {
	if ((state->registers[Vx] & 0b1) == 0b1) {
		state->registers[0xF] = 1;
	} else {
		state->registers[0xF] = 0;
	}
	state->registers[Vx] = state->registers[Vx] >> 1;
}

void SUBN(State *state, uint8_t Vx, uint8_t Vy) {
	if (state->registers[Vy] > state->registers[Vx]) {
		state->registers[0xF] = 1;
	} else {
		state->registers[0xF] = 0;
	}
	uint8_t sub = state->registers[Vy] - state->registers[Vx];
	state->registers[Vx] = sub;
}

void SHL(State *state, uint8_t Vx) {
	if ((state->registers[Vx] >> 7) == 0b1) {
		state->registers[0xF] = 1;
	} else {
		state->registers[0xF] = 0;
	}
	state->registers[Vx] = state->registers[Vx] << 1;
}

void SNE_direct(State *state, uint8_t Vx, uint8_t Vy) {
	if (state->registers[Vx] != state->registers[Vy]) {
		state->_program_counter += 2;
	}
}

void LD_I(State *state, uint16_t addr) {
	state->I_register = addr;
}

void JP_V0(State *state, uint16_t nnn) {
	state->_program_counter = state->registers[0x0] + nnn;
}

void init_random() {
	srand(time(NULL));
}

void RND(State *state, uint8_t Vx, uint8_t mask) {
	uint8_t r = rand();
}
