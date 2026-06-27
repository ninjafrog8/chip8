#pragma once

#include <SDL.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
	SDL_Window *window;
	SDL_Renderer *renderer;
} Device;

int init(Device *device) {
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

int check_aborted(Device *device) {
	SDL_Event e;

	while (SDL_PollEvent(&e) != 0) {
		if (e.type == SDL_QUIT) {
			return 1;
		}
	}

	return 0;
}

void draw(Device *device) {

	SDL_SetRenderDrawColor(device->renderer, 0x00, 0x00, 0x00, 0xFF); // Black
	SDL_RenderClear(device->renderer);

	// Draw a white rectangle
	SDL_Rect fillRect = {100, 100, 100, 100};
	SDL_SetRenderDrawColor(device->renderer, 0xFF, 0xFF, 0xFF, 0xFF); // White
	SDL_RenderFillRect(device->renderer, &fillRect);

	SDL_RenderPresent(device->renderer);
}

void quit_device(Device *device) {

	SDL_DestroyRenderer(device->renderer);
	SDL_DestroyWindow(device->window);
	SDL_Quit();
}

uint8_t get_random_uint8() {
	return rand() % 256;
}

uint8_t wait_until_key_press() {
	return 0;
}

void read_instructions(uint8_t *write, const char *file_name) {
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
