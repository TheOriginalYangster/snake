#include <stdio.h>
#include "point-struct.h"

void move_right(Point *p) {
    printf("moving!\n");
    /**
     * &p1 -> "address of p1"
     * *p1 -> "thing at p1"
     * p->x -> "x of the thing at p"
     */
    p->x ++;
}

int main(void) {

    Point p1 = {5, 5};

    printf("P1.x = %d\n", p1.x);
    move_right(&p1);
    printf("P1.x = %d\n", p1.x);

    return 0;
}