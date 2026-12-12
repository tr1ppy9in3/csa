#include <stdint.h>
#include <stddef.h>

size_t lb_branchless(const int32_t *a, size_t n, int32_t key) {
    const int32_t *base = a;
    size_t len = n;
    while (len > 1) {
        size_t half = len >> 1;
        uint64_t bit = (uint64_t)((int64_t)base[half - 1] - (int64_t)key) >> 63;
        base += (half & (size_t)(-bit));
        len -= half;
    }
    return (size_t)(base - a) + (*base < key);
}

size_t lb_prefetch(const int32_t *a, size_t n, int32_t key) {
    const int32_t *base = a;
    size_t len = n;
    while (len > 2) {
        size_t half = len >> 1;
        size_t next_half = (len - half) >> 1;
        __builtin_prefetch(&base[next_half - 1], 0, 1);
        __builtin_prefetch(&base[half + next_half - 1], 0, 1);
        uint64_t bit = (uint64_t)((int64_t)base[half - 1] - (int64_t)key) >> 63;
        base += (half & (size_t)(-bit));
        len -= half;
    }
    if (len == 2) {
        base += (*base < key);
    }
    return (size_t)(base - a) + (*base < key);
}

void build_eytzinger(const int32_t *sorted, int32_t *eytz, size_t n, size_t *idx, size_t k) {
    if (k <= n) {
        build_eytzinger(sorted, eytz, n, idx, 2 * k);
        eytz[k] = sorted[(*idx)++];
        build_eytzinger(sorted, eytz, n, idx, 2 * k + 1);
    }
}

int32_t lb_eytzinger(const int32_t *eytz, size_t n, int32_t key) {
    size_t k = 1;
    while (k <= n) {
        size_t pk = k * 16;
        __builtin_prefetch(&eytz[(pk <= n) ? pk : 0], 0, 1);
        k = 2 * k + (size_t)(eytz[k] < key);
    }
    k >>= (__builtin_ctzll(~k) + 1);
    return (k > 0 && k <= n) ? eytz[k] : INT32_MAX;
}
