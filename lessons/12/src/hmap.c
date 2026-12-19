#include <stdlib.h>
#include "adt.h"
typedef struct hnode { uint64_t key; int value; struct hnode *next; } hnode;
struct hmap { hnode **b; size_t nb, size; int allow_resize; };

static uint64_t mix(uint64_t x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}
hmap *hmap_new_ex(size_t nbuckets, int allow_resize) {
    if (nbuckets == 0 || (nbuckets & (nbuckets - 1)) != 0) return NULL;
    hmap *m = malloc(sizeof *m);
    if (!m) return NULL;
    m->b = calloc(nbuckets, sizeof(hnode *));
    if (!m->b) { free(m); return NULL; }
    m->nb = nbuckets; m->size = 0; m->allow_resize = allow_resize;
    return m;
}
hmap *hmap_new(void) { return hmap_new_ex(16, 1); }
void hmap_free(hmap *m) {
    if (!m) return;
    for (size_t i = 0; i < m->nb; i++)
        for (hnode *n = m->b[i]; n;) { hnode *nx = n->next; free(n); n = nx; }
    free(m->b); free(m);
}
static int grow(hmap *m) {
    size_t nn = m->nb * 2;
    hnode **nb = calloc(nn, sizeof(hnode *));
    if (!nb) return -1;
    for (size_t i = 0; i < m->nb; i++)
        for (hnode *n = m->b[i]; n;) {
            hnode *nx = n->next;
            size_t j = mix(n->key) & (nn - 1);
            n->next = nb[j]; nb[j] = n;
            n = nx;
        }
    free(m->b); m->b = nb; m->nb = nn;
    return 0;
}
int hmap_put(hmap *m, uint64_t key, int value) {
    size_t i = mix(key) & (m->nb - 1);
    for (hnode *n = m->b[i]; n; n = n->next)
        if (n->key == key) { n->value = value; return 0; }
    if (m->allow_resize && (double)(m->size + 1) > 0.7 * (double)m->nb) {
        if (grow(m) != 0) return -1;
        i = mix(key) & (m->nb - 1);
    }
    hnode *n = malloc(sizeof *n);
    if (!n) return -1;
    n->key = key; n->value = value; n->next = m->b[i]; m->b[i] = n; m->size++;
    return 0;
}
int hmap_get(const hmap *m, uint64_t key, int *value) {
    for (hnode *n = m->b[mix(key) & (m->nb - 1)]; n; n = n->next)
        if (n->key == key) { *value = n->value; return 0; }
    return -1;
}
int hmap_remove(hmap *m, uint64_t key) {
    hnode **pp = &m->b[mix(key) & (m->nb - 1)];
    for (; *pp; pp = &(*pp)->next)
        if ((*pp)->key == key) { hnode *d = *pp; *pp = d->next; free(d); m->size--; return 0; }
    return -1;
}
size_t hmap_size(const hmap *m) { return m->size; }
size_t hmap_nbuckets(const hmap *m) { return m->nb; }
void hmap_stats(const hmap *m, size_t *nonempty, size_t *maxchain) {
    size_t ne = 0, mx = 0;
    for (size_t i = 0; i < m->nb; i++) {
        size_t c = 0;
        for (hnode *n = m->b[i]; n; n = n->next) c++;
        if (c) ne++;
        if (c > mx) mx = c;
    }
    *nonempty = ne; *maxchain = mx;
}
