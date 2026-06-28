#pragma once

#include "SDL_render.h"
#include <SDL.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
	SDL_Window *window;
	SDL_Renderer *renderer;
} Device;

static inline int init(Device *device) {
	srand(time(NULL));

	if (SDL_Init(SDL_INIT_VIDEO) < 0) {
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
	return 0;
}

static inline int check_aborted(Device *device) {
	SDL_Event e;

	while (SDL_PollEvent(&e) != 0) {
		if (e.type == SDL_QUIT) {
			return 1;
		}
	}

	return 0;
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

	SDL_RenderFillRects(device->renderer, &rects, count);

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

static inline uint8_t wait_until_key_press() {
	return 0;
}

static inline void read_instructions(uint8_t *write, const char *file_name) {
	FILE *file;

	file = fopen(file_name, "r");

	if (file == NULL) {
		printf("The file could not open\n");
		return;
	}

	uint16_t instruction;
	int i = 0;
	while (fread(&instruction, sizeof(instruction), 1, file)) {
		write[i] = instruction;
		i += 2;
	}

	fclose(file);
}
