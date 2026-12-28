#pragma once
#include <stdint.h>

// Animated full-screen pictures for the end of the game.
// Pass a frame number that goes up by one per call, at about 30 calls a second.

void draw_win_screen(int frame, uint32_t *pixels);
void draw_lose_screen(int frame, uint32_t *pixels);
