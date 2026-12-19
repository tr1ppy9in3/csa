#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static double now(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}

__attribute__((noinline)) static uint64_t rd(const uint64_t *a, size_t n) {
    uint64_t s0 = 0, s1 = 0, s2 = 0, s3 = 0;
    for (size_t i = 0; i + 3 < n; i += 4) {
        s0 += a[i]; s1 += a[i+1]; s2 += a[i+2]; s3 += a[i+3];
    }
    return s0 ^ s1 ^ s2 ^ s3;
}

__attribute__((noinline)) static void wr(uint64_t *a, size_t n, uint64_t v) {
    for (size_t i = 0; i < n; i++) a[i] = v + i;
}

int main(int argc, char **argv) {
    size_t kb = argc > 1 ? strtoull(argv[1], 0, 10) : 262144;
    size_t bytes = kb * 1024, n = bytes / 8;
    uint64_t *a = aligned_alloc(64, bytes);
    if (!a) return 1;
    memset(a, 1, bytes);
    volatile uint64_t sink = 0;

    long reps = (long)(200e6 / bytes);
    if (reps < 1) reps = 1;

    double best_r = 1e30, best_w = 1e30;
    for (int r = 0; r < 5; r++) {
        double t0 = now();
        for (long k = 0; k < reps; k++) sink ^= rd(a, n);
        double t = now() - t0;
        if (t < best_r) best_r = t;
    }
    for (int r = 0; r < 5; r++) {
        double t0 = now();
        for (long k = 0; k < reps; k++) { wr(a, n, (uint64_t)k); __asm__ volatile("" ::: "memory"); }
        double t = now() - t0;
        if (t < best_w) best_w = t;
        sink ^= a[n / 2];
    }
    printf("%zu %.2f %.2f\n", kb, (double)bytes * reps / best_r / 1e9,
           (double)bytes * reps / best_w / 1e9);
    free(a);
    return 0;
}
