#include <omp.h>
#include <stdio.h>
#include <stdlib.h>

/* Длина каждого массива (3 массива по 128 МБ, чтобы не влезать в L3). */
#define N (1L << 25)
/* Число повторов замера полосы. */
#define REPS 10

/* Компаратор для qsort по возрастанию double. */
static int cmp(const void *x, const void *y) {
    double a = *(const double *)x, b = *(const double *)y;
    return (a > b) - (a < b);
}

/* Меряет пропускную способность DRAM тестом STREAM triad. */
int main(void) {
    float *a = malloc(N * 4), *b = malloc(N * 4), *c = malloc(N * 4);
    if (!a || !b || !c) return 1;
#pragma omp parallel for
    for (long i = 0; i < N; i++) { a[i] = 0; b[i] = 1; c[i] = 2; }
    int threads_req = omp_get_max_threads();
    int actual = 1, varied = 0;
    double raw[REPS], sorted[REPS];
    for (int r = 0; r < REPS; r++) {
        int cur = 1;
        double t = omp_get_wtime();
#pragma omp parallel
        {
#pragma omp single
            cur = omp_get_num_threads();
#pragma omp for simd
            for (long i = 0; i < N; i++) a[i] = b[i] + 3.0f * c[i];
        }
        t = omp_get_wtime() - t;
        raw[r] = sorted[r] = t;
        if (r == 0) actual = cur;
        else if (cur != actual) varied = 1;
    }
    qsort(sorted, REPS, sizeof *sorted, cmp);
    double best = sorted[0];
    double med = REPS % 2 ? sorted[REPS / 2] : (sorted[REPS / 2 - 1] + sorted[REPS / 2]) / 2;
    double bytes = 12.0 * N;
    printf("threads=%d threads_req=%d threads_varied=%d reps=%d unit=s bytes_per_elem=12 best_s=%.6f median_s=%.6f min_s=%.6f max_s=%.6f triad=%.1f triad_med=%.1f GB/s check=%.0f raw_s=",
           actual, threads_req, varied, REPS, best, med, sorted[0], sorted[REPS - 1],
           bytes / best / 1e9, bytes / med / 1e9, a[N / 2]);
    for (int r = 0; r < REPS; r++) printf("%s%.6f", r ? "," : "", raw[r]);
    putchar('\n');
    free(a); free(b); free(c);
    return 0;
}
