#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>
static double now(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec + t.tv_nsec * 1e-9; }
static uint64_t rng = 88172645463325252ULL;
static uint64_t xs(void) { rng ^= rng << 13; rng ^= rng >> 7; rng ^= rng << 17; return rng; }
static int cmpd(const void *a, const void *b) { double x = *(const double *)a, y = *(const double *)b; return (x > y) - (x < y); }
static int cmpu(const void *a, const void *b) { uint32_t x = *(const uint32_t *)a, y = *(const uint32_t *)b; return (x > y) - (x < y); }
static double med(double *t, int n) { qsort(t, n, sizeof(double), cmpd); return t[n / 2]; }
static volatile long sink;

static void radix(uint32_t *a, uint32_t *tmp, size_t n, int b) {
    int passes = (32 + b - 1) / b;
    size_t nb = (size_t)1 << b, mask = nb - 1;
    size_t *cnt = malloc(nb * sizeof(size_t));
    uint32_t *src = a, *dst = tmp;
    for (int p = 0; p < passes; p++) {
        int sh = p * b;
        memset(cnt, 0, nb * sizeof(size_t));
        for (size_t i = 0; i < n; i++) cnt[(src[i] >> sh) & mask]++;
        size_t s = 0; for (size_t i = 0; i < nb; i++) { size_t c = cnt[i]; cnt[i] = s; s += c; }
        for (size_t i = 0; i < n; i++) dst[cnt[(src[i] >> sh) & mask]++] = src[i];
        uint32_t *t = src; src = dst; dst = t;
    }
    if (src != a) memcpy(a, src, n * 4);
    free(cnt);
}
static void part_sort(void) {
    size_t sizes[] = {10000, 100000, 1000000, 10000000};
    printf("# сортировка uint32, мс, медиана из 5 (для 10^7 из 3); проходов: radix8=4, radix11=3, radix16=2\n");
    printf("%-10s %-10s %-10s %-10s %-10s\n", "n", "qsort", "radix8", "radix11", "radix16");
    for (int si = 0; si < 4; si++) {
        size_t n = sizes[si]; int reps = si == 3 ? 3 : 5;
        uint32_t *src = malloc(n * 4), *w = malloc(n * 4), *tmp = malloc(n * 4), *ref = malloc(n * 4);
        for (size_t i = 0; i < n; i++) src[i] = (uint32_t)xs();
        memcpy(ref, src, n * 4); qsort(ref, n, 4, cmpu);
        double res[4]; int bits[4] = {0, 8, 11, 16};
        for (int m = 0; m < 4; m++) {
            double t[5];
            for (int r = 0; r < reps; r++) {
                memcpy(w, src, n * 4);
                double a = now();
                if (m == 0) qsort(w, n, 4, cmpu); else radix(w, tmp, n, bits[m]);
                t[r] = now() - a;
                if (memcmp(w, ref, n * 4)) { fprintf(stderr, "ОШИБКА сортировки m=%d n=%zu\n", m, n); exit(1); }
            }
            res[m] = med(t, reps) * 1e3;
        }
        printf("%-10zu %-10.1f %-10.1f %-10.1f %-10.1f\n", n, res[0], res[1], res[2], res[3]);
        fflush(stdout);
        free(src); free(w); free(tmp); free(ref);
    }
}

static inline void net16(int *p) {
    int v[16];
    memcpy(v, p, sizeof v);
#define CS(i, j) do { int x_ = v[i], y_ = v[j]; v[i] = x_ < y_ ? x_ : y_; v[j] = x_ < y_ ? y_ : x_; } while (0)
#include "net16.h"
#undef CS
    memcpy(p, v, sizeof v);
}
static inline void ins16(int *a) {
    for (int i = 1; i < 16; i++) { int x = a[i], j = i - 1; while (j >= 0 && a[j] > x) { a[j + 1] = a[j]; j--; } a[j + 1] = x; }
}
static void part_net(void) {
    for (unsigned m = 0; m < 65536; m++) {
        int v[16]; for (int i = 0; i < 16; i++) v[i] = (m >> i) & 1;
        net16(v);
        for (int i = 1; i < 16; i++) if (v[i - 1] > v[i]) { fprintf(stderr, "ОШИБКА: сеть не сортирует %u\n", m); exit(1); }
    }
    enum { BL = 1 << 16 };
    int *src = malloc(BL * 64), *w = malloc(BL * 64), *ref = malloc(BL * 64);
    for (size_t i = 0; i < BL * 16; i++) src[i] = (int)(xs() >> 33);
    memcpy(ref, src, BL * 64);
    for (int b = 0; b < BL; b++) ins16(ref + b * 16);
    printf("# сортировка блоков по 16 int (%d блоков), нс на блок, медиана из 9\n", BL);
    for (int m = 0; m < 2; m++) {
        double t[9];
        for (int r = 0; r < 9; r++) {
            memcpy(w, src, BL * 64);
            double a = now();
            if (m == 0) for (int b = 0; b < BL; b++) ins16(w + b * 16);
            else for (int b = 0; b < BL; b++) net16(w + b * 16);
            t[r] = now() - a;
            if (memcmp(w, ref, BL * 64)) { fprintf(stderr, "ОШИБКА блоков m=%d\n", m); exit(1); }
        }
        printf("%-22s %.1f\n", m == 0 ? "вставками" : "сеть (63 min/max)", med(t, 9) / BL * 1e9);
    }
    sink = w[0];
}
int main(void) { part_sort(); printf("\n"); part_net(); return 0; }
