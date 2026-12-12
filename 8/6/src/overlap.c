#include <stdio.h>

#define N 16

void scale(int *dst, const int *src, int n) {
    for (int i = 0; i < n; i++)
        dst[i] = src[i] * 2;
}

void scale_r(int *restrict dst, const int *restrict src, int n) {
    for (int i = 0; i < n; i++)
        dst[i] = src[i] * 2;
}

static void print(const char *name, const int *a) {
    printf("%-8s", name);
    for (int i = 0; i < N; i++) printf(" %d", a[i]);
    printf("\n");
}

int main(void) {
    int a[N], b[N];
    for (int i = 0; i < N; i++) a[i] = b[i] = 1;
    scale(a + 1, a, N - 1);
    scale_r(b + 1, b, N - 1);
    print("plain", a);
    print("restrict", b);
    return 0;
}
