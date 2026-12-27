#pragma once
#include <stdbool.h>

/** Number of cells along each side of the square grid. */
#define GRID_SIZE 16

// The snake has a fixed size: the most cells it could ever cover, which is the whole grid.
// There's only one per game, so it's fine.

/** A grid cell. (0, 0) is the top-left, and y grows downward. */
typedef struct {
    int x;
    int y;
} Point;

/**
 * The snake's body, stored as a ring buffer.
 *
 * The body is the `size` points ending at `head`, going backwards and wrapping
 * from index 0 to the last index. Other slots hold old or unused data, so don't read them.
 */
typedef struct {
    int head;     
    int size;         
    Point points[GRID_SIZE * GRID_SIZE]; 
} Snake;

/**
 * Create a snake one cell long, near the middle of the grid.
 *
 * @return The new snake, by value (the caller gets its own copy).
 */
Snake create_snake(void);

/**
 * Move the snake one cell, wrapping around the edges of the grid.
 *
 * Doesn't check whether the snake hits itself or fills the grid.
 *
 * @param snake    The snake to change in place. Must not be NULL.
 * @param moveType 0 = up, 1 = down, 2 = left, 3 = right. For any other value,
 *                 the new head lands on the same cell as the old one.
 * @param grew     true to keep the tail, making the snake one cell longer.
 */
void move_snake(Snake *snake, int moveType, bool grew);
