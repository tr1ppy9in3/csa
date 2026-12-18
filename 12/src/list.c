#include <stdlib.h>
#include "adt.h"
int list_push_front(list *l, int x) {
    node *n = malloc(sizeof *n);
    if (!n) return -1;
    n->value = x; n->next = l->head; l->head = n; l->size++;
    return 0;
}
int list_pop_front(list *l, int *x) {
    node *n = l->head;
    if (!n) return -1;
    *x = n->value; l->head = n->next; l->size--;
    free(n);
    return 0;
}
void list_free(list *l) {
    node *n = l->head;
    while (n) { node *nx = n->next; free(n); n = nx; }
    l->head = NULL; l->size = 0;
}
void list_reverse(list *l) {
    node *prev = NULL, *cur = l->head;
    while (cur) { node *nx = cur->next; cur->next = prev; prev = cur; cur = nx; }
    l->head = prev;
}
