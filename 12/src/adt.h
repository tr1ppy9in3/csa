#ifndef ADT_H
#define ADT_H
#include <stddef.h>
#include <stdint.h>

typedef struct { int *data; size_t size, capacity; } vec;
void vec_init(vec *v);
void vec_free(vec *v);
int  vec_push(vec *v, int x);
int  vec_pop(vec *v, int *x);
int  vec_get(const vec *v, size_t i, int *x);

typedef struct node { int value; struct node *next; } node;
typedef struct { node *head; size_t size; } list;
int  list_push_front(list *l, int x);
int  list_pop_front(list *l, int *x);
void list_free(list *l);
void list_reverse(list *l);

typedef struct { int *data; size_t capacity, head, size; } ring;
int  ring_init(ring *q, size_t capacity);   /* capacity - степень двойки */
int  ring_push(ring *q, int x);
int  ring_pop(ring *q, int *x);
void ring_free(ring *q);

typedef struct hmap hmap;
hmap *hmap_new(void);
hmap *hmap_new_ex(size_t nbuckets, int allow_resize);
void  hmap_free(hmap *m);
int   hmap_put(hmap *m, uint64_t key, int value);
int   hmap_get(const hmap *m, uint64_t key, int *value);
int   hmap_remove(hmap *m, uint64_t key);
size_t hmap_size(const hmap *m);
size_t hmap_nbuckets(const hmap *m);
void  hmap_stats(const hmap *m, size_t *nonempty, size_t *maxchain);
#endif
