#define _POSIX_C_SOURCE 200809L
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int32_t run_switch(const uint8_t *ops, int32_t x, long n, int err_flag);
int32_t run_fptr(const uint8_t *ops, int32_t x, long n);
int32_t run_direct_noinline(int32_t x, long n);
int32_t run_direct_inline(int32_t x, long n);

static volatile int32_t sink;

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

static int cmp_double(const void *pa, const void *pb) {
    double a = *(const double *)pa, b = *(const double *)pb;
    return (a > b) - (a < b);
}

static double median5(double *t) {
    qsort(t, 5, sizeof(double), cmp_double);
    return t[2];
}

static void fill_ops(uint8_t *ops, long n, const char *mode) {
    uint32_t st = 12345u;
    for (long i = 0; i < n; i++) {
        if (strcmp(mode, "const") == 0) ops[i] = 1;
        else if (strcmp(mode, "cycle") == 0) ops[i] = (uint8_t)(i & 7);
        else ops[i] = (uint8_t)(xorshift32(&st) & 7u);
    }
}

int main(int argc, char **argv) {
    long n = 2000000;
    uint8_t *ops = malloc((size_t)n);

    if (argc >= 4 && strcmp(argv[1], "--perf") == 0) {
        const char *ver = argv[2];
        const char *mode = argv[3];
        fill_ops(ops, n, mode);
        int32_t acc = 1;
        for (int r = 0; r < 20; r++) {
            if (strcmp(ver, "switch") == 0) acc ^= run_switch(ops, acc, n, 1);
            else if (strcmp(ver, "fptr") == 0) acc ^= run_fptr(ops, acc, n);
            else if (strcmp(ver, "direct_noinline") == 0) acc ^= run_direct_noinline(acc, n);
            else acc ^= run_direct_inline(acc, n);
        }
        sink = acc;
        free(ops);
        return 0;
    }

    const char *modes[] = {"const", "cycle", "rand"};
    printf("mode,switch,fptr,direct_noinline,direct_inline\n");
    for (int m = 0; m < 3; m++) {
        fill_ops(ops, n, modes[m]);
        double ts[5], tf[5], tdn[5], tdi[5];
        sink = run_switch(ops, 1, n, 1) ^ run_fptr(ops, 1, n) ^
               run_direct_noinline(1, n) ^ run_direct_inline(1, n);

        for (int k = 0; k < 5; k++) {
            double t0 = now_sec(); sink = run_switch(ops, 1, n, 1);
            ts[k] = (now_sec() - t0) * 1e9 / (double)n;

            t0 = now_sec(); sink = run_fptr(ops, 1, n);
            tf[k] = (now_sec() - t0) * 1e9 / (double)n;

            t0 = now_sec(); sink = run_direct_noinline(1, n);
            tdn[k] = (now_sec() - t0) * 1e9 / (double)n;

            t0 = now_sec(); sink = run_direct_inline(1, n);
            tdi[k] = (now_sec() - t0) * 1e9 / (double)n;
        }
        printf("%s,%.3f,%.3f,%.3f,%.3f\n", modes[m],
               median5(ts), median5(tf), median5(tdn), median5(tdi));
    }
    free(ops);
    return 0;
}
