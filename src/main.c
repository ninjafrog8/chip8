#include "./device.h"
#include "./state.h"
#include "instruction_set.h"

int main(int argc, char *argv[]) {
	State state = {0};
	Device device = {0};

	// read_file(&state.memory[PROGRAM_START], "test_file.txt");
	read_file(&state.memory[0], "src/hex_digits.bytes");

	LD_immediate(&state, 0xC, 0x3F);
	LD_immediate(&state, 0xD, 0x0);
	LD_I(&state, 0x0A00);

	LD_immediate(&state, 0x0, 0b10010000);
	LD_immediate(&state, 0x1, 0b10010000);
	LD_immediate(&state, 0x2, 0b11110000);
	LD_immediate(&state, 0x3, 0b10010000);
	LD_immediate(&state, 0x4, 0b10010000);

	LD_I_Vx(&state, 0x4);
	DRW(&state, 0xC, 0xD, 5);

	LD_immediate(&state, 0xC, 0x0F);
	LD_immediate(&state, 0xD, 0x0);

	LD_F_Vx(&state, 0xF);
	DRW(&state, 0xC, 0xD, 5);

	int outcome = init(&device);
	if (outcome) {
		return outcome;
	}

	outcome = 0;
	while (!outcome) {
		outcome = check_aborted(&device);
		draw(&device, state.display);
		// todo input, time, etc

		// run_instruction(&state);
	}

	quit_device(&device);

	return 0;
}
