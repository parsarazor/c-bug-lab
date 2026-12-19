#ifndef CBL_LIST_H
#define CBL_LIST_H

#include <stddef.h>

/* A singly linked list of ints. */
typedef struct node {
    int value;
    struct node *next;
} node;

typedef struct {
    node *head;
    node *tail;
    size_t len;
} list;

void list_init(list *l);
int list_push_front(list *l, int value);
int list_push_back(list *l, int value);
/* Returns 1 if value is in the list, 0 otherwise. */
int list_contains(const list *l, int value);
/* Removes the first node holding value. Returns 1 if one was removed, 0 otherwise. */
int list_remove(list *l, int value);
/* Pops the first value into *out. Returns 1 on success, 0 if the list is empty. */
int list_pop_front(list *l, int *out);
void list_free(list *l);

#endif
