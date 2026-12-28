#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include "game.h"
#include "screens.h"

/**
 * 0 = running, 1 = won, 2 = lost
 */
int game_state = 0;

int tick = 0;
int initialized = 0;

// ---- Snake ----

/**
 * Create a snake one cell long, near the middle of the grid.
 *
 * @return The new snake, by value (the caller gets its own copy).
 */
Snake create_snake(void) {
    Snake theSnake = {
        0, // Head starts a 0
        1, // Size starts at 1
        {
            {GRID_SIZE / 2, GRID_SIZE / 2} // Start around the middle
        }
    };

    return theSnake;
}

/**
 * Wrap a value into the range 0 to maxSize - 1.
 *
 * Adding maxSize first is needed because -1 % 8 is -1 in C, not 7.
 *
 * @param value   The value to wrap. Must be at least -maxSize.
 * @param maxSize Size of the range. Must be greater than 0.
 * @return The wrapped value. For example, warp(-1, 8) is 7 and warp(8, 8) is 0.
 */
static int warp(int value, int maxSize) {
    return (value + maxSize) % maxSize;
}

int prevMove = -1;

static Cell move_cell_position(Cell cell, int moveType) {
    // Calculate new head position
    if (moveType == 0) {
        cell.y -= 1;
    } else if (moveType == 1) {
        cell.y += 1;
    } else if (moveType == 2) {
        cell.x -= 1;
    } else if (moveType == 3) {
        cell.x +=1;
    }

    // Warp around edges if past bounds
    cell.y = warp(cell.y, GRID_SIZE);
    cell.x = warp(cell.x, GRID_SIZE);

    return cell;
}

/**
 * Checks if two cells are the same.
 * @returns 0 for ok, 1 for collisison.
 */
static int check_for_cell_collisison(Cell cell_1, Cell cell_2) {
    if (cell_1.x == cell_2.x && cell_1.y == cell_2.y) {
        return 1;
    }
    return 0;
}
/**
 * Add a new head one cell over, wrapping around the edges of the grid.
 *
 * This makes the snake one cell longer. Call remove_tail() afterwards to move
 * without growing.
 *
 * Doesn't check whether the snake hits itself or fills the grid.
 *
 * @param snake    The snake to change in place. Must not be NULL.
 * @param moveType 0 = up, 1 = down, 2 = left, 3 = right. For any other value,
 *                 the new head lands on the same cell as the old one.
 */
void add_head(Snake *snake, int moveType) {
    assert(game_state == 0);
    
    // Get old head's position
    Cell currentHead = snake->points[snake->head];
    int neckIndex = warp(snake->head - 1, GRID_SIZE * GRID_SIZE);
    Cell currentNeck = snake->points[neckIndex];

    Cell new_head = move_cell_position(currentHead, moveType);

    // Snake can't do a 180
    if (snake->size > 1) {
        assert(prevMove > -1);
        if (check_for_cell_collisison(currentNeck, new_head) == 1) {
            moveType = prevMove;
            new_head = move_cell_position(currentHead, moveType);
        }
    }

    // Check for collision.  Skip head + neck.
    for (int i = 2; i < snake->size; i ++) {
        Cell snake_body_part = snake->points[warp(snake->head - i, GRID_SIZE * GRID_SIZE)];
        if (check_for_cell_collisison(snake_body_part, new_head) == 1) {
            game_state = 2;
            return;
        }
    }

    prevMove = moveType;

    // Make new head
    snake->head += 1;
    snake->head = warp(snake->head, GRID_SIZE * GRID_SIZE);
    snake->points[snake->head] = new_head;
    snake->size += 1;
    // should check for win here...
}

/**
 * Drop the snake's last cell, making it one cell shorter.
 *
 * @param snake The snake to change in place. Must be longer than one cell.
 */
void remove_tail(Snake *snake) {
    assert(snake->size > 1);
    snake->size -= 1;
}

// ---- Drawing ----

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

/**
 * Draw a full-screen picture in white. The background flashes between the
 * given color and black, switching every tick.
 *
 * @param screen A picture from screens.h, such as WIN_SCREEN.
 * @param color  Background color to flash.
 * @param pixels pointer to array of pixels
 */
void draw_end_screen(const char screen[GRID_SIZE][GRID_SIZE + 1], uint32_t color, uint32_t *pixels) {
    uint32_t background = (tick % 2 == 0) ? color : BLACK;
    for (int i = 0; i < (SCREEN_HEIGHT * SCREEN_WIDTH); i ++) {
        pixels[i] = background;
    }

    for (int y = 0; y < GRID_SIZE; y ++) {
        for (int x = 0; x < GRID_SIZE; x ++) {
            if (screen[y][x] == '#') {
                draw_game_square(x, y, pixels);
            }
        }
    }
}

// ---- Game loop ----

Cell food_position = {3, 3};

/**
 * Generates a random location.  Tries until it finds an empty position.
 */
void generate_random_food_location(Snake *snake) {
    int x = arc4random_uniform(GRID_SIZE);
    int y = arc4random_uniform(GRID_SIZE);
    food_position = (Cell){ x, y };

    // Check for collisions w/ Snake body
    for (int i = 0; i < snake->size; i ++) {

        int index = snake->head + (GRID_SIZE * GRID_SIZE);
        index -= i;
        index = index % (GRID_SIZE * GRID_SIZE);

        Cell snake_part = snake->points[index];
        if (snake_part.x == x && snake_part.y == y) {
            generate_random_food_location(snake);
        }
    }
    return;
}

void update_game_display(uint32_t *pixels, Snake *snake, int direction_input) {

    // First, clear the old image.
    for (int i = 0; i < (SCREEN_HEIGHT * SCREEN_WIDTH); i ++) {
        pixels[i] = BLACK;
    }
    if (game_state == 0) {
        add_head(snake, direction_input);
    }

    // Check for game over and early return.
    if (game_state == 1) {
        draw_end_screen(WIN_SCREEN, GREEN, pixels);
        tick ++;
        return;
    } else if (game_state == 2) {
        draw_end_screen(LOSE_SCREEN, RED, pixels);
        tick ++;
        return;
    }



    // If it ate, keep the tail so it grows. Otherwise drop the tail.
    Cell head = snake->points[snake->head];
    if (head.x == food_position.x && head.y == food_position.y) {
        generate_random_food_location(snake);
    } else {
        remove_tail(snake);
    }
    
    // Draw the snake
    for (int i = 0; i < snake->size - 1; i ++) {
        // Calculate the index
        int index = snake->head + (GRID_SIZE * GRID_SIZE);
        index -= i;
        index = index % (GRID_SIZE * GRID_SIZE);

        Cell snake_part = snake->points[index];
        draw_game_square(
            snake_part.x,
            snake_part.y,
            pixels
        );
    }

    // Draw food
    draw_game_circle(food_position.x, food_position.y, pixels);
    
    tick ++;
}
