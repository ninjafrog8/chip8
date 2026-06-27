#include "./device.h"
#include "./state.h"
#include "instruction_set.h"

int main(int argc, char *argv[]) {
	State state = {0};
	Device device = {0};

	read_instructions(&state.memory[PROGRAM_START], "test_file.txt");

	int outcome = init(&device);
	if (outcome) {
		return outcome;
	}

	outcome = 0;
	while (!outcome) {
		outcome = check_aborted(&device);
		draw(&device, state.display);
		// todo input, etc

		run_instruction(&state);
	}

	quit_device(&device);

	return 0;
}
