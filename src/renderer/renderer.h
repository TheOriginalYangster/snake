#pragma once
#include <stdint.h>

#define SCREEN_WIDTH 176
#define SCREEN_HEIGHT 176
#define TICK_SECONDS 0.6

#define WHITE 0xFFFFFF
#define BLACK 0x000000

void update_game_display(uint32_t *pixels);
