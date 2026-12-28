#pragma once
#include <stdint.h>

#define SCREEN_WIDTH 176
#define SCREEN_HEIGHT 176
#define TICK_SECONDS 0.4
#define END_SCREEN_TICK_SECONDS (1.0 / 30) // Faster, so the animation is smooth

#define WHITE 0xFFFFFF
#define BLACK 0x000000

/** Number of cells along each side of the square grid. */
#define GRID_SIZE 16

// The snake has a fixed size: the most cells it could ever cover, which is the whole grid.
// There's only one per game, so it's fine.

/** A grid cell. (0, 0) is the top-left, and y grows downward. */
typedef struct {
    int x;
    int y;
} Cell;

/**
 * The snake's body, stored as a ring buffer.
 *
 * The body is the `size` points ending at `head`, going backwards and wrapping
 * from index 0 to the last index. Other slots hold old or unused data, so don't read them.
 */
typedef struct {
    int head;     
    int size;         
    Cell points[GRID_SIZE * GRID_SIZE]; 
} Snake;

/** 0 = running, 1 = won, 2 = lost. Defined in game.c. */
extern int game_state;

/** Where the food is. Defined in game.c. */
extern Cell food_position;

Snake create_snake(void);
void update_game_display(uint32_t *pixels, Snake *snake, int direction_input);
