#include <stdio.h>
#include <time.h>

static double now(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}

int main(void) {
    const long iters = 100000000;
    double best = 1e30;
    for (int r = 0; r < 5; r++) {
        long x = 0, y = 1;
        __asm__ volatile("" : "+r"(y));
        double t0 = now();
        for (long k = 0; k < iters; k++)
            __asm__ volatile(
                "add %1, %0\n\tadd %1, %0\n\tadd %1, %0\n\tadd %1, %0\n\tadd %1, %0\n\t"
                "add %1, %0\n\tadd %1, %0\n\tadd %1, %0\n\tadd %1, %0\n\tadd %1, %0\n\t"
                : "+r"(x) : "r"(y));
        double t = now() - t0;
        if (t < best) best = t;
    }
    printf("freq %.3f GHz\n", iters * 10.0 / best / 1e9);
    return 0;
}
