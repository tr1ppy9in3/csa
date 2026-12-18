#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static uint64_t rng_state = 88172645463325252ull;
static uint64_t rng(void) {
    rng_state ^= rng_state << 13;
    rng_state ^= rng_state >> 7;
    rng_state ^= rng_state << 17;
    return rng_state;
}

static double now(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}

static size_t chase(const size_t *p, long steps) {
    size_t i = 0;
    for (long k = 0; k < steps; k++) i = p[i];
    return i;
}

int main(int argc, char **argv) {
    size_t kb = argc > 1 ? strtoull(argv[1], 0, 10) : 1024;
    size_t bytes = kb * 1024;
    size_t n = bytes / sizeof(size_t);
    size_t *p = malloc(n * sizeof *p);
    if (!p) return 1;
    for (size_t i = 0; i < n; i++) p[i] = i;
    for (size_t i = n - 1; i > 0; i--) {
        size_t j = (size_t)(rng() % i);
        size_t t = p[i]; p[i] = p[j]; p[j] = t;
    }
    volatile size_t sink = 0;
    sink ^= chase(p, (long)n);
    long steps = 100000;
    for (;;) {
        double t0 = now();
        sink ^= chase(p, steps);
        double t = now() - t0;
        if (t > 0.03) { steps = (long)(steps * 0.3 / t); break; }
        steps *= 4;
    }

    double best = 1e30;
    for (int r = 0; r < 3; r++) {
        double t0 = now();
        sink ^= chase(p, steps);
        double t = now() - t0;
        if (t < best) best = t;
    }
    printf("%zu %.3f %ld %.3f\n", kb, best * 1e9 / steps, steps, best);
    free(p);
    return 0;
}
