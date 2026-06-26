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
		break;
	case 0x4:
		break;
	case 0x5:
		break;
	case 0x6:
		break;
	case 0x7:
		break;
	case 0x8:
		break;
	case 0x9:
		break;
	case 0xA:
		break;
	case 0xB:
		break;
	case 0xC:
		break;
	case 0xD:
		break;
	case 0xE:
		break;
	case 0xF:
		break;
	default:
		printf("Unknown opcode: 0x%02X\n", opcode);
	}
}
