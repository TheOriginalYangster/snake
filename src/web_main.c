#include <emscripten.h>
#include <stdlib.h>
#include <time.h>
#include "game.h"
#include "pretty.h"

// The browser version of mac_main.m. docs/index.html calls these functions.
// EMSCRIPTEN_KEEPALIVE exports a function to JS, with a _ added to its name.

static uint32_t pixels[SCREEN_WIDTH * SCREEN_HEIGHT];
static Snake snake;

/** 0 = retro, 1 = pretty */
static int graphics_mode = 0;

/** Set up a game. Returns the address of the pixels, so JS can read them. */
EMSCRIPTEN_KEEPALIVE
uint32_t *web_start(void) {
    srand((unsigned)time(NULL));
    snake = create_snake();
    return pixels;
}

/** Pick the graphics: 0 = retro, 1 = pretty. Shows up on the next tick. */
EMSCRIPTEN_KEEPALIVE
void web_set_mode(int mode) {
    graphics_mode = mode;
}

/** Run one tick. Returns how many milliseconds to wait before the next one. */
EMSCRIPTEN_KEEPALIVE
int web_tick(int direction) {
    update_game_display(pixels, &snake, direction);
    if (graphics_mode == 1) {
        pretty_draw(pixels, &snake, direction); // Draws over the retro picture
    }
    double seconds = game_state == 0 ? TICK_SECONDS : END_SCREEN_TICK_SECONDS;
    return (int)(seconds * 1000);
}
