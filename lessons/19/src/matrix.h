#ifndef MATRIX_H
#define MATRIX_H
#include <errno.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

/* Парсит десятичное беззнаковое число не больше limit. */
static inline int decimal(const char *s, uintmax_t limit, uintmax_t *v) {
    if (!*s || s[strspn(s, "0123456789")]) return 0;
    errno = 0;
    *v = strtoumax(s, NULL, 10);
    return !errno && *v <= limit;
}

/* Проверяет размер стороны матрицы n с учётом переполнения n*n*sizeof(float). */
static inline size_t dimension(const char *s) {
    uintmax_t n;
    if (!decimal(s, SIZE_MAX, &n) || !n || n > (SIZE_MAX - 63) / sizeof(float) / n)
        return 0;
    return (size_t)n;
}

/* Проверяет, что путь — обычный файл нужного размера, и возвращает его stat. */
static inline struct stat input_info(const char *path, size_t count, int status) {
    struct stat st;
    if (stat(path, &st) || !S_ISREG(st.st_mode) || (uintmax_t)st.st_size != count * sizeof(float)) {
        fprintf(stderr, "bad input: %s\n", path);
        exit(status);
    }
    return st;
}

/* Читает ровно count float'ов из файла и завершается со status при любой ошибке. */
static inline void read_matrix(const char *path, float *m, size_t count, int status) {
    FILE *f = fopen(path, "rb");
    int ok = f && fread(m, sizeof *m, count, f) == count && fgetc(f) == EOF && !ferror(f);
    if (f && fclose(f)) ok = 0;
    if (!ok) {
        fprintf(stderr, "bad input: %s\n", path);
        exit(status);
    }
}
#endif
