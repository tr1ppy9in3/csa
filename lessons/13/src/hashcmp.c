#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>
static double now(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec + t.tv_nsec * 1e-9; }
static uint64_t rng = 88172645463325252ULL;
static uint64_t xs(void) { rng ^= rng << 13; rng ^= rng >> 7; rng ^= rng << 17; return rng ? rng : 1; }
static int cmpd(const void *a, const void *b) { double x = *(const double *)a, y = *(const double *)b; return (x > y) - (x < y); }
static uint64_t mix(uint64_t x) { x += 0x9e3779b97f4a7c15ULL; x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL; x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL; return x ^ (x >> 31); }
#define CAP (1u << 20)
#define R 5
static volatile uint64_t sink;

typedef struct { uint64_t key; uint32_t val; } slot;
static slot *oa;
static void oa_put(uint64_t key, uint32_t v) {
    size_t i = mix(key) & (CAP - 1);
    while (oa[i].key && oa[i].key != key) i = (i + 1) & (CAP - 1);
    oa[i].key = key; oa[i].val = v;
}
static int oa_get(uint64_t key, uint32_t *v) {
    size_t i = mix(key) & (CAP - 1);
    while (oa[i].key) { if (oa[i].key == key) { *v = oa[i].val; return 1; } i = (i + 1) & (CAP - 1); }
    return 0;
}

typedef struct cn { uint64_t key; uint32_t val; struct cn *next; } cn;
static cn **ch;
static void ch_put(uint64_t key, uint32_t v) {
    size_t i = mix(key) & (CAP - 1);
    for (cn *n = ch[i]; n; n = n->next) if (n->key == key) { n->val = v; return; }
    cn *n = malloc(sizeof *n); n->key = key; n->val = v; n->next = ch[i]; ch[i] = n;
}
static int ch_get(uint64_t key, uint32_t *v) {
    for (cn *n = ch[mix(key) & (CAP - 1)]; n; n = n->next) if (n->key == key) { *v = n->val; return 1; }
    return 0;
}
static void ch_free(void) { for (size_t i = 0; i < CAP; i++) for (cn *n = ch[i]; n;) { cn *x = n->next; free(n); n = x; } }
static double med(double *t) { qsort(t, R, sizeof(double), cmpd); return t[R / 2]; }

int main(void) {
    printf("# нс на операцию, медиана из %d повторов; %u корзин/слотов; ключи случайные, порядок поиска перемешан\n", R, CAP);
    printf("%-8s %-6s %-10s %-10s %-10s\n", "таблица", "load", "insert", "get_hit", "get_miss");
    double loads[] = {0.5, 0.7, 0.9};
    for (int li = 0; li < 3; li++) {
        size_t N = (size_t)(CAP * loads[li]);
        uint64_t *keys = malloc(N * 8), *perm = malloc(N * 8), *miss = malloc(N * 8);
        for (size_t i = 0; i < N; i++) { keys[i] = xs(); miss[i] = xs(); perm[i] = keys[i]; }
        for (size_t i = N - 1; i > 0; i--) { size_t j = xs() % (i + 1); uint64_t t = perm[i]; perm[i] = perm[j]; perm[j] = t; }
        for (int kind = 0; kind < 2; kind++) {
            double ti[R], th[R], tm[R];
            for (int r = 0; r < R; r++) {
                if (kind == 0) oa = calloc(CAP, sizeof(slot)); else ch = calloc(CAP, sizeof(cn *));
                double a = now();
                for (size_t i = 0; i < N; i++) { if (kind == 0) oa_put(keys[i], (uint32_t)i); else ch_put(keys[i], (uint32_t)i); }
                ti[r] = now() - a;
                uint32_t v; uint64_t s = 0;
                a = now();
                for (size_t i = 0; i < N; i++) { s += (kind == 0 ? oa_get(perm[i], &v) : ch_get(perm[i], &v)) ? v : 0; }
                th[r] = now() - a;
                if (s == 0) puts("?");
                a = now();
                for (size_t i = 0; i < N; i++) { s += (kind == 0 ? oa_get(miss[i], &v) : ch_get(miss[i], &v)); }
                tm[r] = now() - a; sink = s;
                if (kind == 0) free(oa); else { ch_free(); free(ch); }
            }
            printf("%-8s %-6.2f %-10.1f %-10.1f %-10.1f\n", kind == 0 ? "открытая" : "цепочки", loads[li],
                   med(ti) / N * 1e9, med(th) / N * 1e9, med(tm) / N * 1e9);
            fflush(stdout);
        }
        free(keys); free(perm); free(miss);
    }
    return 0;
}
