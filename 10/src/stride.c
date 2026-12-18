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

int main(int argc, char **argv) {
    int stride = argc > 1 ? atoi(argv[1]) : 64;
    uint8_t *a = malloc(BYTES);
    if (!a) return 1;
    for (size_t i = 0; i < BYTES; i++) a[i] = (uint8_t)i;

    volatile uint64_t sink = 0;
    double best = 1e30;
    for (int r = 0; r < 3; r++) {
        uint64_t s = 0;
        double t0 = now();
        for (size_t i = 0; i < BYTES; i += (size_t)stride) s += a[i];
        double t = now() - t0;
        if (t < best) best = t;
        sink ^= s;
    }
    double accesses = (double)BYTES / (double)stride;
    printf("%d %.3f %.2f\n", stride, best * 1e9 / accesses,
           (double)BYTES / best / 1e9);
    free(a);
    return 0;
}
