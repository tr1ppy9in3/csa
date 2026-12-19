#include <stdio.h>

__attribute__((noinline)) int foo(int *x, short *y) {
    *x = 5;
    *y = 10;
    return *x;
}

int main(void) {
    int i = 0;
    int r = foo(&i, (short *)&i);
    printf("foo returned %d, i = %d\n", r, i);
    return 0;
}
