#include <math.h>
#include <limits.h>
#include "matrix.h"

/* Печатает сообщение в stderr и выходит с кодом 2. */
static void fail(const char *message) {
    fprintf(stderr, "%s\n", message);
    exit(2);
}

/* Выделяет буфер под c float'ов и читает матрицу из файла. */
static float *rd(const char *p, size_t c) {
    float *m = malloc(c * sizeof *m);
    if (!m) fail("out of memory");
    read_matrix(p, m, c, 2);
    return m;
}

/* Режимы gen (генерация тестовых матриц) и cmp (сверка C с эталоном в double). */
int main(int argc, char **argv) {
    size_t n = argc == 6 ? dimension(argv[2]) : 0;
    if (!n || (strcmp(argv[1], "gen") && strcmp(argv[1], "cmp")))
        fail("usage: check gen N KIND FILE SEED | check cmp N A B C");
    if (!strcmp(argv[1], "gen")) {
        uintmax_t seed;
        if (!decimal(argv[5], UINT_MAX, &seed) ||
            (strcmp(argv[3], "rand") && strcmp(argv[3], "eye") &&
             strcmp(argv[3], "zero") && strcmp(argv[3], "neg")))
            fail("usage: check gen N rand|eye|zero|neg FILE SEED");
        FILE *f = fopen(argv[4], "wb");
        if (!f) fail("cannot write");
        srand((unsigned)seed);
        for (size_t i = 0; i < n * n; i++) {
            float v = 2.0f * (float)rand() / (float)RAND_MAX - 1.0f;
            if (!strcmp(argv[3], "zero")) v = 0;
            if (!strcmp(argv[3], "eye")) v = i / n == i % n;
            if (!strcmp(argv[3], "neg")) v = -fabsf(v);
            if (fwrite(&v, sizeof v, 1, f) != 1) fail("cannot write");
        }
        if (fclose(f)) fail("cannot write");
        return 0;
    }
    for (int i = 3; i <= 5; i++) input_info(argv[i], n * n, 2);
    float *a = rd(argv[3], n * n), *b = rd(argv[4], n * n), *c = rd(argv[5], n * n);
    for (size_t i = 0; i < n * n; i++)
        if (!isfinite(a[i]) || !isfinite(b[i])) fail("nonfinite input");
    double diff = 0, norm = 0;
    size_t bad = 0;
#pragma omp parallel for reduction(+:diff, norm, bad)
    for (size_t i = 0; i < n; i++) {
        double *row = calloc(n, sizeof *row);
        if (!row) fail("out of memory");
        for (size_t k = 0; k < n; k++)
            for (size_t j = 0; j < n; j++)
                row[j] += (double)a[i * n + k] * b[k * n + j];
        for (size_t j = 0; j < n; j++) {
            double d = c[i * n + j] - row[j];
            diff += d * d;
            norm += row[j] * row[j];
            bad += !isfinite(c[i * n + j]);
        }
        free(row);
    }
    free(a); free(b); free(c);
    double error = norm ? sqrt(diff / norm) : (diff ? INFINITY : 0);
    printf("rel=%.17g nonfinite=%zu\n", error, bad);
    return bad != 0 || !(error <= 1e-4);
}
