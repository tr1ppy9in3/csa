#include <stdio.h>

#define N 10
int elements[N] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

__attribute__((noinline)) int contains(int x) {
    for (int i = 0; i <= N; ++i)
        if (x == elements[i]) return 1;
    return 0;
}

int main(void) {
    printf("contains(5)   = %d\n", contains(5));
    printf("contains(100) = %d\n", contains(100));
    return 0;
}
