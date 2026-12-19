#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <xmmintrin.h>

#define N 50000000
#define RUNS 5

int cmp_double(const void *a, const void *b) {
    double da = *(const double *)a;
    double db = *(const double *)b;
    return (da > db) - (da < db);
}

float run_mult(float init, float factor) {
    float x = init;
    for (int i = 0; i < N; i++) {
        x *= factor;
        __asm__ volatile("" : "+x"(x)); // барьер от оптимизации
    }
    return x;
}

double measure_once(float init, float factor) {
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);

    volatile float res = run_mult(init, factor);
    (void)res;

    clock_gettime(CLOCK_MONOTONIC, &end);
    return (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) * 1e-9;
}

double get_median(float init, float factor) {
    double times[RUNS];
    for (int i = 0; i < RUNS; i++) {
        times[i] = measure_once(init, factor);
    }
    qsort(times, RUNS, sizeof(double), cmp_double);
    return times[RUNS / 2];
}

int main(void) {
    printf("1. Обычный режим\n");
    double t_normal = get_median(1.0f, 1.0000001f);
    printf("Нормальные числа (~1.0)      : %.4f сек\n", t_normal);

    double t_subnormal = get_median(1e-38f, 0.9999999f);
    printf("Субнормальные числа (~1e-38) : %.4f сек (в %.1f раз медленнее)\n\n",
           t_subnormal, t_subnormal / t_normal);

    _mm_setcsr(_mm_getcsr() | 0x8040);

    printf("2. С включенным FTZ/DAZ\n");
    double t_norm_ftz = get_median(1.0f, 1.0000001f);
    printf("Нормальные числа (~1.0)      : %.4f сек\n", t_norm_ftz);

    double t_subn_ftz = get_median(1e-38f, 0.9999999f);
    printf("Субнормальные числа (~1e-38) : %.4f сек (в %.1f раз медленнее)\n",
           t_subn_ftz, t_subn_ftz / t_norm_ftz);

    return 0;
}
