#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>
static double now(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec + t.tv_nsec * 1e-9; }
static uint64_t rng = 88172645463325252ULL;
static uint64_t xs(void) { rng ^= rng << 13; rng ^= rng >> 7; rng ^= rng << 17; return rng; }
static int cmpd(const void *a, const void *b) { double x = *(const double *)a, y = *(const double *)b; return (x > y) - (x < y); }
typedef struct en { int to; struct en *next; } en;
static int n; static size_t m;
static int *off, *adj; static en **head, *pool_unused;
static long bfs_csr(int *dist, int *queue) {
    for (int i = 0; i < n; i++) dist[i] = -1;
    int qh = 0, qt = 0; queue[qt++] = 0; dist[0] = 0; long s = 0;
    while (qh < qt) { int u = queue[qh++]; s += dist[u];
        for (int e = off[u]; e < off[u + 1]; e++) { int v = adj[e]; if (dist[v] < 0) { dist[v] = dist[u] + 1; queue[qt++] = v; } } }
    return s * 1000003L + qt;
}
static long bfs_list(int *dist, int *queue) {
    for (int i = 0; i < n; i++) dist[i] = -1;
    int qh = 0, qt = 0; queue[qt++] = 0; dist[0] = 0; long s = 0;
    while (qh < qt) { int u = queue[qh++]; s += dist[u];
        for (en *e = head[u]; e; e = e->next) { int v = e->to; if (dist[v] < 0) { dist[v] = dist[u] + 1; queue[qt++] = v; } } }
    return s * 1000003L + qt;
}

int main(int argc, char **argv) {
    n = argc > 1 ? atoi(argv[1]) : 1000000; m = argc > 2 ? (size_t)atol(argv[2]) : 10000000;
    int mode = argc > 3 ? atoi(argv[3]) : 3, reps = argc > 4 ? atoi(argv[4]) : 5;
    int *es = malloc(m * 4), *ed = malloc(m * 4);
    for (size_t i = 0; i < m; i++) { es[i] = (int)(xs() % n); ed[i] = (int)(xs() % n); }
    int *dist = malloc((size_t)n * 4), *queue = malloc((size_t)n * 4);
    long chk[3] = {0, 0, 0}; double tm[3] = {0, 0, 0};
    for (int md = 1; md <= 2; md++) {
        if (!(mode & md)) continue;
        if (md == 1) {
            off = calloc((size_t)n + 1, 4); adj = malloc(m * 4);
            for (size_t i = 0; i < m; i++) off[es[i] + 1]++;
            for (int i = 0; i < n; i++) off[i + 1] += off[i];
            int *pos = malloc((size_t)n * 4); memcpy(pos, off, (size_t)n * 4);
            for (size_t i = 0; i < m; i++) adj[pos[es[i]]++] = ed[i];
            free(pos);
        } else {
            head = calloc((size_t)n, sizeof(en *));
            for (size_t i = 0; i < m; i++) { en *e = malloc(sizeof *e); e->to = ed[i]; e->next = head[es[i]]; head[es[i]] = e; }
        }
        double t[64]; int rr = reps > 64 ? 64 : reps;
        for (int r = 0; r < rr; r++) { double a = now(); chk[md] = md == 1 ? bfs_csr(dist, queue) : bfs_list(dist, queue); t[r] = now() - a; }
        if (rr) { qsort(t, rr, sizeof(double), cmpd); tm[md] = t[rr / 2]; }
    }
    printf("n=%d m=%zu\n", n, m);
    if ((mode & 1) && reps) printf("BFS CSR     %.1f мс  (checksum %ld)\n", tm[1] * 1e3, chk[1]);
    if ((mode & 2) && reps) printf("BFS списки  %.1f мс  (checksum %ld)\n", tm[2] * 1e3, chk[2]);
    if (mode == 3 && reps && chk[1] != chk[2]) { puts("ОШИБКА: результаты BFS не совпали"); return 1; }
    return 0;
}
