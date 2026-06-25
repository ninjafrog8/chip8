#include <SDL.h>
#include <stdio.h>

int main(int argc, char *argv[]) {
	SDL_Window *window;
	SDL_Renderer *renderer;

	if (SDL_Init(SDL_INIT_VIDEO) < 0) {
		printf("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
		return 1;
	}

	window = SDL_CreateWindow(
	    "Chip-8 Emulator Test",  // Window title
	    SDL_WINDOWPOS_UNDEFINED, // X position
	    SDL_WINDOWPOS_UNDEFINED, // Y position
	    640,                     // Width (e.g., 64 * 10)
	    320,                     // Height (e.g., 32 * 10)
	    SDL_WINDOW_SHOWN         // Flags
	);
	if (window == NULL) {
		printf("Window could not be created! SDL_Error: %s\n", SDL_GetError());
		SDL_Quit();
		return 1;
	}

	// Create renderer
	renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
	if (renderer == NULL) {
		printf("Renderer could not be created! SDL_Error: %s\n", SDL_GetError());
		SDL_DestroyWindow(window);
		SDL_Quit();
		return 1;
	}

	// Main loop flag
	int quit = 0;
	// Event handler
	SDL_Event e;

	// Game loop
	while (!quit) {
		// Handle events on queue
		while (SDL_PollEvent(&e) != 0) {
			// User requests quit
			if (e.type == SDL_QUIT) {
				quit = 1;
			}
			// Add more event handling here for keyboard input later
		}

		// Clear screen
		SDL_SetRenderDrawColor(renderer, 0x00, 0x00, 0x00, 0xFF); // Black
		SDL_RenderClear(renderer);

		// Draw a white rectangle
		SDL_Rect fillRect = {100, 100, 100, 100};
		SDL_SetRenderDrawColor(renderer, 0xFF, 0xFF, 0xFF, 0xFF); // White
		SDL_RenderFillRect(renderer, &fillRect);

		// Update screen
		SDL_RenderPresent(renderer);
	}

	// Clean up
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);
	SDL_Quit();

	return 0;
}
