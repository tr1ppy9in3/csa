#include <stdint.h>
#include <stdio.h>
#include <time.h>
#include <x86intrin.h>

static inline uint64_t my_rdtsc(void) {
    uint32_t lo, hi;
    __asm__ volatile("rdtsc" : "=a"(lo), "=d"(hi));
    return ((uint64_t)hi << 32) | lo;
}

static inline uint64_t rdtsc_fenced(void) {
    uint32_t lo, hi;
    __asm__ volatile("lfence\n\trdtsc\n\tlfence" : "=a"(lo), "=d"(hi) :: "memory");
    return ((uint64_t)hi << 32) | lo;
}

static inline uint64_t my_rdtscp(void) {
    uint32_t lo, hi, aux;
    __asm__ volatile("rdtscp" : "=a"(lo), "=d"(hi), "=c"(aux) :: "memory");
    return ((uint64_t)hi << 32) | lo;
}

static double now_ns(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec * 1e9 + ts.tv_nsec;
}

#define ITERS 100000000L
#define CHAIN 4096

static uint32_t next[CHAIN];

int main(void) {
    double t0 = now_ns();
    uint64_t c0 = my_rdtsc(), i0 = __rdtsc();
    while (now_ns() - t0 < 5e8) {}
    uint64_t c1 = my_rdtsc(), i1 = __rdtsc();
    double t1 = now_ns();
    printf("clock_gettime: %.0f ns\n", t1 - t0);
    printf("my_rdtsc:  %llu тиков -> %.3f ГГц\n", (unsigned long long)(c1 - c0), (c1 - c0) / (t1 - t0));
    printf("__rdtsc(): %llu тиков -> %.3f ГГц\n", (unsigned long long)(i1 - i0), (i1 - i0) / (t1 - t0));

    uint64_t best_plain = ~0ULL, best_fenced = ~0ULL, best_p = ~0ULL;
    for (int k = 0; k < 1000; k++) {
        uint64_t a = my_rdtsc(), b = my_rdtsc();
        if (b - a < best_plain) best_plain = b - a;
        a = rdtsc_fenced(); b = rdtsc_fenced();
        if (b - a < best_fenced) best_fenced = b - a;
        a = my_rdtscp(); b = my_rdtscp();
        if (b - a < best_p) best_p = b - a;
    }
    printf("пустой замер: rdtsc %llu, lfence+rdtsc %llu, rdtscp %llu тиков\n",
           (unsigned long long)best_plain, (unsigned long long)best_fenced, (unsigned long long)best_p);

    uint64_t s = rdtsc_fenced();
    double n0 = now_ns();
    for (long i = 0; i < ITERS; i++) __asm__ volatile("" ::: "memory");
    double n1 = now_ns();
    uint64_t e = rdtsc_fenced();
    printf("пустой цикл:   %.3f тиков TSC/итер, %.3f нс/итер\n", (double)(e - s) / ITERS, (n1 - n0) / ITERS);

    for (int i = 0; i < CHAIN; i++) next[i] = (i + 1) % CHAIN;
    uint32_t p = 0;
    s = rdtsc_fenced();
    n0 = now_ns();
    for (long i = 0; i < ITERS; i++) p = next[p];
    n1 = now_ns();
    e = rdtsc_fenced();
    printf("зависимые load: %.3f тиков TSC/итер, %.3f нс/итер (p = %u)\n", (double)(e - s) / ITERS, (n1 - n0) / ITERS, p);
    return 0;
}
