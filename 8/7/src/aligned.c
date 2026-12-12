#include <stdio.h>

#define N 16

__attribute__((noinline)) float sum16(const float *p) {
    const float *q = __builtin_assume_aligned(p, 32);
    float s = 0;
    for (int i = 0; i < N; i++) s += q[i];
    return s;
}

__attribute__((noinline)) void store16(float *p, float v) {
    float *q = __builtin_assume_aligned(p, 32);
    for (int i = 0; i < N; i++) q[i] = v;
}

_Alignas(32) float buf[N + 8];

int main(void) {
    setvbuf(stdout, NULL, _IONBF, 0);
    for (int i = 0; i < N + 8; i++) buf[i] = 1.0f;
    printf("sum16(buf)     = %.1f\n", sum16(buf));
    printf("buf + 1 = %p, адрес mod 32 = %lu\n", (void *)(buf + 1), (unsigned long)(buf + 1) % 32);
    store16(buf + 1, 2.0f);
    printf("sum16(buf + 1) = %.1f\n", sum16(buf + 1));
    return 0;
}
