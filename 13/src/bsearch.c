#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <time.h>
#include <stdint.h>
static double now(void) { struct timespec t; clock_gettime(CLOCK_MONOTONIC, &t); return t.tv_sec + t.tv_nsec * 1e-9; }
static uint64_t rng = 88172645463325252ULL;
static uint64_t xs(void) { rng ^= rng << 13; rng ^= rng >> 7; rng ^= rng << 17; return rng; }
static int cmpd(const void *a, const void *b) { double x = *(const double *)a, y = *(const double *)b; return (x > y) - (x < y); }

__attribute__((noinline, optimize("no-if-conversion", "no-if-conversion2")))
const int *lb_std(const int *a, int n, int x) {
    int lo = 0, hi = n;
    while (lo < hi) { int mid = lo + (hi - lo) / 2; if (a[mid] < x) lo = mid + 1; else hi = mid; }
    return a + lo;
}
__attribute__((noinline))
const int *lb_branchless(const int *a, int n, int x) {
    const int *base = a; int len = n;
    while (len > 1) { int half = len / 2; base += (base[half - 1] < x) ? half : 0; len -= half; }
    return base + (*base < x);
}
__attribute__((noinline))
const int *lb_eytzinger(const int *e, int n, int x) {
    size_t k = 1;
    while (k <= (size_t)n) { __builtin_prefetch(e + k * 16); k = 2 * k + (e[k] < x); }
    k >>= __builtin_ffsl((long)~k);
    return e + k;
}
static void eyt_fill(const int *a, int *e, size_t n, size_t *i, size_t k) {
    if (k <= n) { eyt_fill(a, e, n, i, 2 * k); e[k] = a[(*i)++]; eyt_fill(a, e, n, i, 2 * k + 1); }
}

static struct { int h; int *lvl[12]; } BT;
static void bt_free(void) { for (int l = 0; l <= BT.h; l++) free(BT.lvl[l]); BT.h = 0; }
static void bt_build(const int *a, int n) {
    size_t nb0 = ((size_t)n + 1 + 15) / 16;
    int *leaf = aligned_alloc(64, nb0 * 64);
    memcpy(leaf, a, (size_t)n * 4);
    for (size_t i = n; i < nb0 * 16; i++) leaf[i] = INT_MAX;
    BT.lvl[0] = leaf; BT.h = 0;
    size_t cnt = nb0, span = 1;
    while (cnt > 1) {
        size_t nodes = (cnt + 15) / 16;
        int *L = aligned_alloc(64, nodes * 64);
        for (size_t j = 0; j < nodes; j++)
            for (size_t i = 0; i < 16; i++) {
                size_t c = j * 16 + i;
                size_t last = (c + 1) * span; if (last > nb0) last = nb0;
                L[j * 16 + i] = c < cnt ? leaf[(last - 1) * 16 + 15] : INT_MAX;
            }
        BT.lvl[++BT.h] = L; cnt = nodes; span *= 16;
    }
}
__attribute__((noinline))
const int *lb_btree(const int *a, int n, int x) {
    (void)a; (void)n;
    size_t j = 0;
    for (int l = BT.h; l >= 1; l--) {
        const int *nd = BT.lvl[l] + j * 16; int c = 0;
        for (int t = 0; t < 16; t++) c += nd[t] < x;
        j = j * 16 + c;
    }
    const int *b = BT.lvl[0] + j * 16; int c = 0;
    for (int t = 0; t < 16; t++) c += b[t] < x;
    return b + c;
}
typedef const int *(*lbfn)(const int *, int, int);
static const char *names[] = {"build", "std", "branchless", "eytzinger", "btree"};

static int *prepare(int kind, const int *a, int n, lbfn *f) {
    if (kind == 2) { *f = lb_branchless; return NULL; }
    if (kind == 3) {
        int *e = aligned_alloc(64, (((size_t)n + 1) * 4 + 63) / 64 * 64);
        e[0] = INT_MAX; size_t i = 0; eyt_fill(a, e, n, &i, 1);
        *f = lb_eytzinger; return e;
    }
    if (kind == 4) { bt_build(a, n); *f = lb_btree; return NULL; }
    *f = lb_std; return NULL;
}
static void release(int kind, int *p) { if (kind == 3) free(p); if (kind == 4) bt_free(); }

static long runq(lbfn f, const int *arr, int n, const int *q, int nq, double *sec) {
    double t0 = now(); long s = 0;
    for (int i = 0; i < nq; i++) s += *f(arr, n, q[i]);
    *sec = now() - t0; return s;
}
int main(int argc, char **argv) {
    if (argc >= 5 && !strcmp(argv[1], "one")) {
        int kind = atoi(argv[2]), n = 1 << atoi(argv[3]), nq = atoi(argv[4]);
        int *a = aligned_alloc(64, ((size_t)n + 1) * 4 + 64);
        for (int i = 0; i < n; i++) a[i] = 2 * i + 1;
        a[n] = INT_MAX;
        int *q = malloc((size_t)(nq ? nq : 1) * 4);
        for (int i = 0; i < nq; i++) q[i] = (int)(xs() % (2 * (uint64_t)n));
        lbfn f; int *arr = prepare(kind ? kind : 1, a, n, &f);
        long s = 0; double sec = 0;
        if (nq) s = runq(f, arr ? arr : a, n, q, nq, &sec);
        printf("%s logn=%s nq=%d checksum=%ld\n", names[kind], argv[3], nq, s);
        return 0;
    }
    int NQ = 1000000;
    printf("# нс на запрос, медиана из 5 повторов, %d запросов\n", NQ);
    printf("log2n,n,std,branchless,eytzinger,btree\n");
    int *q = malloc((size_t)NQ * 4);
    for (int lg = 10; lg <= 26; lg++) {
        int n = 1 << lg;
        int *a = aligned_alloc(64, ((size_t)n + 1) * 4 + 64);
        for (int i = 0; i < n; i++) a[i] = 2 * i + 1;
        a[n] = INT_MAX;
        for (int i = 0; i < NQ; i++) q[i] = (int)(xs() % (2 * (uint64_t)n));
        double res[5]; long chk[5];
        for (int kind = 1; kind <= 4; kind++) {
            lbfn f; int *arr = prepare(kind, a, n, &f);
            double t[5];
            for (int r = 0; r < 5; r++) chk[kind] = runq(f, arr ? arr : a, n, q, NQ, &t[r]);
            qsort(t, 5, sizeof(double), cmpd);
            res[kind] = t[2] / NQ * 1e9;
            release(kind, arr);
        }
        for (int kind = 2; kind <= 4; kind++)
            if (chk[kind] != chk[1]) { fprintf(stderr, "ОШИБКА: %s даёт другой ответ при n=2^%d\n", names[kind], lg); return 1; }
        printf("%d,%d,%.1f,%.1f,%.1f,%.1f\n", lg, n, res[1], res[2], res[3], res[4]);
        fflush(stdout);
        free(a);
    }
    return 0;
}
