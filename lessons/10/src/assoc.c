#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static double now(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}

static __attribute__((noinline)) void *walk(void *p, long n) {
    for (long i = 0; i < n; i++) {
        p = *(void *volatile *)p;
    }
    return p;
}

int main(int argc, char **argv) {
    size_t stride = argc > 1 ? (size_t)atol(argv[1]) : 4096;
    int kmax = 40;
    size_t bytes = stride * (size_t)kmax + 4096;
    char *base = aligned_alloc(4096, (bytes + 4095) & ~(size_t)4095);
    if (!base) return 1;
    for (size_t i = 0; i < bytes; i++) base[i] = 0;

    const long iters = 50 * 1000 * 1000;
    for (int k = 1; k <= kmax; k++) {
        for (int j = 0; j < k; j++)
            *(void **)(base + (size_t)j * stride) = base + (size_t)((j + 1) % k) * stride;
        void *p = base;
        double best = 1e30;
        for (int r = 0; r < 3; r++) {
            double t0 = now();
            p = walk(p, iters);
            double t = now() - t0;
            if (t < best) best = t;
        }
        volatile void *sink = p; (void)sink;
        printf("%d %.3f\n", k, best * 1e9 / iters);
    }
    return 0;
}
