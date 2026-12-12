#include <stdint.h>

static inline uint64_t rdtsc_v(void) {
    uint32_t lo, hi;
    __asm__ volatile("rdtsc" : "=a"(lo), "=d"(hi));
    return ((uint64_t)hi << 32) | lo;
}

static inline uint64_t rdtsc_nv(void) {
    uint32_t lo, hi;
    __asm__("rdtsc" : "=a"(lo), "=d"(hi));
    return ((uint64_t)hi << 32) | lo;
}

uint64_t two_reads_volatile(void) { return rdtsc_v() - rdtsc_v(); }
uint64_t two_reads_nonvolatile(void) { return rdtsc_nv() - rdtsc_nv(); }

void unused_nonvolatile(void) { (void)rdtsc_nv(); }
void unused_volatile(void) { (void)rdtsc_v(); }
