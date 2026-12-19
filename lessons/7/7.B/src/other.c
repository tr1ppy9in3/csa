#include <stdint.h>
#include <stddef.h>

/* --- Тернарные --- */
int64_t bench_absdiff_tern(const int32_t *x, const int32_t *y, size_t n) {
    int64_t s = 0;
    for (size_t i = 0; i < n; i++) {
        s += (x[i] >= y[i]) ? (x[i] - y[i]) : (y[i] - x[i]);
    }
    return s;
}

int64_t bench_relu_tern(const int32_t *x, const int32_t *y, size_t n) {
    (void)y;
    int64_t s = 0;
    for (size_t i = 0; i < n; i++) {
        s += (x[i] >= 0) ? x[i] : 0;
    }
    return s;
}

int64_t bench_max_tern(const int32_t *x, const int32_t *y, size_t n) {
    int64_t s = 0;
    for (size_t i = 0; i < n; i++) {
        s += (x[i] > y[i]) ? x[i] : y[i];
    }
    return s;
}

/* --- Маска / битовая арифметика --- */
int64_t bench_absdiff_mask(const int32_t *x, const int32_t *y, size_t n) {
    int64_t s = 0;
    for (size_t i = 0; i < n; i++) {
        int32_t d = x[i] - y[i];
        int32_t m = d >> 31;
        s += (d ^ m) - m;
    }
    return s;
}

int64_t bench_relu_mask(const int32_t *x, const int32_t *y, size_t n) {
    (void)y;
    int64_t s = 0;
    for (size_t i = 0; i < n; i++) {
        int32_t v = x[i];
        int32_t m = v >> 31;
        s += v & ~m;
    }
    return s;
}

int64_t bench_max_mask(const int32_t *x, const int32_t *y, size_t n) {
    int64_t s = 0;
    for (size_t i = 0; i < n; i++) {
        int32_t d = x[i] - y[i];
        int32_t m = d >> 31;
        s += x[i] - (d & m);
    }
    return s;
}

/* --- Короткое замыкание (add_if_pos) --- */
__attribute__((noinline))
void add_sc_branchy(int *p, int a) {
    if (p != NULL && a > 0)
        *p += a;
}

__attribute__((noinline))
void add_sc_goto(int *p, int a) {
    if (!p) goto out;
    if (a <= 0) goto out;
    *p += a;
out:
    return;
}

__attribute__((noinline))
void add_sc_branchless(int *p, int a) {
    int dummy = 0;
    uintptr_t mask = -(uintptr_t)(p != NULL);
    int *dst = (int *)((mask & (uintptr_t)p) | (~mask & (uintptr_t)&dummy));
    int pos = a & ~(a >> 31);
    *dst += pos;
}
