#define _GNU_SOURCE
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <time.h>

#define BYTES (1ull << 30)
#define NODES (BYTES / 64)          // по одному узлу на кэш-линию
#define STEPS 3000000L

typedef struct { uint64_t next; char pad[56]; } node_t;

static double now(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + ts.tv_nsec * 1e-9;
}

static uint64_t rng_s = 88172645463325252ull;
static uint64_t rnd(void) {
    rng_s ^= rng_s << 13; rng_s ^= rng_s >> 7; rng_s ^= rng_s << 17;
    return rng_s;
}

static long anon_huge_kb(void) {
    FILE *f = fopen("/proc/self/smaps_rollup", "r");
    if (!f) return -1;
    char line[256]; long kb = -1;
    while (fgets(line, sizeof line, f))
        if (sscanf(line, "AnonHugePages: %ld kB", &kb) == 1) break;
    fclose(f);
    return kb;
}

static inline uint64_t chase(node_t *a, uint64_t *st, int m, long steps) {
    for (long i = 0; i < steps; i++)
        for (int j = 0; j < m; j++) st[j] = a[st[j]].next;
    uint64_t s = 0;
    for (int j = 0; j < m; j++) s += st[j];
    return s;
}
#define CASE(M) case M: return chase(a, st, M, steps)
static __attribute__((noinline)) uint64_t run(node_t *a, uint64_t *st, int m, long steps) {
    switch (m) {
        CASE(1); CASE(2); CASE(4); CASE(8); CASE(16); CASE(32);
    }
    return 0;
}

int main(int argc, char **argv) {
    int m = argc > 1 ? atoi(argv[1]) : 1;
    int huge = argc > 2 ? atoi(argv[2]) : 0;

    size_t len = BYTES + (2u << 20);
    char *raw = mmap(NULL, len, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (raw == MAP_FAILED) return 1;
    node_t *a = (node_t *)(((uintptr_t)raw + (2u << 20) - 1) & ~(uintptr_t)((2u << 20) - 1));
    madvise(a, BYTES, huge ? MADV_HUGEPAGE : MADV_NOHUGEPAGE);

    uint32_t *ord = malloc(NODES * sizeof(uint32_t));
    for (uint64_t i = 0; i < NODES; i++) ord[i] = (uint32_t)i;
    for (uint64_t i = NODES - 1; i > 0; i--) {
        uint64_t j = rnd() % (i + 1);
        uint32_t t = ord[i]; ord[i] = ord[j]; ord[j] = t;
    }
    for (uint64_t i = 0; i < NODES; i++) a[ord[i]].next = ord[(i + 1) % NODES];

    uint64_t st[32];
    double best = 1e30; uint64_t sink = 0;
    for (int r = 0; r < 9; r++) {
        for (int j = 0; j < m; j++) st[j] = ord[(uint64_t)j * (NODES / 32)];
        double t0 = now();
        sink ^= run(a, st, m, STEPS);
        double t = now() - t0;
        if (t < best) best = t;
    }
    double loads = (double)STEPS * m;
    printf("m=%-2d huge=%d  %7.2f нс/загрузку  %7.2f нс/шаг цепочки  %6.1f Мзагр/с  AnonHuge=%ld kB  (sink %llu)\n",
           m, huge, best * 1e9 / loads, best * 1e9 / STEPS, loads / best / 1e6,
           anon_huge_kb(), (unsigned long long)(sink & 1));
    return 0;
}
