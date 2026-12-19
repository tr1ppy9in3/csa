#include <stdio.h>

__attribute__((noinline)) void dirty(void) {
    volatile int junk[16];
    for (int i = 0; i < 16; i++) junk[i] = 1000 + i;
}

__attribute__((noinline)) int uninit(void) {
    int x;
    if (x) return 1;
    return 2;
}

int main(void) {
    dirty();
    printf("uninit() = %d\n", uninit());
    return 0;
}
