#include <stdio.h>
#include <x86intrin.h>

static inline long add_c(long a, long b) { return a + b; }

static inline long add_asm(long a, long b) {
    __asm__("addq %1, %0" : "+r"(a) : "r"(b) : "cc");
    return a;
}

static inline long add_intrin(long a, long b) {
    unsigned long long r;
    _addcarry_u64(0, (unsigned long long)a, (unsigned long long)b, &r);
    return (long)r;
}

long const_c(void) { return add_c(2, 3); }
long const_asm(void) { return add_asm(2, 3); }
long const_intrin(void) { return add_intrin(2, 3); }

long zero_c(long x) { return add_c(x, 0); }
long zero_asm(long x) { return add_asm(x, 0); }

long sum_c(const long *a, int n) { long s = 0; for (int i = 0; i < n; i++) s = add_c(s, a[i]); return s; }
long sum_asm(const long *a, int n) { long s = 0; for (int i = 0; i < n; i++) s = add_asm(s, a[i]); return s; }
long sum_intrin(const long *a, int n) { long s = 0; for (int i = 0; i < n; i++) s = add_intrin(s, a[i]); return s; }

int main(void) {
    long a[8] = {1, -2, 3, -4, 5, -6, 7, -8};
    printf("%ld %ld %ld | %ld %ld | %ld %ld %ld\n", const_c(), const_asm(), const_intrin(),
           zero_c(7), zero_asm(7), sum_c(a, 8), sum_asm(a, 8), sum_intrin(a, 8));
    return 0;
}
