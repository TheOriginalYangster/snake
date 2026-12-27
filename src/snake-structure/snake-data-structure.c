#include <stdio.h>
#include "snake-data-structure.h"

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

void move_snake(Snake *snake,int moveType, bool grew) {
    
    // Get old head's position
    Point *currentHead = &(snake->points[snake->head]);
    int newHeadX = currentHead->x;
    int newHeadY = currentHead->y;

    // Calculate new head position
    if (moveType == 0) {
        newHeadY -= 1;
    } else if (moveType == 1) {
        newHeadY += 1;
    } else if (moveType == 2) {
        newHeadX -= 1;
    } else if (moveType == 3) {
        newHeadX +=1;
    }

    // Warp around edges if past bounds
    newHeadX = warp(newHeadX, GRID_SIZE);
    newHeadY = warp(newHeadY, GRID_SIZE);

    // Make new head
    snake->head += 1;
    snake->head = warp(snake->head, GRID_SIZE * GRID_SIZE);
    snake->points[snake->head] = (Point){ newHeadX, newHeadY };
    
    // Move tail if needed
    if (grew) {
        snake->size += 1;
        // should check for win here...
    }

}
