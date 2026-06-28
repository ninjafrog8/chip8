#pragma once

#include "./masks.h"
#include "./state.h"
#include <stdint.h>
#include <stdio.h>

// -1 = nonexistent instruction, 1 = error executing instruction
static inline int execute_instruction(State *state, uint16_t instruction) {
	uint8_t opcode = nXXX(instruction);

	switch (opcode) {
	case 0x0:
		if (XXnX(instruction) == 0xE) {
			if (XXXn(instruction)) {
				CLS(state);
				return 0;
			} else {
				RET(state);
			}
		}
		return -1;
	case 0x1:
		JP(state, Xnnn(instruction));
		return 0;
	case 0x2:
		CALL(state, Xnnn(instruction));
		return 0;
	case 0x3:
		SE_immediate(state, XnXX(instruction), XXnn(instruction));
		return 0;
	case 0x4:
		SE_immediate(state, XnXX(instruction), XXnn(instruction));
		return 0;
	case 0x5:
		// todo assert
		SE_direct(state, XnXX(instruction), XXnX(instruction));
		return 0;
	case 0x6:
		LD_immediate(state, XnXX(instruction), XXnn(instruction));
		return 0;
	case 0x7:
		ADD(state, XnXX(instruction), XXnn(instruction));
		return 0;
	case 0x8: {
		uint8_t final = XXXn(instruction);
		uint8_t x = XnXX(instruction);
		uint8_t y = XXnX(instruction);
		switch (final) {
		case 0x0:
			LD_direct(state, x, y);
			return 0;
		case 0x1:
			OR_direct(state, x, y);
			return 0;
		case 0x2:
			AND_direct(state, x, y);
			return 0;
		case 0x3:
			XOR_direct(state, x, y);
			return 0;
		case 0x4:
			ADD_direct(state, x, y);
			return 0;
		case 0x5:
			SUB_direct(state, x, y);
			return 0;
		case 0x6:
			SHR(state, x);
			return 0;
		case 0x7:
			SUBN(state, x, y);
			return 0;
		case 0xE:
			SHL(state, x);
			return 0;
		default:
			return -1;
		}
	}

	case 0x9: {
		// todo assert
		uint8_t x = XnXX(instruction);
		uint8_t y = XXnX(instruction);
		SNE_direct(state, x, y);
		return 0;
	}
	case 0xA:
		LD_I(state, Xnnn(instruction));
		return 0;
	case 0xB:
		JP_V0(state, Xnnn(instruction));
		return 0;
	case 0xC:
		RND(state, XnXX(instruction), XXnn(instruction));
		return 0;
	case 0xD:
		DRW(state, XnXX(instruction), XXnX(instruction), XXXn(instruction));
		return 0;
	case 0xE: {
		uint8_t end = XXnn(instruction);
		uint8_t key = XnXX(instruction);
		switch (end) {
		case 0x9E:
			SKP(state, key);
			return 0;
		case 0xA1:
			SKNP(state, key);
			return 0;
		default:
			return -1;
		}
	}
	case 0xF: {

		uint8_t final = XXnn(instruction);
		uint8_t x = XnXX(instruction);
		switch (final) {
		case 0x07:
			LD_Vx_DT(state, x);
			return 0;
		case 0x0A:
			LD_K(state, x);
			return 0;
		case 0x15:
			LD_DT_Vx(state, x);
			return 0;
		case 0x18:
			LD_ST_Vx(state, x);
			return 0;
		case 0x1E:
			ADD_I_Vx(state, x);
			return 0;
		case 0x29:
			LD_F_Vx(state, x);
			return 0;
		case 0x33:
			LD_B_Vx(state, x);
			return 0;
		case 0x55:
			LD_I_Vx(state, x);
			return 0;
		case 0x65:
			LD_Vx_I(state, x);
			return 0;
		default:
			return -1;
		}
	}
	default:
		printf("Unknown opcode: 0x%02X\n", opcode);
		return -1;
	}
	return 0;
}

static inline int run_instruction(State *state) {
	uint16_t instruction = state->memory[state->_program_counter++];
	return execute_instruction(state, instruction);
}
