#include "./state.h"
#include "./device.h"
#include "masks.h"
#include <stdint.h>
#include <sys/stat.h>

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
	state->registers[Vx] = (uint8_t)sum;
	if (sum > 0xFF) {
		state->registers[0xF] = 1;
	} else {
		state->registers[0xF] = 0;
	}
}

void SUB_direct(State *state, uint8_t Vx, uint8_t Vy) {
	uint8_t flag;
	if (state->registers[Vx] > state->registers[Vy]) {
		flag = 1;
	} else {
		flag = 0;
	}
	state->registers[Vx] = state->registers[Vx] - state->registers[Vy];
	state->registers[0xF] = flag;
}

void SHR(State *state, uint8_t Vx) {
	uint8_t flag;
	if ((state->registers[Vx] & 0b1) == 0b1) {
		flag = 1;
	} else {
		flag = 0;
	}
	state->registers[Vx] = state->registers[Vx] >> 1;
	state->registers[0xF] = flag;
}

void SUBN(State *state, uint8_t Vx, uint8_t Vy) {
	uint8_t flag;
	if (state->registers[Vy] > state->registers[Vx]) {
		flag = 1;
	} else {
		flag = 0;
	}
	state->registers[Vx] = state->registers[Vy] - state->registers[Vx];
	state->registers[0xF] = flag;
}

void SHL(State *state, uint8_t Vx) {
	uint8_t flag;
	if ((state->registers[Vx] >> 7) == 0b1) {
		flag = 1;
	} else {
		flag = 0;
	}
	state->registers[Vx] = state->registers[Vx] << 1;
	state->registers[0xF] = flag;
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

void RND(State *state, uint8_t Vx, uint8_t mask) {
	uint8_t r = get_random_uint8();
	state->registers[Vx] = r & mask;
}

void DRW(State *state, uint8_t Vx, uint8_t Vy, uint8_t n) {
	uint8_t x = state->registers[Vx];
	uint8_t y = state->registers[Vy];
	state->registers[0xF] = 0;
	for (int i = 0; i < n; i++) {
		uint8_t data = state->memory[state->I_register + i];

		uint8_t row = (y + i) % DISPLAY_HEIGHT;
		// deals with overflow (wrap) and the fact width is 8
		uint64_t sprite = 0;

		if (56 - x >= 0) {
			sprite |= ((uint64_t)data << (56 - x));
		}
		if (56 - x < 0) {
			sprite |= ((uint64_t)data >> (x - 56));
		}
		if (120 - x < 64) {
			sprite |= ((uint64_t)data << (120 - x));
		}

		// check if any pixels were erased (if XOR 1 and 1 = 0 to erase a pixel, must check for 1 & 1 is 1 anywhere)
		if ((state->display[row] & sprite) != 0) {
			state->registers[0xF] = 1;
		}
		state->display[row] ^= sprite;
	}
}

void SKP(State *state, uint8_t Vx) {
	uint8_t key_number = state->registers[Vx];
	int pressed = (state->input & (0b1 << key_number)) >> key_number;
	if (pressed) {
		state->_program_counter += 2;
	}
}

void SKNP(State *state, uint8_t Vx) {
	uint8_t key_number = state->registers[Vx];
	int pressed = (state->input & (0b1 << key_number)) >> key_number;
	if (!pressed) {
		state->_program_counter += 2;
	}
}

void LD_Vx_DT(State *state, uint8_t Vx) {
	state->registers[Vx] = state->delay;
}

// wait until input
void LD_K(State *state, uint8_t Vx) {
	uint16_t current = state->input;
	uint16_t last = state->last_input;

	uint16_t rising_edges = ~last & current;
	if (rising_edges == 0) {
		state->_program_counter -= 2;
	} else {
		for (int x = 0; x < 16; x++) {
			if (((rising_edges >> x) & 0b1) == 1) {
				state->registers[Vx] = (uint8_t)x;
				return;
			}
		}
	}
}

void LD_DT_Vx(State *state, uint8_t Vx) {
	state->delay = state->registers[Vx];
}

void LD_ST_Vx(State *state, uint8_t Vx) {
	state->sound = state->registers[Vx];
}

void ADD_I_Vx(State *state, uint8_t Vx) {
	state->I_register += state->registers[Vx];
}

void LD_F_Vx(State *state, uint8_t Vx) {
	state->I_register = state->registers[Vx] * 5;
}

// BCD (hundreds, decimals, digits) representation of Vx
void LD_B_Vx(State *state, uint8_t Vx) {
	uint8_t num = state->registers[Vx];
	uint16_t location = state->I_register;
	uint8_t d = num % 10;
	uint8_t t = (num / 10) % 10;
	uint8_t h = (num / 100) % 10;

	state->memory[location] = h;
	state->memory[location + 1] = t;
	state->memory[location + 2] = d;
}

void LD_I_Vx(State *state, uint8_t Vx) {

	for (int i = 0; i <= Vx; i++) {
		state->memory[state->I_register + i] = state->registers[i];
	}
}

void LD_Vx_I(State *state, uint8_t Vx) {

	for (int i = 0; i <= Vx; i++) {
		state->registers[i] = state->memory[state->I_register + i];
	}
}
