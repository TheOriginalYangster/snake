#include <stdio.h>
#include "snake-data-structure.h"

Snake create_snake() {
    Snake theSnake = {
        0, // Head starts a 0
        1, // Size starts at 1
        {
            {3, 4} // Start around the middle
        }
    };
    return theSnake;
}

int warp(int value, int maxSize) {
    return (value + maxSize) % maxSize;
}

/**
 * @param moveType 0) up 1) down 2) left 3) right
 */
void move_snake(Snake *snake,int moveType, bool grew) {
    
    // Get old head's position
    Point *currentHead = &(snake->points[snake->head]);
    int newHeadX = currentHead->x;
    int newHeadY = currentHead->y;

    // Calculate new head position
    if (moveType == 0) {
        newHeadY += 1;
    } else if (moveType == 1) {
        newHeadY -= 1;
    } else if (moveType == 2) {
        newHeadX -= 1;
    } else if (moveType == 3) {
        newHeadX +=1;
    }

    // Warp around edges if past bounds
    newHeadX = warp(newHeadX, 8);
    newHeadY = warp(newHeadY, 8);

    // Make new head
    snake->head += 1;
    snake->head = warp(snake->head, 64);
    snake->points[snake->head] = (Point){ newHeadX, newHeadY };
    
    // Move tail if needed
    if (grew) {
        snake->size += 1;
        // should check for win here...
    }

}
