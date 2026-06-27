#pragma once

#include <stdint.h>
#include <stdlib.h>
#include <time.h>

void init_random() {
	srand(time(NULL));
}

uint8_t get_random_uint8() {
	return rand() % 256;
}

uint8_t wait_until_key_press() {
	return 0;
}
