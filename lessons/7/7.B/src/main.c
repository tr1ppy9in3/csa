#define _POSIX_C_SOURCE 200809L
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int64_t bench_absdiff_if(const int32_t *x, const int32_t *y, size_t n);
int64_t bench_relu_if(const int32_t *x, const int32_t *y, size_t n);
int64_t bench_max_if(const int32_t *x, const int32_t *y, size_t n);

int64_t bench_absdiff_tern(const int32_t *x, const int32_t *y, size_t n);
int64_t bench_relu_tern(const int32_t *x, const int32_t *y, size_t n);
int64_t bench_max_tern(const int32_t *x, const int32_t *y, size_t n);

int64_t bench_absdiff_mask(const int32_t *x, const int32_t *y, size_t n);
int64_t bench_relu_mask(const int32_t *x, const int32_t *y, size_t n);
int64_t bench_max_mask(const int32_t *x, const int32_t *y, size_t n);

void add_sc_branchy(int *p, int a);
void add_sc_goto(int *p, int a);
void add_sc_branchless(int *p, int a);

typedef int64_t (*fn_t)(const int32_t *, const int32_t *, size_t);
typedef void (*sc_t)(int *, int);

static volatile int64_t sink;

static uint32_t xorshift32(uint32_t *st) {
    uint32_t x = *st;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    *st = x;
    return x;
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

static double run_bench(fn_t fn, const int32_t *x, const int32_t *y, size_t n, int reps) {
    double t[7];
    int64_t w = 0;
    for (int r = 0; r < 2; r++) w ^= fn(x, y, n);
    sink = w;

    for (int k = 0; k < 7; k++) {
        double t0 = now_sec();
        int64_t acc = 0;
        for (int r = 0; r < reps; r++) acc ^= fn(x, y, n);
        double t1 = now_sec();
        sink = acc;
        t[k] = (t1 - t0) * 1e9 / ((double)n * (double)reps);
    }
    qsort(t, 7, sizeof(double), cmp_double);
    return t[3];
}

static double run_sc(sc_t fn, int **ptrs, const int *vals, size_t n, int reps) {
    double t[7];
    for (int r = 0; r < 2; r++)
        for (size_t i = 0; i < n; i++) fn(ptrs[i], vals[i]);

    for (int k = 0; k < 7; k++) {
        double t0 = now_sec();
        for (int r = 0; r < reps; r++) {
            for (size_t i = 0; i < n; i++) fn(ptrs[i], vals[i]);
        }
        double t1 = now_sec();
        t[k] = (t1 - t0) * 1e9 / ((double)n * (double)reps);
    }
    qsort(t, 7, sizeof(double), cmp_double);
    return t[3];
}

static void fill_data(const char *func, const char *dtype, int32_t *x, int32_t *y, size_t n) {
    uint32_t st = 12345u;
    for (size_t i = 0; i < n; i++) {
        int32_t r1 = (int32_t)(xorshift32(&st) % 20001u) - 10000;
        int32_t r2 = (int32_t)(xorshift32(&st) % 20001u) - 10000;
        if (strcmp(dtype, "rand") == 0) {
            x[i] = r1;
            y[i] = r2;
        } else if (strcmp(dtype, "const") == 0) {
            if (strcmp(func, "absdiff") == 0) {
                x[i] = 100 + (int32_t)(i % 100);
                y[i] = 500 + (int32_t)(i % 100); /* всегда x < y */
            } else if (strcmp(func, "relu") == 0) {
                x[i] = 1 + (int32_t)(i % 1000);   /* всегда x >= 0 */
                y[i] = 0;
            } else {
                x[i] = 500 + (int32_t)(i % 100);
                y[i] = 100 + (int32_t)(i % 100); /* всегда x > y */
            }
        } else { /* alt: строгое чередование true/false */
            if (strcmp(func, "relu") == 0) {
                x[i] = (i & 1) ? -((int32_t)(i % 1000) + 1) : ((int32_t)(i % 1000) + 1);
                y[i] = 0;
            } else {
                int32_t a = 500 + (int32_t)(i % 100);
                int32_t b = 100 + (int32_t)(i % 100);
                if (i & 1) { x[i] = b; y[i] = a; }
                else       { x[i] = a; y[i] = b; }
            }
        }
    }
}

int main(int argc, char **argv) {
    size_t n = 500000;
    int reps = 20;

    if (argc >= 2 && strcmp(argv[1], "--perf") == 0) {
        /* ./part_b --perf <absdiff|relu|max> <if|tern|mask> <rand|const|alt> */
        const char *func = argv[2];
        const char *impl = argv[3];
        const char *dtype = argv[4];
        int32_t *x = malloc(n * sizeof(int32_t));
        int32_t *y = malloc(n * sizeof(int32_t));
        fill_data(func, dtype, x, y, n);
        fn_t fn = bench_absdiff_if;
        if (strcmp(func, "absdiff") == 0) {
            if (strcmp(impl, "tern") == 0) fn = bench_absdiff_tern;
            else if (strcmp(impl, "mask") == 0) fn = bench_absdiff_mask;
        } else if (strcmp(func, "relu") == 0) {
            if (strcmp(impl, "if") == 0) fn = bench_relu_if;
            else if (strcmp(impl, "tern") == 0) fn = bench_relu_tern;
            else fn = bench_relu_mask;
        } else {
            if (strcmp(impl, "if") == 0) fn = bench_max_if;
            else if (strcmp(impl, "tern") == 0) fn = bench_max_tern;
            else fn = bench_max_mask;
        }
        int64_t acc = 0;
        for (int r = 0; r < 200; r++) acc ^= fn(x, y, n);
        sink = acc;
        free(x); free(y);
        return 0;
    }

    int32_t *x = malloc(n * sizeof(int32_t));
    int32_t *y = malloc(n * sizeof(int32_t));

    const char *funcs[] = {"absdiff", "relu", "max"};
    const char *dtypes[] = {"rand", "const", "alt"};
    fn_t f_if[3]   = {bench_absdiff_if,   bench_relu_if,   bench_max_if};
    fn_t f_tern[3] = {bench_absdiff_tern, bench_relu_tern, bench_max_tern};
    fn_t f_mask[3] = {bench_absdiff_mask, bench_relu_mask, bench_max_mask};

    /* проверка корректности */
    for (int fi = 0; fi < 3; fi++) {
        fill_data(funcs[fi], "rand", x, y, n);
        int64_t a = f_if[fi](x, y, n), b = f_tern[fi](x, y, n), c = f_mask[fi](x, y, n);
        if (a != b || a != c) {
            fprintf(stderr, "MISMATCH %s: %lld %lld %lld\n",
                    funcs[fi], (long long)a, (long long)b, (long long)c);
            return 1;
        }
    }

    printf("func,data,if,ternary,mask\n");
    for (int fi = 0; fi < 3; fi++) {
        for (int di = 0; di < 3; di++) {
            fill_data(funcs[fi], dtypes[di], x, y, n);
            printf("%s,%s,%.4f,%.4f,%.4f\n",
                   funcs[fi], dtypes[di],
                   run_bench(f_if[fi],   x, y, n, reps),
                   run_bench(f_tern[fi], x, y, n, reps),
                   run_bench(f_mask[fi], x, y, n, reps));
            fflush(stdout);
        }
    }

    /* короткое замыкание: 25% NULL, ~50% a > 0 */
    size_t scn = 200000;
    int target = 0;
    int **ptrs = malloc(scn * sizeof(int *));
    int *vals = malloc(scn * sizeof(int));
    uint32_t st = 12345u;
    for (size_t i = 0; i < scn; i++) {
        uint32_t r = xorshift32(&st);
        ptrs[i] = (r & 3u) == 0 ? NULL : &target;
        vals[i] = (int)(xorshift32(&st) % 201u) - 100;
    }
    fprintf(stderr, "short_circuit (ns/call): branchy=%.4f  goto=%.4f  branchless=%.4f\n",
            run_sc(add_sc_branchy, ptrs, vals, scn, 10),
            run_sc(add_sc_goto, ptrs, vals, scn, 10),
            run_sc(add_sc_branchless, ptrs, vals, scn, 10));

    free(ptrs); free(vals);
    free(x); free(y);
    return 0;
}
