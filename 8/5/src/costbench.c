#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10000000
#define PASSES 10
#define RUNS 5

static double now_ms(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1e3 + ts.tv_nsec / 1e6;
}

static int cmp(const void *p, const void *q) {
    double x = *(const double *)p, y = *(const double *)q;
    return (x > y) - (x < y);
}

__attribute__((noinline)) int64_t sum(const int *a, size_t n) {
    int64_t s = 0;
    for (size_t i = 0; i < n; i++) s += a[i];
    return s;
}

int main(void) {
    int *a = malloc(N * sizeof(int));
    for (int i = 0; i < N; i++) a[i] = i % 1000;

    volatile int64_t sink = 0;
    double t[RUNS];
    for (int r = 0; r < RUNS; r++) {
        double t0 = now_ms();
        for (int k = 0; k < PASSES; k++) sink += sum(a, N);
        t[r] = now_ms() - t0;
    }
    qsort(t, RUNS, sizeof t[0], cmp);
    printf("median %.1f ms  (min %.1f, max %.1f), sum = %lld\n",
           t[RUNS / 2], t[0], t[RUNS - 1], (long long)sink);
    free(a);
    return 0;
}
