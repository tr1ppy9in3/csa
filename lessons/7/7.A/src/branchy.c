#include <stdint.h>
#include <stddef.h>

uint64_t sum_branchy(const int *a, size_t n, int p) {
    uint64_t s = 0;
    for (size_t i = 0; i < n; i++) {
        if (a[i] < p) {
            s += (uint64_t)a[i];
        }
    }
    return s;
}
