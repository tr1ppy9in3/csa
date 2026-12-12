#include <stddef.h>
#include <stdio.h>

__attribute__((noinline)) size_t h(size_t x) { return x << 64; }

int main(void) {
    printf("h(1) = %zu\n", h(1));
    return 0;
}
