#include <stdio.h>

static inline long asm_add(long a, long b) {
    long r;
    __asm__("addq %2, %0" : "=r"(r) : "0"(a), "r"(b) : "cc");
    return r;
}

int main(void) {
    long pairs[][2] = {{2, 3}, {-5, 3}, {-7, -8}, {1000000000000L, 1}, {0, -1}};
    for (int i = 0; i < 5; i++) {
        long a = pairs[i][0], b = pairs[i][1];
        printf("%ld + %ld = %ld (C: %ld)\n", a, b, asm_add(a, b), a + b);
    }
    return 0;
}
