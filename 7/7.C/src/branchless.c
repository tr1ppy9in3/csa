#include <stdint.h>
#include <stddef.h>

typedef struct {
    uint32_t price;
    uint32_t qty;
    uint8_t is_buy;
} Order;

/* 1a. Сравнения без ветки (тернарник/свертка -O2) */
size_t count_lower_cmp_o2(const unsigned char *s, size_t n) {
    size_t cnt = 0;
    for (size_t i = 0; i < n; i++) {
        cnt += (s[i] >= 'a' && s[i] <= 'z') ? 1u : 0u;
    }
    return cnt;
}

/* 1b. Таблица 256 байт */
size_t count_lower_lut(const unsigned char *s, size_t n, const uint8_t lut[256]) {
    size_t cnt = 0;
    for (size_t i = 0; i < n; i++) {
        cnt += lut[s[i]];
    }
    return cnt;
}

/* 2. Предварительное разбиение на 2 массива + однородная обработка */
uint64_t orders_partition(const Order *o, size_t n, Order *buys, Order *sells, uint64_t *out_sell) {
    size_t nb = 0, ns = 0;
    for (size_t i = 0; i < n; i++) {
        if (o[i].is_buy) buys[nb++] = o[i];
        else             sells[ns++] = o[i];
    }

    uint64_t buy_sum = 0;
    for (size_t i = 0; i < nb; i++) {
        uint64_t val = (uint64_t)buys[i].price * buys[i].qty;
        buy_sum += val + (val >> 6);
    }

    uint64_t sell_sum = 0;
    for (size_t i = 0; i < ns; i++) {
        uint64_t val = (uint64_t)sells[i].price * sells[i].qty;
        sell_sum += val - (val >> 7);
    }

    *out_sell = sell_sum;
    return buy_sum;
}

/* 3a. Условный инкремент через арифметику с 0/1 */
uint64_t inc_arith(int32_t *a, const uint8_t *flag, size_t n) {
    uint64_t s = 0;
    for (size_t i = 0; i < n; i++) {
        int32_t v = a[i] + (int32_t)flag[i];
        a[i] = v;
        s += (uint64_t)v;
    }
    return s;
}

/* 3b. Условное обнуление через арифметику с 0/1 */
uint64_t zero_arith(int32_t *a, const uint8_t *flag, size_t n) {
    uint64_t s = 0;
    for (size_t i = 0; i < n; i++) {
        int32_t v = a[i] * (1 - (int32_t)flag[i]);
        a[i] = v;
        s += (uint64_t)v;
    }
    return s;
}
