#include <stdint.h>
#include <stddef.h>

int64_t bench_absdiff_if(const int32_t *x, const int32_t *y, size_t n) {
    int64_t s = 0;
    for (size_t i = 0; i < n; i++) {
        int32_t d;
        if (x[i] >= y[i]) d = x[i] - y[i];
        else              d = y[i] - x[i];
        s += d;
    }
    return s;
}

int64_t bench_relu_if(const int32_t *x, const int32_t *y, size_t n) {
    (void)y;
    int64_t s = 0;
    for (size_t i = 0; i < n; i++) {
        int32_t v = x[i];
        if (v >= 0) s += v;
    }
    return s;
}

int64_t bench_max_if(const int32_t *x, const int32_t *y, size_t n) {
    int64_t s = 0;
    for (size_t i = 0; i < n; i++) {
        int32_t m;
        if (x[i] > y[i]) m = x[i];
        else             m = y[i];
        s += m;
    }
    return s;
}
