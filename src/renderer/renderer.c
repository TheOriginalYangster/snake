#include "renderer.h"
#include "../snake-structure/snake-data-structure.h"
#include <assert.h>
#include <math.h>

int tick = 0;
int initialized = 0;

/**
 * Given a 2D pixel location and color, modify the correct index in
 * the 1D pixel array.
 */
void draw_pixel(int x, int y, uint32_t color, uint32_t *pixels) {
    // Make sure we're on the screen
    assert(x >= 0 && x < SCREEN_WIDTH);
    assert(y >= 0 && y < SCREEN_HEIGHT);

    // [width * y] + x
    int pixel_index = (SCREEN_WIDTH * y) + x;
    pixels[pixel_index] = color;
}

/**
 * Draws a 11x11px white square based off of an 16x16 grid
 * 
 * @param x value 0-15 representing column
 * @param y value 0-15 representing row
 * @param pixels pointer to array of pixels
 */
void draw_game_square(int x, int y, uint32_t *pixels) {

    int x0 = x * 11; // MAGIC NUMBER - calculated by SCREEN_WIDGH / GRID_SIZE.
    int y0 = y * 11;

    for (int j = 0; j < 11; j ++) {
        for (int i = 0; i < 11; i ++) {
            draw_pixel(x0 + i, y0 + j, WHITE, pixels);
        }
    }

}

/**
 * Draws a white circle based off of an 16x16 grid
 * 
 * @param x value 0-15 representing column
 * @param y value 0-15 representing row
 * @param pixels pointer to array of pixels
 */
void draw_game_circle(int x, int y, uint32_t *pixels) {
    // Let's just make it a 9px diameter circle
    // x^2 + y^2 = r^2

    // Start by finding the center
    // Top left = (22 * x), (22 * y).  Just add 11 to both?
    int x_center = (11 * x) + 5;
    int y_center = (11 * y) + 5;

    // Iterate over every row.
    for (int y = -4; y <= 4; y ++) {
        // x^2 = y^2 - r^2 -> x = sqrt(r^2 - y^2)
        int x = sqrt(16 - (y * y));
        for (int j = -x; j <= x; j ++) {
            draw_pixel(x_center + j, y_center + y, WHITE, pixels);
        }
    }
}

void update_game_display(uint32_t *pixels) {

    // First, clear the old image.
    for (int i = 0; i < (SCREEN_HEIGHT * SCREEN_WIDTH); i ++) {
        pixels[i] = BLACK;
    }

    
    // TODO - Delegate tick ownership to game-loop?
    tick ++;
}
