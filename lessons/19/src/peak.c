#include <immintrin.h>
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>

/* Число итераций цикла FMA на один повтор. */
#define ITERS 50000000L
/* Независимых аккумуляторов, чтобы загрузить все порты FMA. */
#define ACC 12
/* Число повторов замера. */
#define REPS 5
static volatile float seed = 1.0f, sink;

/* Компаратор для qsort по возрастанию double. */
static int cmp(const void *x, const void *y) {
    double a = *(const double *)x, b = *(const double *)y;
    return (a > b) - (a < b);
}

/* Генерирует функцию замера пика FMA для нужного набора инструкций. */
#define PEAK(NAME, TARGET, VEC, PREFIX)                                  \
__attribute__((target(TARGET))) static float NAME(void) {                \
    VEC x = PREFIX##_set1_ps(0.999999f * seed);                          \
    VEC y = PREFIX##_set1_ps(1e-6f * seed), r[ACC];                      \
    _Pragma("GCC unroll 12")                                             \
    for (int i = 0; i < ACC; i++) r[i] = PREFIX##_set1_ps(seed + i);     \
    for (long k = 0; k < ITERS; k++) {                                   \
        _Pragma("GCC unroll 12")                                         \
        for (int i = 0; i < ACC; i++) r[i] = PREFIX##_fmadd_ps(r[i], x, y); \
    }                                                                    \
    for (int i = 1; i < ACC; i++) r[0] = PREFIX##_add_ps(r[0], r[i]);    \
    float out[sizeof(VEC) / 4];                                          \
    PREFIX##_storeu_ps(out, r[0]);                                       \
    return out[0];                                                       \
}
PEAK(peak512, "avx512f", __m512, _mm512)
PEAK(peak256, "avx2,fma", __m256, _mm256)

/* Меряет практический пик float32 на независимых цепочках FMA. */
int main(void) {
    __builtin_cpu_init();
    int width;
    float (*fn)(void);
    const char *isa;
    if (__builtin_cpu_supports("avx512f")) { fn = peak512; width = 16; isa = "avx512"; }
    else if (__builtin_cpu_supports("avx2") && __builtin_cpu_supports("fma")) { fn = peak256; width = 8; isa = "avx2"; }
    else { fputs("peak: нужен AVX2 с FMA\n", stderr); return 2; }

    int threads_req = omp_get_max_threads();
    int actual = 1, varied = 0;
    double raw[REPS], sorted[REPS];
    for (int rep = 0; rep < REPS; rep++) {
        int cur = 1;
        double t = omp_get_wtime();
#pragma omp parallel
        {
            float v = fn();
#pragma omp critical
            sink = v;
#pragma omp single
            cur = omp_get_num_threads();
        }
        t = omp_get_wtime() - t;
        raw[rep] = sorted[rep] = t;
        if (rep == 0) actual = cur;
        else if (cur != actual) varied = 1;
    }
    qsort(sorted, REPS, sizeof *sorted, cmp);
    double best = sorted[0];
    double med = REPS % 2 ? sorted[REPS / 2] : (sorted[REPS / 2 - 1] + sorted[REPS / 2]) / 2;
    double flops = 2.0 * width * ACC * ITERS * actual;
    printf("isa=%s threads=%d threads_req=%d threads_varied=%d reps=%d unit=s best_s=%.6f median_s=%.6f min_s=%.6f max_s=%.6f peak=%.1f peak_med=%.1f peak_min=%.1f peak_max=%.1f GFLOPS iters=%ld acc=%d raw_s=",
           isa, actual, threads_req, varied, REPS, best, med, sorted[0], sorted[REPS - 1],
           flops / best / 1e9, flops / med / 1e9, flops / sorted[REPS - 1] / 1e9, flops / sorted[0] / 1e9,
           ITERS, ACC);
    for (int rep = 0; rep < REPS; rep++) printf("%s%.6f", rep ? "," : "", raw[rep]);
    putchar('\n');
    return 0;
}
