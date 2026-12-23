#pragma once

#include "SDL_events.h"
#include "SDL_keyboard.h"
#include "SDL_render.h"
#include "SDL_scancode.h"
#include <SDL.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
	SDL_Window *window;
	SDL_Renderer *renderer;
	SDL_AudioDeviceID audio;
} Device;

static inline void audio_callback(void *userdata, Uint8 *stream, int len) {
	static int phase = 0;

	const double SOUND_FREQUENCY = 500;

	int num_samples = len / sizeof(int16_t);

	int period = 44100 / SOUND_FREQUENCY;
	int half_wave = period / 2;

	for (int i = 0; i < num_samples; i++) {

		int16_t val = -3000;
		if (phase >= half_wave) {
			val = 3000;
		}
		stream[2 * i] = val & 0xFF;
		stream[2 * i + 1] = (val >> 8) & 0xFF;

		phase = (phase + 1) % period;
	}
}

static inline int init(Device *device) {
	srand(time(NULL));

	if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) < 0) {
		printf("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
		return 1;
	}

	device->window = SDL_CreateWindow(
	    "Window",
	    SDL_WINDOWPOS_UNDEFINED,
	    SDL_WINDOWPOS_UNDEFINED,
	    640,
	    320,
	    SDL_WINDOW_SHOWN);
	if (device->window == NULL) {
		printf("Window could not be created! SDL_Error: %s\n", SDL_GetError());
		SDL_Quit();
		return 1;
	}

	device->renderer = SDL_CreateRenderer(device->window, -1, SDL_RENDERER_ACCELERATED);
	if (device->renderer == NULL) {
		printf("Renderer could not be created! SDL_Error: %s\n", SDL_GetError());
		SDL_DestroyWindow(device->window);
		SDL_Quit();
		return 1;
	}

	SDL_AudioSpec want = {0};
	want.freq = 44100;
	want.format = AUDIO_S16SYS;
	want.channels = 1;
	want.samples = 512;
	want.callback = audio_callback;
	want.userdata = NULL;

	SDL_AudioDeviceID audio_device = SDL_OpenAudioDevice(NULL, 0, &want, NULL, 0);

	device->audio = audio_device;

	return 0;
}

static inline int process_events(Device *device) {
	SDL_Event e;

	while (SDL_PollEvent(&e) != 0) {
		if (e.type == SDL_QUIT) {
			return 1;
		}
	}

	return 0;
}

static inline uint16_t get_input() {
	const uint8_t *keyboard = SDL_GetKeyboardState(NULL);
	int keys[32] = {
	    SDL_SCANCODE_8, 0x1,
	    SDL_SCANCODE_9, 0x2,
	    SDL_SCANCODE_0, 0x3,
	    SDL_SCANCODE_I, 0x4,
	    SDL_SCANCODE_O, 0x5,
	    SDL_SCANCODE_P, 0x6,
	    SDL_SCANCODE_K, 0x7,
	    SDL_SCANCODE_L, 0x8,
	    SDL_SCANCODE_SEMICOLON, 0x9,
	    SDL_SCANCODE_M, 0xA,
	    SDL_SCANCODE_COMMA, 0x0,
	    SDL_SCANCODE_B, 0xB,
	    SDL_SCANCODE_MINUS, 0xC,
	    SDL_SCANCODE_LEFTBRACKET, 0xD,
	    SDL_SCANCODE_APOSTROPHE, 0xE,
	    SDL_SCANCODE_SLASH, 0xF};

	uint16_t out = 0;

	for (int i = 0; i < 32; i += 2) {
		SDL_Scancode key = (SDL_Scancode)keys[i];
		int hex = keys[i + 1];
		int pressed = keyboard[key];

		if (pressed) {
			uint16_t mask = (uint16_t)0b1 << hex;
			out |= mask;
		}
	}

	return out;
}

static inline void draw(Device *device, uint64_t *screen) {

	SDL_SetRenderDrawColor(device->renderer, 0x00, 0x00, 0x00, 0xFF); // Black
	SDL_RenderClear(device->renderer);
	SDL_SetRenderDrawColor(device->renderer, 0xFF, 0xFF, 0xFF, 0xFF); // White

	SDL_Rect rects[64 * 32];
	int count = 0;

	for (int y = 0; y < 32; y++) {
		uint64_t row = screen[y];

		for (int x = 0; x < 64; x++) {
			int val = (row >> (63 - x)) & 0b1;
			if (val) {
				SDL_Rect r = {x * 10, y * 10, 10, 10};
				rects[count++] = r;
			}
		}
	}

	SDL_RenderFillRects(device->renderer, &rects[0], count);

	SDL_RenderPresent(device->renderer);
}

static inline void quit_device(Device *device) {

	SDL_DestroyRenderer(device->renderer);
	SDL_DestroyWindow(device->window);
	SDL_Quit();
}

static inline uint8_t get_random_uint8() {
	return rand() % 256;
}

static inline void read_file(uint8_t *write, const char *file_name) {
	FILE *file;

	file = fopen(file_name, "rb");

	if (file == NULL) {
		printf("The file could not open\n");
		return;
	}

	uint8_t byte;
	while (fread(&byte, sizeof(byte), 1, file)) {
		*write = byte;
		// printf("%02X at %i\n", byte, (int)write);
		write++;
	}

	fclose(file);
}
