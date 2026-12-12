#define _POSIX_C_SOURCE 200809L
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

uint64_t sum_branchy(const int *a, size_t n, int p);
uint64_t sum_ternary(const int *a, size_t n, int p);
uint64_t sum_arith(const int *a, size_t n, int p);
uint64_t sum_all(const int *a, size_t n, int p);

typedef uint64_t (*sum_fn)(const int *, size_t, int);

static volatile uint64_t sink;

static uint32_t xorshift32(uint32_t *st) {
    uint32_t x = *st;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *st = x;
    return x;
}

static int cmp_int(const void *pa, const void *pb) {
    int a = *(const int *)pa;
    int b = *(const int *)pb;
    return (a > b) - (a < b);
}

static double now_sec(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + (double)ts.tv_nsec * 1e-9;
}

static int cmp_double(const void *pa, const void *pb) {
    double a = *(const double *)pa;
    double b = *(const double *)pb;
    return (a > b) - (a < b);
}

static double bench_ns(sum_fn fn, const int *a, size_t n, int p, int reps) {
    double t[7];
    /* прогрев */
    uint64_t s = 0;
    for (int r = 0; r < 2; r++) s ^= fn(a, n, p);
    sink = s;

    for (int k = 0; k < 7; k++) {
        double t0 = now_sec();
        uint64_t acc = 0;
        for (int r = 0; r < reps; r++) {
            acc ^= fn(a, n, p);
        }
        double t1 = now_sec();
        sink = acc;
        t[k] = (t1 - t0) * 1e9 / ((double)n * (double)reps);
    }
    qsort(t, 7, sizeof(double), cmp_double);
    return t[3]; /* медиана из 7 */
}

int main(int argc, char **argv) {
    size_t n = 1000000;
    int reps = 20;

    if (argc >= 2 && strcmp(argv[1], "--perf") == 0) {
        /* ./part_a --perf <ver> <rand|sorted> <p> <n> <reps> */
        const char *ver = argc > 2 ? argv[2] : "branchy";
        const char *ord = argc > 3 ? argv[3] : "rand";
        int p = argc > 4 ? atoi(argv[4]) : 50;
        n = argc > 5 ? (size_t)atol(argv[5]) : 1000000;
        reps = argc > 6 ? atoi(argv[6]) : 200;

        int *arr = malloc(n * sizeof(int));
        uint32_t seed = 12345u;
        for (size_t i = 0; i < n; i++) arr[i] = (int)(xorshift32(&seed) % 100u);
        if (strcmp(ord, "sorted") == 0) qsort(arr, n, sizeof(int), cmp_int);

        sum_fn fn = sum_branchy;
        if (strcmp(ver, "ternary") == 0) fn = sum_ternary;
        else if (strcmp(ver, "arith") == 0) fn = sum_arith;
        else if (strcmp(ver, "all") == 0) fn = sum_all;

        uint64_t acc = 0;
        for (int r = 0; r < reps; r++) acc ^= fn(arr, n, p);
        sink = acc;
        free(arr);
        return 0;
    }

    if (argc > 1) n = (size_t)atol(argv[1]);
    if (argc > 2) reps = atoi(argv[2]);

    int *arr_rand = malloc(n * sizeof(int));
    int *arr_sort = malloc(n * sizeof(int));
    uint32_t seed = 12345u;
    for (size_t i = 0; i < n; i++) {
        int v = (int)(xorshift32(&seed) % 100u);
        arr_rand[i] = v;
        arr_sort[i] = v;
    }
    qsort(arr_sort, n, sizeof(int), cmp_int);

    /* проверка корректности */
    for (int p = 0; p <= 100; p += 25) {
        uint64_t r1 = sum_branchy(arr_rand, n, p);
        uint64_t r2 = sum_ternary(arr_rand, n, p);
        uint64_t r3 = sum_arith(arr_rand, n, p);
        if (r1 != r2 || r1 != r3) {
            fprintf(stderr, "MISMATCH at p=%d: %llu %llu %llu\n",
                    p, (unsigned long long)r1, (unsigned long long)r2, (unsigned long long)r3);
            return 1;
        }
    }

    printf("order,p,branchy,ternary,arith,all\n");
    for (int p = 0; p <= 100; p += 5) {
        printf("rand,%d,%.4f,%.4f,%.4f,%.4f\n", p,
               bench_ns(sum_branchy, arr_rand, n, p, reps),
               bench_ns(sum_ternary, arr_rand, n, p, reps),
               bench_ns(sum_arith,   arr_rand, n, p, reps),
               bench_ns(sum_all,     arr_rand, n, p, reps));
        fflush(stdout);
    }
    for (int p = 0; p <= 100; p += 5) {
        printf("sorted,%d,%.4f,%.4f,%.4f,%.4f\n", p,
               bench_ns(sum_branchy, arr_sort, n, p, reps),
               bench_ns(sum_ternary, arr_sort, n, p, reps),
               bench_ns(sum_arith,   arr_sort, n, p, reps),
               bench_ns(sum_all,     arr_sort, n, p, reps));
        fflush(stdout);
    }

    free(arr_rand);
    free(arr_sort);
    return 0;
}
