#include "list.h"

#include <stdlib.h>

void list_init(list *l) {
    l->head = NULL;
    l->tail = NULL;
    l->len = 0;
}

static node *node_new(int value) {
    node *n = malloc(sizeof *n);
    if (n) {
        n->value = value;
        n->next = NULL;
    }
    return n;
}

int list_push_front(list *l, int value) {
    node *n = node_new(value);
    if (!n) {
        return -1;
    }
    n->next = l->head;
    l->head = n;
    if (!l->tail) {
        l->tail = n;
    }
    l->len++;
    return 0;
}

int list_push_back(list *l, int value) {
    node *n = node_new(value);
    if (!n) {
        return -1;
    }
    if (l->tail) {
        l->tail->next = n;
    } else {
        l->head = n;
    }
    l->tail = n;
    l->len++;
    return 0;
}

int list_contains(const list *l, int value) {
    for (const node *n = l->head; n; n = n->next) {
        if (n->value == value) {
            return 1;
        }
    }
    return 0;
}

int list_remove(list *l, int value) {
    node *prev = NULL;
    node **pp = &l->head;
    while (*pp) {
        node *cur = *pp;
        if (cur->value == value) {
            *pp = cur->next;
            if (l->tail == cur) {
                l->tail = prev;
            }
            free(cur);
            l->len--;
            return 1;
        }
        prev = cur;
        pp = &cur->next;
    }
    return 0;
}

int list_pop_front(list *l, int *out) {
    node *n = l->head;
    if (!n) {
        return 0;
    }
    if (out) {
        *out = n->value;
    }
    l->head = n->next;
    if (!l->head) {
        l->tail = NULL;
    }
    l->len--;
    free(n);
    return 1;
}

void list_free(list *l) {
    node *n = l->head;
    while (n) {
        node *next = n->next;
        free(n);
        n = next;
    }
    list_init(l);
}
