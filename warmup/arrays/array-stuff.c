#include <stdio.h>

int main(void) {
    int numbers[10] = {7, 1, 4};
    int count = 0;

    printf("Final Count = %d\n", count);

    for(int i = 0; i < 10; i ++) {
        printf("%d\n", numbers[i]);
    }

    return 0;
}
