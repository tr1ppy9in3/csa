#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BYTES (256u * 1024u * 1024u)

static double now(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}

int main(void) {
    uint8_t *a = malloc(BYTES);
    if (!a) return 1;
    volatile uint64_t sink = 0;
    double best_r = 1e30, best_w = 1e30;

    for (int r = 0; r < 5; r++) {
        uint64_t s0 = 0, s1 = 0, s2 = 0, s3 = 0;
        double t0 = now();
        for (size_t i = 0; i + 3 < BYTES; i += 4) {
            s0 += a[i]; s1 += a[i+1]; s2 += a[i+2]; s3 += a[i+3];
        }
        double t = now() - t0;
        if (t < best_r) best_r = t;
        sink ^= s0 ^ s1 ^ s2 ^ s3;
    }

    for (int r = 0; r < 5; r++) {
        double t0 = now();
        for (size_t i = 0; i < BYTES; i++) a[i] = (uint8_t)i;
        double t = now() - t0;
        if (t < best_w) best_w = t;
        sink ^= a[0];
    }

    printf("read %.2f GB/s\n", (double)BYTES / best_r / 1e9);
    printf("write %.2f GB/s\n", (double)BYTES / best_w / 1e9);
    printf("sink %llu\n", (unsigned long long)sink);
    free(a);
    return 0;
}
