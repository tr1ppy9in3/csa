#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 1000000
#define RUNS 5
#define REPS 200

int32_t a[N], b[N], c[N];
volatile int32_t sink;

__attribute__((noinline))
void add_arrays(int32_t *x, const int32_t *y, const int32_t *z, size_t n) {
    for (size_t i = 0; i < n; i++)
        x[i] = y[i] + z[i];
}

static double now_ns(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1e9 + ts.tv_nsec;
}

static int cmp(const void *p, const void *q) {
    double x = *(const double *)p, y = *(const double *)q;
    return (x > y) - (x < y);
}

int main(void) {
    for (int i = 0; i < N; i++) {
        b[i] = i;
        c[i] = 2 * i + 1;
    }
    add_arrays(a, b, c, N);

    double t[RUNS];
    for (int r = 0; r < RUNS; r++) {
        double t0 = now_ns();
        for (int k = 0; k < REPS; k++)
            add_arrays(a, b, c, N);
        double t1 = now_ns();
        sink = a[N - 1];
        t[r] = (t1 - t0) / ((double)REPS * N);
    }
    qsort(t, RUNS, sizeof t[0], cmp);
    printf("median %.4f ns/elem  (min %.4f, max %.4f)\n", t[RUNS / 2], t[0], t[RUNS - 1]);
    return 0;
}
