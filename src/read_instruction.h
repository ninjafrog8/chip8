#pragma once

#include <stdint.h>
#include <stdio.h>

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
