#include <stdio.h>
#include <stdlib.h>
#include "adt.h"
static int fails = 0;
#define CHECK(c) do { if (!(c)) { printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #c); fails++; } } while (0)

static void t_vec(void) {
    vec v; int x; vec_init(&v);
    CHECK(vec_pop(&v, &x) == -1);
    CHECK(vec_get(&v, 0, &x) == -1);
    vec_push(&v, 42);
    CHECK(vec_get(&v, 0, &x) == 0 && x == 42);
    CHECK(vec_get(&v, 1, &x) == -1);
    CHECK(vec_pop(&v, &x) == 0 && x == 42 && v.size == 0);
    for (int i = 0; i < 1000000; i++) CHECK(vec_push(&v, i) == 0);
    CHECK(v.size == 1000000 && v.capacity >= v.size && v.capacity <= 2 * v.size);
    CHECK(vec_get(&v, 999999, &x) == 0 && x == 999999);
    CHECK(vec_get(&v, 1000000, &x) == -1);
    vec_free(&v);
    CHECK(v.data == NULL && v.size == 0);
}
static void t_list(void) {
    list l = {0}; int x;
    CHECK(list_pop_front(&l, &x) == -1);
    list_reverse(&l);
    CHECK(l.head == NULL);
    list_push_front(&l, 7);
    list_reverse(&l);
    CHECK(l.size == 1 && list_pop_front(&l, &x) == 0 && x == 7);
    for (int i = 0; i < 1000; i++) list_push_front(&l, i);
    list_reverse(&l);
    for (int i = 0; i < 1000; i++) { CHECK(list_pop_front(&l, &x) == 0 && x == i); }
    CHECK(l.size == 0);
    for (int i = 0; i < 10; i++) list_push_front(&l, i);
    list_free(&l);
    CHECK(l.head == NULL && l.size == 0);
}
static void t_ring(void) {
    ring q; int x;
    CHECK(ring_init(&q, 3) == -1);
    CHECK(ring_init(&q, 0) == -1);
    CHECK(ring_init(&q, 8) == 0);
    CHECK(ring_pop(&q, &x) == -1);
    for (int i = 0; i < 8; i++) CHECK(ring_push(&q, i) == 0);
    CHECK(ring_push(&q, 99) == -1);
    for (int i = 0; i < 8; i++) CHECK(ring_pop(&q, &x) == 0 && x == i);

    long pushed = 0, popped = 0; size_t cap0 = q.capacity;
    for (long i = 0; i < 1000000; i++) {
        if (q.size < 5 && (i % 3 != 2)) { CHECK(ring_push(&q, (int)pushed) == 0); pushed++; }
        else if (q.size > 0) { CHECK(ring_pop(&q, &x) == 0 && x == (int)popped); popped++; }
    }
    while (q.size) { CHECK(ring_pop(&q, &x) == 0 && x == (int)popped); popped++; }
    CHECK(pushed == popped && pushed > 400000 && q.capacity == cap0);
    printf("ring: прошло %ld элементов, capacity %zu\n", pushed, q.capacity);
    ring_free(&q);
}
static void t_hmap(void) {
    hmap *m = hmap_new(); int v;
    CHECK(hmap_get(m, 1, &v) == -1 && hmap_remove(m, 1) == -1);
    hmap_put(m, 5, 50);
    CHECK(hmap_get(m, 5, &v) == 0 && v == 50);
    hmap_put(m, 5, 51);
    CHECK(hmap_get(m, 5, &v) == 0 && v == 51 && hmap_size(m) == 1);
    CHECK(hmap_remove(m, 5) == 0 && hmap_get(m, 5, &v) == -1 && hmap_size(m) == 0);
    for (uint64_t k = 0; k < 100000; k++) CHECK(hmap_put(m, k * 1000003ULL, (int)k) == 0);
    CHECK(hmap_size(m) == 100000);
    CHECK((double)hmap_size(m) <= 0.7 * (double)hmap_nbuckets(m));
    for (uint64_t k = 0; k < 100000; k++) CHECK(hmap_get(m, k * 1000003ULL, &v) == 0 && v == (int)k);
    for (uint64_t k = 0; k < 100000; k += 2) CHECK(hmap_remove(m, k * 1000003ULL) == 0);
    CHECK(hmap_size(m) == 50000);
    for (uint64_t k = 0; k < 100000; k++) CHECK((hmap_get(m, k * 1000003ULL, &v) == 0) == (k % 2 == 1));

    hmap *s = hmap_new_ex(1, 0);
    for (uint64_t k = 0; k < 5; k++) hmap_put(s, k, (int)k);
    size_t ne, mx; hmap_stats(s, &ne, &mx);
    CHECK(ne == 1 && mx == 5);
    CHECK(hmap_remove(s, 2) == 0 && hmap_remove(s, 4) == 0 && hmap_remove(s, 0) == 0);
    CHECK(hmap_get(s, 1, &v) == 0 && hmap_get(s, 3, &v) == 0 && hmap_size(s) == 2);
    hmap_free(s);
    hmap_free(m);
}
int main(void) {
    t_vec(); t_list(); t_ring(); t_hmap();
    if (fails) { printf("ПРОВАЛЕНО проверок: %d\n", fails); return 1; }
    printf("ВСЕ ПРОВЕРКИ ПРОШЛИ\n");
    return 0;
}
