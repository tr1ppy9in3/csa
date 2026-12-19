#include <stdint.h>
#include <stddef.h>

uint64_t sum_ternary(const int *a, size_t n, int p) {
    uint64_t s = 0;
    for (size_t i = 0; i < n; i++) {
        s += (a[i] < p) ? (uint64_t)a[i] : 0ULL;
    }
    return s;
}

uint64_t sum_arith(const int *a, size_t n, int p) {
    uint64_t s = 0;
    for (size_t i = 0; i < n; i++) {
        s += (uint64_t)(a[i] < p) * (uint64_t)a[i];
    }
    return s;
}

uint64_t sum_all(const int *a, size_t n, int p) {
    (void)p;
    uint64_t s = 0;
    for (size_t i = 0; i < n; i++) {
        s += (uint64_t)a[i];
    }
    return s;
}
