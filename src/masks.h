#pragma once

#include <stdint.h>

extern inline uint16_t Xnnn(uint16_t value) { return value & 0x0FFF; }
extern inline uint8_t nXXX(uint16_t value) { return (value & 0xF000) >> 12; }
extern inline uint8_t XnXX(uint16_t value) { return (value & 0x0F00) >> 8; }
extern inline uint8_t XXnX(uint16_t value) { return (value & 0x00F0) >> 4; }
extern inline uint8_t XXXn(uint16_t value) { return value & 0x000F; }
extern inline uint8_t XXnn(uint16_t value) { return value & 0x00FF; }
extern inline uint8_t XnnX(uint16_t value) { return (value & 0x0FF0) >> 4; }
extern inline uint8_t nnXX(uint16_t value) { return (value & 0xFF00) >> 8; }
