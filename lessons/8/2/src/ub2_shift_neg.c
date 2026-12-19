#include <stdio.h>

__attribute__((noinline)) int g(int x) { return x << 8; }

int main(void) {
    printf("g(-1) = %d\n", g(-1));
    return 0;
}
