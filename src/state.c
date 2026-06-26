#include "./state.h"
#include <stdint.h>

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
