#pragma once
#include <stdbool.h>

// Snake should have a fixed size of the max size.  Not sure what that is.  We'll do 64 for an 8x8 grid.
// There's only one per game, so it's fine.

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    int head;
    int size;
    Point points[64];
} Snake;

Snake create_snake(void);
void move_snake(Snake *snake, int moveType, bool grew);
