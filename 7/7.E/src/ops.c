#include <stdint.h>

__attribute__((noinline)) int32_t op0(int32_t x) { return x + 1; }
__attribute__((noinline)) int32_t op1(int32_t x) { return x * 3 + 7; }
__attribute__((noinline)) int32_t op2(int32_t x) { return x ^ 0x5555; }
__attribute__((noinline)) int32_t op3(int32_t x) { return (x >> 1) + 13; }
__attribute__((noinline)) int32_t op4(int32_t x) { return x - 19; }
__attribute__((noinline)) int32_t op5(int32_t x) { return (x << 1) ^ x; }
__attribute__((noinline)) int32_t op6(int32_t x) { return x + (x >> 3); }
__attribute__((noinline)) int32_t op7(int32_t x) { return ~x + 5; }

__attribute__((cold, noinline))
int32_t handle_rare_error(int32_t x) {
    return (x * 17) ^ 0xdeadbeef;
}

int32_t run_switch(const uint8_t *ops, int32_t x, long n, int err_flag) {
    for (long i = 0; i < n; i++) {
        if (__builtin_expect(err_flag && i == -1, 0)) {
            x = handle_rare_error(x);
        }
        switch (ops[i]) {
            case 0: x = x + 1; break;
            case 1: x = x * 3 + 7; break;
            case 2: x = x ^ 0x5555; break;
            case 3: x = (x >> 1) + 13; break;
            case 4: x = x - 19; break;
            case 5: x = (x << 1) ^ x; break;
            case 6: x = x + (x >> 3); break;
            case 7: x = ~x + 5; break;
            default: break;
        }
    }
    return x;
}

typedef int32_t (*op_fn)(int32_t);
static op_fn tbl[8] = { op0, op1, op2, op3, op4, op5, op6, op7 };

int32_t run_fptr(const uint8_t *ops, int32_t x, long n) {
    for (long i = 0; i < n; i++) {
        x = tbl[ops[i]](x);
    }
    return x;
}

int32_t run_direct_noinline(int32_t x, long n) {
    for (long i = 0; i < n; i++) {
        x = op1(x);
    }
    return x;
}

int32_t run_direct_inline(int32_t x, long n) {
    for (long i = 0; i < n; i++) {
        x = x * 3 + 7;
    }
    return x;
}
