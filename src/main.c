#include "./device.h"
#include "./state.h"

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
	}

	quit_device(&device);

	return 0;
}
