#include <float.h>
#include <immintrin.h>
#include <math.h>
#include <omp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include "matrix.h"

/* Максимальная высота тайла микроядра (под avx512). */
#define MR_MAX 12
/* Максимальная ширина тайла микроядра (под avx512). */
#define NR_MAX 32
/* Глубина панели по K; панель B держится в L1. */
#ifndef KC
#define KC 256
#endif
/* Максимальная высота блока A; держится в L2. */
#ifndef MC_MAX
#define MC_MAX 240
#endif
/* Ширина блока B по столбцам; держится в L3. */
#ifndef NC
#define NC 4096
#endif
/* Расписание OpenMP по блокам A. */
#ifndef OMP_SCHED
#define OMP_SCHED dynamic,1
#endif
/* Вспомогательный макрос для строкового значения OMP_SCHED. */
#define STR_INNER(...) #__VA_ARGS__
/* Превращает переданный аргумент (в том числе с запятой) в строку. */
#define STR(...) STR_INNER(__VA_ARGS__)

/* Округляет x вверх до кратного m, с проверкой переполнения. */
static size_t up(size_t x, size_t m) {
    if (x > SIZE_MAX - (m - 1)) exit(1);
    return (x + (m - 1)) / m * m;
}
_Static_assert(MC_MAX % 12 == 0 && NC % NR_MAX == 0 &&
               SIZE_MAX / sizeof(float) / KC >= NC && MC_MAX <= NC, "panel size");

/* Возвращает меньшее из двух чисел. */
static size_t min(size_t a, size_t b) { return a < b ? a : b; }

/* Выделяет выровненную на 64 байта память или падает с ошибкой. */
static void *xalloc(size_t bytes) {
    void *p = aligned_alloc(64, up(bytes ? bytes : 1, 64));
    if (!p) { fputs("out of memory\n", stderr); exit(1); }
    return p;
}

/* Упаковывает блок A[mc x kc] в панели по mr строк, дополняя хвост нулями. */
static void pack_a(const float *a, size_t n, size_t mc, size_t kc, size_t mr, float *p) {
    for (size_t i = 0; i < mc; i += mr)
        for (size_t k = 0; k < kc; k++)
            for (size_t r = 0; r < mr; r++)
                *p++ = i + r < mc ? a[(i + r) * n + k] : 0.0f;
}

/* Упаковывает панель B[kc x nr]; w — число реально доступных столбцов. */
static void pack_b(const float *b, size_t n, size_t kc, size_t w, size_t nr, float *p) {
    for (size_t k = 0; k < kc; k++, p += nr) {
        memcpy(p, b + k * n, w * sizeof(float));
        memset(p + w, 0, (nr - w) * sizeof(float));
    }
}

typedef void (*kernel_fn)(size_t, const float *, const float *, float *, size_t, int);
typedef struct { const char *name; size_t mr, nr; kernel_fn run; } isa_t;

/* Генерирует SIMD-микроядро mr x 2*W с накоплением в C при add != 0. */
#define VEC_KERNEL(NAME, TARGET, VEC, W, MR, PREFIX)                          \
__attribute__((target(TARGET)))                                               \
static void NAME(size_t kc, const float *a, const float *b,                   \
                 float *c, size_t ldc, int add) {                             \
    VEC r0[MR], r1[MR];                                                       \
    _Pragma("GCC unroll 12")                                                  \
    for (int i = 0; i < MR; i++) r0[i] = r1[i] = PREFIX##_setzero_ps();       \
    for (size_t k = 0; k < kc; k++, a += MR, b += 2 * W) {                    \
        VEC b0 = PREFIX##_load_ps(b), b1 = PREFIX##_load_ps(b + W);           \
        _Pragma("GCC unroll 12")                                              \
        for (int i = 0; i < MR; i++) {                                        \
            VEC ai = PREFIX##_set1_ps(a[i]);                                  \
            r0[i] = PREFIX##_fmadd_ps(ai, b0, r0[i]);                         \
            r1[i] = PREFIX##_fmadd_ps(ai, b1, r1[i]);                         \
        }                                                                     \
    }                                                                         \
    _Pragma("GCC unroll 12")                                                  \
    for (int i = 0; i < MR; i++) {                                            \
        float *d = c + i * ldc;                                               \
        if (add) {                                                            \
            r0[i] = PREFIX##_add_ps(r0[i], PREFIX##_loadu_ps(d));             \
            r1[i] = PREFIX##_add_ps(r1[i], PREFIX##_loadu_ps(d + W));         \
        }                                                                     \
        PREFIX##_storeu_ps(d, r0[i]);                                         \
        PREFIX##_storeu_ps(d + W, r1[i]);                                     \
    }                                                                         \
}

VEC_KERNEL(kernel_avx512, "avx512f", __m512, 16, 12, _mm512)
VEC_KERNEL(kernel_avx2, "avx2,fma", __m256, 8, 6, _mm256)

/* Переносимое микроядро 4x8 без интринсиков, оставлено под автовекторизацию GCC. */
static void kernel_generic(size_t kc, const float *a, const float *b,
                           float *c, size_t ldc, int add) {
    float t[4][8] = {{0}};
    for (size_t k = 0; k < kc; k++, a += 4, b += 8)
        for (int i = 0; i < 4; i++)
            for (int j = 0; j < 8; j++) t[i][j] += a[i] * b[j];
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 8; j++)
            c[i * ldc + j] = (add ? c[i * ldc + j] : 0.0f) + t[i][j];
}

/* Выводит список поддерживаемых этим CPU наборов инструкций. */
static void list_isas(void) {
    __builtin_cpu_init();
    if (__builtin_cpu_supports("avx512f")) puts("avx512");
    if (__builtin_cpu_supports("avx2") && __builtin_cpu_supports("fma")) puts("avx2");
    puts("generic");
}

/* Выбирает микроядро по поддержке CPU и переменной SGEMM_ISA. */
static isa_t select_isa(void) {
    const char *want = getenv("SGEMM_ISA");
    int any = !want || !*want;
    __builtin_cpu_init();
    if ((any || !strcmp(want, "avx512")) && __builtin_cpu_supports("avx512f"))
        return (isa_t){"avx512", 12, 32, kernel_avx512};
    if ((any || !strcmp(want, "avx2")) && __builtin_cpu_supports("avx2") &&
        __builtin_cpu_supports("fma"))
        return (isa_t){"avx2", 6, 16, kernel_avx2};
    if (any || !strcmp(want, "generic"))
        return (isa_t){"generic", 4, 8, kernel_generic};
    fprintf(stderr, "SGEMM_ISA=%s не поддерживается\n", want);
    exit(2);
}

static int last_threads = 1;
static size_t last_mc = MC_MAX;

/* Блочное умножение C = A*B с упаковкой панелей и распараллеливанием через OpenMP. */
static void sgemm_opt(size_t n, const float *a, const float *b, float *c) {
    isa_t isa = select_isa();
    size_t mr = isa.mr, nr = isa.nr;
    float *bp = xalloc(up(min(n, NC), nr) * KC * sizeof(float));

#pragma omp parallel
    {
        int actual = omp_get_num_threads();
        size_t mc_bal = up((n + (size_t)actual - 1) / (size_t)actual, mr);
        size_t mc = min(mc_bal, MC_MAX);
#pragma omp single
        {
            last_threads = actual;
            last_mc = mc;
        }
        float *ap = xalloc((size_t)MC_MAX * KC * sizeof(float));
        for (size_t jc = 0; jc < n; jc += NC) {
            size_t nc = min(NC, n - jc);
            for (size_t pc = 0; pc < n; pc += KC) {
                size_t kc = min(KC, n - pc);
#pragma omp for schedule(static)
                for (size_t j = 0; j < nc; j += nr)
                    pack_b(b + pc * n + jc + j, n, kc, min(nr, nc - j), nr, bp + j * kc);
#pragma omp for schedule(OMP_SCHED)
                for (size_t ic = 0; ic < n; ic += mc) {
                    size_t m = min(mc, n - ic);
                    pack_a(a + ic * n + pc, n, m, kc, mr, ap);
                    for (size_t j = 0; j < nc; j += nr)
                        for (size_t i = 0; i < m; i += mr) {
                            size_t h = min(mr, m - i), w = min(nr, nc - j);
                            float *dst = c + (ic + i) * n + jc + j;
                            if (h == mr && w == nr) {
                                isa.run(kc, ap + i * kc, bp + j * kc, dst, n, pc != 0);
                            } else {
                                float t[MR_MAX * NR_MAX];
                                isa.run(kc, ap + i * kc, bp + j * kc, t, nr, 0);
                                for (size_t y = 0; y < h; y++)
                                    for (size_t x = 0; x < w; x++)
                                        dst[y * n + x] = (pc ? dst[y * n + x] : 0.0f) + t[y * nr + x];
                            }
                        }
                }
            }
        }
        free(ap);
    }
    free(bp);
}

/* Наивное умножение в порядке циклов i-j-k. */
static void sgemm_ijk(size_t n, const float *a, const float *b, float *c) {
    for (size_t i = 0; i < n; i++)
        for (size_t j = 0; j < n; j++) {
            float s = 0;
            for (size_t k = 0; k < n; k++) s += a[i * n + k] * b[k * n + j];
            c[i * n + j] = s;
        }
}

/* Умножение в порядке циклов i-k-j с последовательным обходом B и C. */
static void sgemm_ikj(size_t n, const float *a, const float *b, float *c) {
    memset(c, 0, n * n * sizeof(float));
    for (size_t i = 0; i < n; i++)
        for (size_t k = 0; k < n; k++) {
            float x = a[i * n + k];
            for (size_t j = 0; j < n; j++) c[i * n + j] += x * b[k * n + j];
        }
}

/* Проверяет входы на NaN/Inf, считает нормы и решает, нужен ли сразу пересчёт в double. */
static int needs_double(size_t n, const float *a, const float *b, double *scale2) {
    float max_a = 0.0f, max_b = 0.0f;
    double aa = 0, bb = 0;
    for (size_t i = 0; i < n * n; i++) {
        if (!isfinite(a[i]) || !isfinite(b[i])) {
            fputs("nonfinite input\n", stderr);
            exit(1);
        }
        aa += (double)a[i] * a[i];
        bb += (double)b[i] * b[i];
        float abs_a = fabsf(a[i]), abs_b = fabsf(b[i]);
        if (abs_a > max_a) max_a = abs_a;
        if (abs_b > max_b) max_b = abs_b;
    }
    *scale2 = aa * bb;
    return n > 1000000 || (double)n * max_a * max_b > FLT_MAX / 2.0;
}

/* Грубо оценивает, укладывается ли ошибка float32 в допуск без пересчёта. */
static int certified(size_t n, const float *c, double scale2, int blocked) {
    double depth = blocked ? min(n, KC) + (n + KC - 1) / KC + 2 : n + 2;
    double bound = depth * FLT_EPSILON;
    double norm2 = 0;
    for (size_t i = 0; i < n * n; i++) norm2 += (double)c[i] * c[i];
    double tiny = 4.0 * n * n * FLT_TRUE_MIN;
    return isfinite(norm2) && 2 * (bound * bound * scale2 + tiny * tiny) * 10010.0 * 10010.0 < norm2;
}

/* Резервный расчёт с накоплением в double и проверкой погрешности округления в float32. */
static void sgemm_double(size_t n, const float *a, const float *b, float *c, int parallel) {
    double diff = 0, norm = 0;
#pragma omp parallel if(parallel) reduction(+:diff,norm)
    {
#pragma omp single
        last_threads = parallel ? omp_get_num_threads() : 1;
#pragma omp for
        for (size_t i = 0; i < n; i++) {
            for (size_t start = 0; start < n; start += KC) {
                double sums[KC] = {0};
                size_t width = min(n - start, KC);
                for (size_t k = 0; k < n; k++) {
                    double x = a[i * n + k];
                    for (size_t j = 0; j < width; j++)
                        sums[j] += x * (double)b[k * n + start + j];
                }
                for (size_t j = 0; j < width; j++) {
                    double sum = sums[j];
                    if (!(fabs(sum) <= FLT_MAX)) {
                        fprintf(stderr, "C[%zu,%zu] is outside the finite float32 range\n", i, start+j);
                        exit(1);
                    }
                    float value = (float)sum;
                    c[i*n + start+j] = value;
                    double d = sum - value;
                    diff += d*d;
                    norm += sum*sum;
                }
            }
        }
    }
    if (diff > 1e-8 * norm) {
        fputs("float32 rounding exceeds tolerance\n", stderr);
        exit(1);
    }
}

/* Сверяет, ссылаются ли два stat на один и тот же файл. */
static int same_file(struct stat a, struct stat b) {
    return a.st_dev == b.st_dev && a.st_ino == b.st_ino;
}

/* Компаратор для qsort по возрастанию double. */
static int cmp(const void *x, const void *y) {
    double a = *(const double *)x, b = *(const double *)y;
    return (a > b) - (a < b);
}

/* Читает A и B, делает прогрев и серию замеров выбранной версии SGEMM, сохраняет C. */
int main(int argc, char **argv) {
    const char *list_env = getenv("SGEMM_LIST_ISA");
    if ((list_env && strcmp(list_env, "1") == 0) ||
        (argc == 2 && strcmp(argv[1], "--list-isa") == 0)) {
        list_isas();
        return 0;
    }
    size_t n = argc == 5 ? dimension(argv[1]) : 0;
    if (!n) {
        fprintf(stderr, "usage: %s N A.bin B.bin C.bin\n", argv[0]);
        return 2;
    }
    struct stat sa = input_info(argv[2], n*n, 1), sb = input_info(argv[3], n*n, 1);
    float *a = xalloc(n * n * sizeof(float)), *b = xalloc(n * n * sizeof(float));
    float *c = xalloc(n * n * sizeof(float));
    read_matrix(argv[2], a, n * n, 1);
    read_matrix(argv[3], b, n * n, 1);

    const char *mode = getenv("SGEMM_MODE"), *r = getenv("SGEMM_REPS");
    const char *w = getenv("SGEMM_WARMUP");
    void (*fn)(size_t, const float *, const float *, float *) = sgemm_opt;
    if (mode && !strcmp(mode, "ijk")) fn = sgemm_ijk;
    if (mode && !strcmp(mode, "ikj")) fn = sgemm_ikj;
    uintmax_t count;
    int reps = r && decimal(r, 100, &count) && count ? (int)count : 1;
    int warmup = w && decimal(w, 10, &count) ? (int)count : 0;
    int direct = 0, retry = 0;
    const char *isa = fn == sgemm_opt ? select_isa().name : "-";
    const char *req_env = getenv("OMP_NUM_THREADS");
    const char *bind_env = getenv("OMP_PROC_BIND");
    const char *places_env = getenv("OMP_PLACES");
    int threads_req = fn == sgemm_opt ? omp_get_max_threads() : 1;
    if (fn == sgemm_opt && req_env && decimal(req_env, 100000, &count) && count)
        threads_req = (int)count;

    for (int k = 0; k < warmup; k++) {
        double scale2;
        int d = needs_double(n, a, b, &scale2);
        if (!d) fn(n, a, b, c);
        int rt = !d && !certified(n, c, scale2, fn == sgemm_opt);
        if (d || rt) sgemm_double(n, a, b, c, fn == sgemm_opt);
    }

    double t[100], raw[100];
    int actual_threads = 1, threads_varied = 0;
    for (int k = 0; k < reps; k++) {
        last_threads = 1;
        double s = omp_get_wtime();
        double scale2;
        direct = needs_double(n, a, b, &scale2);
        if (!direct) fn(n, a, b, c);
        retry = !direct && !certified(n, c, scale2, fn == sgemm_opt);
        if (direct || retry) sgemm_double(n, a, b, c, fn == sgemm_opt);
        t[k] = raw[k] = omp_get_wtime() - s;
        if (k == 0) actual_threads = last_threads;
        else if (last_threads != actual_threads) threads_varied = 1;
    }
    qsort(t, (size_t)reps, sizeof *t, cmp);
    double med = reps % 2 ? t[reps / 2] : (t[reps / 2 - 1] + t[reps / 2]) / 2;
    printf("mode=%s isa=%s n=%zu threads=%d threads_req=%d threads_varied=%d bind=%s places=%s sched=%s mc=%zu kc=%d nc=%d warmup=%d reps=%d unit=s median=%.6f min=%.6f max=%.6f gflops=%.2f path=%s recomputed=%d raw_s=",
           fn == sgemm_opt ? "opt" : mode, direct ? "-" : isa, n,
           fn == sgemm_opt ? actual_threads : 1,
           threads_req, threads_varied,
           bind_env && *bind_env ? bind_env : "-",
           places_env && *places_env ? places_env : "-",
           fn == sgemm_opt ? STR(OMP_SCHED) : "-",
           fn == sgemm_opt ? last_mc : 0, KC, NC,
           warmup, reps, med, t[0], t[reps - 1],
           2.0 * n * n * n / med / 1e9,
           direct || retry ? "double" : "float", retry);
    for (int k = 0; k < reps; k++) printf("%s%.6f", k ? "," : "", raw[k]);
    putchar('\n');

    int fd = open(argv[4], O_WRONLY | O_CREAT | O_NONBLOCK, 0666);
    struct stat sc;
    if (fd < 0 || fstat(fd, &sc)) {
        fprintf(stderr, "cannot write %s\n", argv[4]);
        return 1;
    }
    if (same_file(sa, sc) || same_file(sb, sc)) {
        fputs("output aliases input\n", stderr);
        close(fd);
        return 1;
    }
    FILE *f = fdopen(fd, "wb");
    int ok = f && !ftruncate(fd, 0) && fwrite(c, sizeof(float), n*n, f) == n*n;
    if (f && fclose(f)) ok = 0;
    if (!ok) {
        fprintf(stderr, "cannot write %s\n", argv[4]);
        return 1;
    }
    free(a); free(b); free(c);
    return 0;
}
