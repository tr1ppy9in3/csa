#define _POSIX_C_SOURCE 200809L
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

size_t lb_branchy(const int32_t *a, size_t n, int32_t key);
size_t lb_branchless(const int32_t *a, size_t n, int32_t key);
size_t lb_prefetch(const int32_t *a, size_t n, int32_t key);
void build_eytzinger(const int32_t *sorted, int32_t *eytz, size_t n, size_t *idx, size_t k);
int32_t lb_eytzinger(const int32_t *eytz, size_t n, int32_t key);

static volatile uint64_t sink;

static uint32_t xorshift32(uint32_t *st) {
    uint32_t x = *st;
    x ^= x << 13; x ^= x >> 17; x ^= x << 5;
    *st = x;
    return x;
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

int main(int argc, char **argv) {
    size_t Q = 300000;

    if (argc >= 4 && strcmp(argv[1], "--perf") == 0) {
        /* ./part_d --perf <branchy|branchless|prefetch|eytz> <n> */
        const char *ver = argv[2];
        size_t n = (size_t)atol(argv[3]);
        int32_t *a = malloc(n * sizeof(int32_t));
        int32_t *eytz = malloc((n + 1) * sizeof(int32_t));
        int32_t *q = malloc(Q * sizeof(int32_t));
        for (size_t i = 0; i < n; i++) a[i] = (int32_t)(i * 2);
        eytz[0] = 0;
        size_t idx = 0;
        if (strcmp(ver, "eytz") == 0) build_eytzinger(a, eytz, n, &idx, 1);

        uint32_t st = 12345u;
        int32_t mod = (int32_t)(n * 2 + 10);
        for (size_t i = 0; i < Q; i++) q[i] = (int32_t)(xorshift32(&st) % (uint32_t)mod);

        uint64_t acc = 0;
        int reps = (n <= 65536) ? 20 : 5;
        for (int r = 0; r < reps; r++) {
            if (strcmp(ver, "branchy") == 0)
                for (size_t i = 0; i < Q; i++) acc += lb_branchy(a, n, q[i]);
            else if (strcmp(ver, "branchless") == 0)
                for (size_t i = 0; i < Q; i++) acc += lb_branchless(a, n, q[i]);
            else if (strcmp(ver, "prefetch") == 0)
                for (size_t i = 0; i < Q; i++) acc += lb_prefetch(a, n, q[i]);
            else
                for (size_t i = 0; i < Q; i++) acc += (uint64_t)lb_eytzinger(eytz, n, q[i]);
        }
        sink = acc;
        free(a); free(eytz); free(q);
        return 0;
    }

    printf("n,branchy,branchless,prefetch,eytzinger\n");
    for (int p = 10; p <= 24; p += 2) {
        size_t n = 1ULL << p;
        int32_t *a = malloc(n * sizeof(int32_t));
        int32_t *eytz = malloc((n + 1) * sizeof(int32_t));
        int32_t *q = malloc(Q * sizeof(int32_t));

        for (size_t i = 0; i < n; i++) a[i] = (int32_t)(i * 2);
        eytz[0] = 0;
        size_t idx = 0;
        build_eytzinger(a, eytz, n, &idx, 1);

        uint32_t st = 12345u;
        int32_t mod = (int32_t)(n * 2 + 10);
        for (size_t i = 0; i < Q; i++) q[i] = (int32_t)(xorshift32(&st) % (uint32_t)mod);

        /* проверка корректности */
        for (size_t i = 0; i < 1000; i++) {
            size_t i1 = lb_branchy(a, n, q[i]);
            size_t i2 = lb_branchless(a, n, q[i]);
            size_t i3 = lb_prefetch(a, n, q[i]);
            int32_t v1 = (i1 < n) ? a[i1] : INT32_MAX;
            int32_t v4 = lb_eytzinger(eytz, n, q[i]);
            if (i1 != i2 || i1 != i3 || v1 != v4) {
                fprintf(stderr, "MISMATCH n=%zu i=%zu: %zu %zu %zu | %d %d\n",
                        n, i, i1, i2, i3, v1, v4);
                return 1;
            }
        }

        int reps = (n <= 65536) ? 5 : 1;
        double t_b[5], t_bl[5], t_pf[5], t_ey[5];

        /* прогрев */
        uint64_t w = 0;
        for (size_t i = 0; i < Q; i++)
            w ^= lb_branchy(a, n, q[i]) ^ lb_branchless(a, n, q[i]) ^
                 lb_prefetch(a, n, q[i]) ^ (uint64_t)lb_eytzinger(eytz, n, q[i]);
        sink = w;

        for (int k = 0; k < 5; k++) {
            double t0 = now_sec(); uint64_t s = 0;
            for (int r = 0; r < reps; r++) for (size_t i = 0; i < Q; i++) s += lb_branchy(a, n, q[i]);
            sink = s; t_b[k] = (now_sec() - t0) * 1e9 / ((double)Q * reps);

            t0 = now_sec(); s = 0;
            for (int r = 0; r < reps; r++) for (size_t i = 0; i < Q; i++) s += lb_branchless(a, n, q[i]);
            sink = s; t_bl[k] = (now_sec() - t0) * 1e9 / ((double)Q * reps);

            t0 = now_sec(); s = 0;
            for (int r = 0; r < reps; r++) for (size_t i = 0; i < Q; i++) s += lb_prefetch(a, n, q[i]);
            sink = s; t_pf[k] = (now_sec() - t0) * 1e9 / ((double)Q * reps);

            t0 = now_sec(); s = 0;
            for (int r = 0; r < reps; r++) for (size_t i = 0; i < Q; i++) s += (uint64_t)lb_eytzinger(eytz, n, q[i]);
            sink = s; t_ey[k] = (now_sec() - t0) * 1e9 / ((double)Q * reps);
        }

        printf("%zu,%.2f,%.2f,%.2f,%.2f\n", n, median5(t_b), median5(t_bl), median5(t_pf), median5(t_ey));
        fflush(stdout);
        free(a); free(eytz); free(q);
    }
    return 0;
}
