#define _POSIX_C_SOURCE 200809L
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static volatile uint64_t sink;

static uint32_t xorshift32(uint32_t *st) {
    uint32_t x = *st;
    x ^= x << 13; x ^= x >> 17; x ^= x << 5;
    *st = x; return x;
}

static double now_sec(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + (double)ts.tv_nsec * 1e-9;
}

__attribute__((noinline))
int32_t pgo_switch(const uint8_t *ops, size_t n) {
    int32_t x = 1;
    for (size_t i = 0; i < n; i++) {
        switch (ops[i]) {
            case 0: x = x + 1; break;
            case 1: x = x * 3 + 7; break;
            case 2: x = x ^ 0x5555; break;
            case 3: x = (x >> 1) + 13; break;
            case 4: x = x - 19; break;
            case 5: x = (x << 1) ^ x; break;
            case 6: x = x + (x >> 3); break;
            case 7: x = ~x + 5; break;
            default: break;
        }
    }
    return x;
}

__attribute__((noinline))
uint64_t pgo_filter_sum(const int *a, size_t n, int p) {
    uint64_t s = 0;
    for (size_t i = 0; i < n; i++) {
        if (a[i] < p) s += (uint64_t)a[i];
    }
    return s;
}

static void fill_workload(uint8_t *ops, int *a, size_t n, const char *kind, int *out_p) {
    uint32_t st = 12345u;
    if (strcmp(kind, "good") == 0) {
        *out_p = 95;
        for (size_t i = 0; i < n; i++) {
            uint32_t r = xorshift32(&st) % 100u;
            ops[i] = (r < 90u) ? 1u : (uint8_t)(r % 8u);
            a[i] = (int)(xorshift32(&st) % 100u);
        }
    } else {
        *out_p = 50;
        for (size_t i = 0; i < n; i++) {
            uint32_t r = xorshift32(&st) % 100u;
            ops[i] = (r < 90u) ? 6u : (uint8_t)(r % 8u);
            a[i] = (int)(xorshift32(&st) % 100u);
        }
    }
}

int main(int argc, char **argv) {
    const char *kind = argc > 1 ? argv[1] : "good";
    int train_only = (argc > 2 && strcmp(argv[2], "train") == 0);
    size_t n = 1000000;
    int p = 95;

    uint8_t *ops = malloc(n);
    int *a = malloc(n * sizeof(int));
    fill_workload(ops, a, n, kind, &p);

    int reps = train_only ? 10 : 40;
    if (train_only) {
        for (int r = 0; r < reps; r++) {
            sink ^= (uint64_t)pgo_switch(ops, n);
            sink ^= pgo_filter_sum(a, n, p);
        }
        free(ops); free(a);
        return 0;
    }

    sink = (uint64_t)pgo_switch(ops, n) ^ pgo_filter_sum(a, n, p);

    double t0 = now_sec();
    for (int r = 0; r < reps; r++) sink ^= (uint64_t)pgo_switch(ops, n);
    double ts = (now_sec() - t0) * 1e9 / ((double)n * reps);

    t0 = now_sec();
    for (int r = 0; r < reps; r++) sink ^= pgo_filter_sum(a, n, p);
    double tf = (now_sec() - t0) * 1e9 / ((double)n * reps);

    printf("kind=%s  switch=%.3f ns/el  filter=%.3f ns/el\n", kind, ts, tf);
    free(ops); free(a);
    return 0;
}
