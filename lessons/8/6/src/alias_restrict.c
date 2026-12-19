#include <stdio.h>

#define N 1024
int a[N], b[N], c[N];

__attribute__((noinline)) void add(int *restrict x, const int *restrict y,
                                   const int *restrict z, int n) {
    for (int i = 0; i < n; i++)
        x[i] = y[i] + z[i];
}

int main(void) {
    for (int i = 0; i < N; i++) { b[i] = i; c[i] = 2 * i; }
    add(a, b, c, N);
    printf("a[N-1] = %d\n", a[N - 1]);
    return 0;
}
