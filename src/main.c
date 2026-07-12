#include "./device.h"
#include "./state.h"
#include "SDL_timer.h"
#include "instruction_set.h"

int main(int argc, char *argv[]) {
	State state = {0};
	Device device = {0};

	// read_file(&state.memory[PROGRAM_START], "br8kout.ch8");
	read_file(&state.memory[PROGRAM_START], "Space Invaders [David Winter].ch8");
	state._program_counter = PROGRAM_START;
	read_file(&state.memory[0], "src/hex_digits.bytes");

	int outcome = init(&device);
	if (outcome) {
		return outcome;
	}

	outcome = 0;
	const uint64_t count_frequency = SDL_GetPerformanceFrequency();
	uint64_t last_counter = SDL_GetPerformanceCounter();
	uint64_t current_counter = SDL_GetPerformanceCounter();

	const double CHIP8_TIME_STEP = 1.0 / 500.0;
	const double DISPLAY_INPUT_TIMER_STEP = 1.0 / 60.0;
	double chip8_accum = 0.0;
	double etc_accum = 0.0;

	while (!outcome) {
		current_counter = SDL_GetPerformanceCounter();
		double delta_time = (double)(current_counter - last_counter) / (double)count_frequency;
		chip8_accum += delta_time;
		etc_accum += delta_time;

		draw(&device, state.display);
		outcome = process_events(&device);
		state.last_input = state.input;
		state.input = get_input();

		// todo input, time, sound, delay, etc
		while (etc_accum >= DISPLAY_INPUT_TIMER_STEP) {
			if (state.delay > 0) {
				state.delay--;
			}
			if (state.sound > 0) {
				state.sound--;
			}
			etc_accum -= DISPLAY_INPUT_TIMER_STEP;
		}
		while (chip8_accum >= CHIP8_TIME_STEP) {

			uint16_t instruction = ((uint16_t)state.memory[state._program_counter] << 8) | state.memory[state._program_counter + 1];
			state._program_counter += 2;
			execute_instruction(&state, instruction);

			chip8_accum -= CHIP8_TIME_STEP;
		}

		last_counter = current_counter;
	}

	quit_device(&device);

	return 0;
}
