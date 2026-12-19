#include <stdint.h>
#include <stddef.h>

typedef struct {
    uint32_t price;
    uint32_t qty;
    uint8_t is_buy;
} Order;

/* 1. Подсчет 'a'..'z' через ветку/сравнения */
size_t count_lower_if(const unsigned char *s, size_t n) {
    size_t cnt = 0;
    for (size_t i = 0; i < n; i++) {
        unsigned char c = s[i];
        if (c >= 'a' && c <= 'z') {
            cnt++;
        }
    }
    return cnt;
}

/* 2. Заказы buy/sell в одном цикле с веткой */
uint64_t orders_branchy(const Order *o, size_t n, uint64_t *out_sell) {
    uint64_t buy_sum = 0, sell_sum = 0;
    for (size_t i = 0; i < n; i++) {
        uint64_t val = (uint64_t)o[i].price * o[i].qty;
        if (o[i].is_buy) {
            buy_sum += val + (val >> 6);
        } else {
            sell_sum += val - (val >> 7);
        }
    }
    *out_sell = sell_sum;
    return buy_sum;
}

/* 3a. Условный инкремент через if */
uint64_t inc_if(int32_t *a, const uint8_t *flag, size_t n) {
    uint64_t s = 0;
    for (size_t i = 0; i < n; i++) {
        int32_t v = a[i];
        if (flag[i]) v += 1;
        a[i] = v;
        s += (uint64_t)v;
    }
    return s;
}

/* 3b. Условное обнуление через if */
uint64_t zero_if(int32_t *a, const uint8_t *flag, size_t n) {
    uint64_t s = 0;
    for (size_t i = 0; i < n; i++) {
        int32_t v = a[i];
        if (flag[i]) v = 0;
        a[i] = v;
        s += (uint64_t)v;
    }
    return s;
}
