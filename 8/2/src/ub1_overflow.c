#include <limits.h>
#include <stdio.h>

__attribute__((noinline)) int f(int x) { return x + 1 > x; }

int main(void) {
    printf("f(INT_MAX) = %d\n", f(INT_MAX));
    return 0;
}
