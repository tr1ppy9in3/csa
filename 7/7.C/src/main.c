#define _POSIX_C_SOURCE 200809L
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    uint32_t price;
    uint32_t qty;
    uint8_t is_buy;
} Order;

size_t count_lower_if(const unsigned char *s, size_t n);
size_t count_lower_cmp_o2(const unsigned char *s, size_t n);
size_t count_lower_lut(const unsigned char *s, size_t n, const uint8_t lut[256]);

uint64_t orders_branchy(const Order *o, size_t n, uint64_t *out_sell);
uint64_t orders_partition(const Order *o, size_t n, Order *buys, Order *sells, uint64_t *out_sell);

uint64_t inc_if(int32_t *a, const uint8_t *flag, size_t n);
uint64_t inc_arith(int32_t *a, const uint8_t *flag, size_t n);
uint64_t zero_if(int32_t *a, const uint8_t *flag, size_t n);
uint64_t zero_arith(int32_t *a, const uint8_t *flag, size_t n);

static volatile uint64_t sink;

static uint32_t xorshift32(uint32_t *st) {
    uint32_t x = *st;
    x ^= x << 13; x ^= x >> 17; x ^= x << 5;
    *st = x;
    return x;
}

static double now_sec(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec + (double)ts.tv_nsec * 1e-9;
}

static int cmp_double(const void *pa, const void *pb) {
    double a = *(const double *)pa, b = *(const double *)pb;
    return (a > b) - (a < b);
}

static double median7(double *t) {
    qsort(t, 7, sizeof(double), cmp_double);
    return t[3];
}

int main(int argc, char **argv) {
    size_t n = 500000;
    int reps = 20;

    if (argc >= 3 && strcmp(argv[1], "--perf-orders") == 0) {
        int part = (strcmp(argv[2], "partition") == 0);
        Order *o = malloc(n * sizeof(Order));
        Order *buys = malloc(n * sizeof(Order));
        Order *sells = malloc(n * sizeof(Order));
        uint32_t st = 12345u;
        for (size_t i = 0; i < n; i++) {
            o[i].price = (xorshift32(&st) % 1000u) + 1u;
            o[i].qty   = (xorshift32(&st) % 100u) + 1u;
            o[i].is_buy = (uint8_t)(xorshift32(&st) & 1u);
        }
        uint64_t acc = 0, s2 = 0;
        for (int r = 0; r < 100; r++) {
            acc ^= part ? orders_partition(o, n, buys, sells, &s2)
                        : orders_branchy(o, n, &s2);
            acc ^= s2;
        }
        sink = acc;
        free(o); free(buys); free(sells);
        return 0;
    }

    /* --- 1. Таблица 256 байт vs сравнения --- */
    uint8_t lut[256];
    for (int i = 0; i < 256; i++) lut[i] = (i >= 'a' && i <= 'z') ? 1 : 0;

    unsigned char *str_rand = malloc(n);
    unsigned char *str_pred = malloc(n);
    uint32_t st = 12345u;
    for (size_t i = 0; i < n; i++) {
        str_rand[i] = (unsigned char)(xorshift32(&st) & 127u); /* ASCII 0..127 */
        str_pred[i] = (unsigned char)('a' + (xorshift32(&st) % 26u)); /* всегда 'a'..'z' */
    }

    if (count_lower_if(str_rand, n) != count_lower_lut(str_rand, n, lut) ||
        count_lower_if(str_rand, n) != count_lower_cmp_o2(str_rand, n)) {
        fprintf(stderr, "MISMATCH lower\n"); return 1;
    }

    printf("=== 1. ASCII 'a'..'z' (ns/el) ===\n");
    for (int mode = 0; mode < 2; mode++) {
        const unsigned char *s = mode == 0 ? str_rand : str_pred;
        const char *name = mode == 0 ? "rand_ascii" : "all_lower";
        double t_if[7], t_o2[7], t_lut[7];
        for (int r = 0; r < 2; r++) sink ^= count_lower_if(s, n) ^ count_lower_cmp_o2(s, n) ^ count_lower_lut(s, n, lut);
        for (int k = 0; k < 7; k++) {
            double t0 = now_sec(); uint64_t a = 0;
            for (int r = 0; r < reps; r++) a ^= count_lower_if(s, n);
            sink = a; t_if[k] = (now_sec() - t0) * 1e9 / ((double)n * reps);

            t0 = now_sec(); a = 0;
            for (int r = 0; r < reps; r++) a ^= count_lower_cmp_o2(s, n);
            sink = a; t_o2[k] = (now_sec() - t0) * 1e9 / ((double)n * reps);

            t0 = now_sec(); a = 0;
            for (int r = 0; r < reps; r++) a ^= count_lower_lut(s, n, lut);
            sink = a; t_lut[k] = (now_sec() - t0) * 1e9 / ((double)n * reps);
        }
        printf("%-10s: cmp_if=%.4f  cmp_o2=%.4f  lut256=%.4f\n",
               name, median7(t_if), median7(t_o2), median7(t_lut));
    }

    /* --- 2. Разделение данных (buy/sell) --- */
    Order *o = malloc(n * sizeof(Order));
    Order *buys = malloc(n * sizeof(Order));
    Order *sells = malloc(n * sizeof(Order));
    st = 12345u;
    for (size_t i = 0; i < n; i++) {
        o[i].price = (xorshift32(&st) % 1000u) + 1u;
        o[i].qty   = (xorshift32(&st) % 100u) + 1u;
        o[i].is_buy = (uint8_t)(xorshift32(&st) & 1u);
    }
    uint64_t s1 = 0, s2 = 0;
    if (orders_branchy(o, n, &s1) != orders_partition(o, n, buys, sells, &s2) || s1 != s2) {
        fprintf(stderr, "MISMATCH orders\n"); return 1;
    }

    double t_ob[7], t_op[7];
    for (int r = 0; r < 2; r++) sink ^= orders_branchy(o, n, &s1) ^ orders_partition(o, n, buys, sells, &s2);
    for (int k = 0; k < 7; k++) {
        double t0 = now_sec(); uint64_t a = 0;
        for (int r = 0; r < reps; r++) { a ^= orders_branchy(o, n, &s1); a ^= s1; }
        sink = a; t_ob[k] = (now_sec() - t0) * 1e9 / ((double)n * reps);

        t0 = now_sec(); a = 0;
        for (int r = 0; r < reps; r++) { a ^= orders_partition(o, n, buys, sells, &s2); a ^= s2; }
        sink = a; t_op[k] = (now_sec() - t0) * 1e9 / ((double)n * reps);
    }
    printf("\n=== 2. Buy/Sell orders (ns/el) ===\n");
    printf("branchy_1pass=%.4f  partition_2pass=%.4f\n", median7(t_ob), median7(t_op));

    /* --- 3. Булевы флаги 0/1 --- */
    int32_t *base = malloc(n * sizeof(int32_t));
    int32_t *work = malloc(n * sizeof(int32_t));
    uint8_t *flag_rand = malloc(n);
    uint8_t *flag_pred = malloc(n);
    st = 12345u;
    for (size_t i = 0; i < n; i++) {
        base[i] = (int32_t)(xorshift32(&st) % 10000u);
        flag_rand[i] = (uint8_t)(xorshift32(&st) & 1u);
        flag_pred[i] = 1;
    }

    printf("\n=== 3. Boolean flags (ns/el) ===\n");
    for (int mode = 0; mode < 2; mode++) {
        const uint8_t *fl = mode == 0 ? flag_rand : flag_pred;
        const char *name = mode == 0 ? "rand_50_50" : "all_1";
        double t_iif[7], t_iar[7], t_zif[7], t_zar[7];

        for (int k = 0; k < 7; k++) {
            memcpy(work, base, n * sizeof(int32_t));
            double t0 = now_sec(); uint64_t a = 0;
            for (int r = 0; r < reps; r++) a ^= inc_if(work, fl, n);
            sink = a; t_iif[k] = (now_sec() - t0) * 1e9 / ((double)n * reps);

            memcpy(work, base, n * sizeof(int32_t));
            t0 = now_sec(); a = 0;
            for (int r = 0; r < reps; r++) a ^= inc_arith(work, fl, n);
            sink = a; t_iar[k] = (now_sec() - t0) * 1e9 / ((double)n * reps);

            memcpy(work, base, n * sizeof(int32_t));
            t0 = now_sec(); a = 0;
            for (int r = 0; r < reps; r++) a ^= zero_if(work, fl, n);
            sink = a; t_zif[k] = (now_sec() - t0) * 1e9 / ((double)n * reps);

            memcpy(work, base, n * sizeof(int32_t));
            t0 = now_sec(); a = 0;
            for (int r = 0; r < reps; r++) a ^= zero_arith(work, fl, n);
            sink = a; t_zar[k] = (now_sec() - t0) * 1e9 / ((double)n * reps);
        }
        printf("%-10s: inc_if=%.4f  inc_arith=%.4f | zero_if=%.4f  zero_arith=%.4f\n",
               name, median7(t_iif), median7(t_iar), median7(t_zif), median7(t_zar));
    }

    free(str_rand); free(str_pred);
    free(o); free(buys); free(sells);
    free(base); free(work); free(flag_rand); free(flag_pred);
    return 0;
}
