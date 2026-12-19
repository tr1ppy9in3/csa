#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "adt.h"
static double now(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec + t.tv_nsec * 1e-9; }
static int cmpd(const void *a, const void *b) { double x = *(const double *)a, y = *(const double *)b; return (x > y) - (x < y); }
static double median(double *v, int n) { qsort(v, n, sizeof(double), cmpd); return v[n / 2]; }
static uint64_t rng = 88172645463325252ULL;
static uint64_t xs(void) { rng ^= rng << 13; rng ^= rng >> 7; rng ^= rng << 17; return rng; }
#define R 9
static volatile long sink;

static void part_vec_list(void) {
    enum { N = 1000000, NF = 100000 };
    vec v; vec_init(&v);
    list l = {0}, ls = {0};
    for (int i = 0; i < N; i++) { vec_push(&v, i); list_push_front(&l, i); list_push_front(&ls, i); }

    node **p = malloc(N * sizeof *p); int k = 0;
    for (node *n = ls.head; n; n = n->next) p[k++] = n;
    for (int i = N - 1; i > 0; i--) { int j = (int)(xs() % (i + 1)); node *t = p[i]; p[i] = p[j]; p[j] = t; }
    for (int i = 0; i + 1 < N; i++) p[i]->next = p[i + 1];
    p[N - 1]->next = NULL; ls.head = p[0]; free(p);

    double t[R]; long s = 0;
    for (int r = 0; r < R; r++) { double a = now(); s = 0; for (size_t i = 0; i < v.size; i++) s += v.data[i]; t[r] = now() - a; sink = s; }
    printf("сумма 10^6 элементов, мс (медиана из %d):\n", R);
    printf("  vec            %8.3f\n", median(t, R) * 1e3);
    for (int r = 0; r < R; r++) { double a = now(); s = 0; for (node *n = l.head; n; n = n->next) s += n->value; t[r] = now() - a; sink = s; }
    printf("  list (по порядку аллокации) %8.3f\n", median(t, R) * 1e3);
    for (int r = 0; r < R; r++) { double a = now(); s = 0; for (node *n = ls.head; n; n = n->next) s += n->value; t[r] = now() - a; sink = s; }
    printf("  list (перемешан)            %8.3f\n", median(t, R) * 1e3);
    vec_free(&v); list_free(&l); list_free(&ls);

    printf("вставка %d элементов в начало, мс (медиана из %d):\n", NF, R);
    for (int r = 0; r < R; r++) {
        int *a = malloc(NF * sizeof(int)); size_t n = 0;
        double t0 = now();
        for (int i = 0; i < NF; i++) { memmove(a + 1, a, n * sizeof(int)); a[0] = i; n++; }
        t[r] = now() - t0; sink = a[0]; free(a);
    }
    printf("  vec (memmove)  %8.3f\n", median(t, R) * 1e3);
    for (int r = 0; r < R; r++) {
        list q = {0};
        double t0 = now();
        for (int i = 0; i < NF; i++) list_push_front(&q, i);
        t[r] = now() - t0; sink = q.head->value; list_free(&q);
    }
    printf("  list           %8.3f\n", median(t, R) * 1e3);
    for (int r = 0; r < R; r++) {
        vec q; vec_init(&q);
        double t0 = now();
        for (int i = 0; i < N; i++) vec_push(&q, i);
        t[r] = now() - t0; sink = q.size; vec_free(&q);
    }
    printf("для справки: vec_push в конец %d элементов, мс: %.3f\n", N, median(t, R) * 1e3);
}

static void part_hmap(void) {
    enum { N = 100000 };
    uint64_t *keys = malloc(N * sizeof *keys);
    for (int i = 0; i < N; i++) keys[i] = xs();
    size_t cfg[] = {1024, 16384, 131072, 1048576, 0};
    printf("hmap, %d случайных ключей, мс (медиана из %d)\n", N, R);
    printf("%-12s %-9s %-10s %-9s %-11s %-9s %-9s\n", "nbuckets", "load", "insert,мс", "get,мс", "коллизий", "ср.цепь*", "макс.цепь");
    for (int c = 0; c < 5; c++) {
        double ti[R], tg[R]; size_t ne = 0, mx = 0, nb = 0;
        for (int r = 0; r < R; r++) {
            hmap *m = cfg[c] ? hmap_new_ex(cfg[c], 0) : hmap_new();
            double a = now();
            for (int i = 0; i < N; i++) hmap_put(m, keys[i], i);
            ti[r] = now() - a;
            long s = 0; int v;
            a = now();
            for (int i = 0; i < N; i++) { hmap_get(m, keys[i], &v); s += v; }
            tg[r] = now() - a; sink = s;
            hmap_stats(m, &ne, &mx); nb = hmap_nbuckets(m);
            hmap_free(m);
        }

        if (cfg[c]) printf("%-12zu", nb); else printf("%-12s", "авто(0.7)");
        printf(" %-9.3f %-10.3f %-9.3f %-11zu %-9.2f %-9zu\n", (double)N / (double)nb,
               median(ti, R) * 1e3, median(tg, R) * 1e3, N - ne, (double)N / (double)ne, mx);

    }
    free(keys);
}
int main(void) { part_vec_list(); printf("\n"); part_hmap(); return 0; }
