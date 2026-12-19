#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "list.h"
#include "parse.h"
#include "search.h"
#include "stats.h"
#include "strbuf.h"

static void usage(void) {
    fputs("usage: cbl <command> [args]\n"
          "  mean N...       mean of the numbers\n"
          "  max N...        largest number\n"
          "  find KEY N...   index of KEY in the ascending numbers, or -1\n"
          "  port STR        prints the port, or \"invalid\"\n"
          "  join WORD...    words joined with single spaces\n"
          "  remove X N...   the numbers without the first X\n"
          "  move X N...     the numbers with the first X moved to the end\n"
          "  drain N...      queues the numbers, then pops and prints them in order\n",
          stderr);
}

static int *parse_ints(int count, char **args) {
    int *a = calloc(count > 0 ? (size_t)count : 1, sizeof *a);
    if (!a) {
        perror("cbl");
        exit(1);
    }
    for (int i = 0; i < count; i++) {
        char *end;
        errno = 0;
        long v = strtol(args[i], &end, 10);
        if (errno || *end || end == args[i] || v < -2147483647L - 1 || v > 2147483647L) {
            fprintf(stderr, "cbl: not a number: %s\n", args[i]);
            exit(2);
        }
        a[i] = (int)v;
    }
    return a;
}

static void print_list(const list *l) {
    for (const node *n = l->head; n; n = n->next) {
        printf("%d%s", n->value, n->next ? " " : "");
    }
    putchar('\n');
}

static list list_from(int count, char **args) {
    int *a = parse_ints(count, args);
    list l;
    list_init(&l);
    for (int i = 0; i < count; i++) {
        if (list_push_back(&l, a[i]) != 0) {
            perror("cbl");
            exit(1);
        }
    }
    free(a);
    return l;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        usage();
        return 2;
    }
    const char *cmd = argv[1];
    int count = argc - 2;
    char **args = argv + 2;

    if (strcmp(cmd, "mean") == 0) {
        int *a = parse_ints(count, args);
        printf("%g\n", stats_mean(a, (size_t)count));
        free(a);
    } else if (strcmp(cmd, "max") == 0) {
        if (count < 1) {
            fputs("cbl: max needs at least one number\n", stderr);
            return 2;
        }
        int *a = parse_ints(count, args);
        printf("%d\n", stats_max(a, (size_t)count));
        free(a);
    } else if (strcmp(cmd, "find") == 0) {
        if (count < 1) {
            usage();
            return 2;
        }
        int *key = parse_ints(1, args);
        int *a = parse_ints(count - 1, args + 1);
        printf("%ld\n", bsearch_int(a, (size_t)(count - 1), *key));
        free(a);
        free(key);
    } else if (strcmp(cmd, "port") == 0) {
        if (count != 1) {
            usage();
            return 2;
        }
        int port = parse_port(args[0]);
        if (port < 0) {
            puts("invalid");
            return 1;
        }
        printf("%d\n", port);
    } else if (strcmp(cmd, "join") == 0) {
        strbuf sb;
        strbuf_init(&sb);
        for (int i = 0; i < count; i++) {
            if ((i > 0 && strbuf_append(&sb, " ") != 0) || strbuf_append(&sb, args[i]) != 0) {
                perror("cbl");
                return 1;
            }
        }
        puts(strbuf_cstr(&sb));
        strbuf_free(&sb);
    } else if (strcmp(cmd, "remove") == 0) {
        if (count < 1) {
            usage();
            return 2;
        }
        int *x = parse_ints(1, args);
        list l = list_from(count - 1, args + 1);
        list_remove(&l, *x);
        print_list(&l);
        list_free(&l);
        free(x);
    } else if (strcmp(cmd, "move") == 0) {
        if (count < 1) {
            usage();
            return 2;
        }
        int *x = parse_ints(1, args);
        list l = list_from(count - 1, args + 1);
        if (list_remove(&l, *x) && list_push_back(&l, *x) != 0) {
            perror("cbl");
            return 1;
        }
        print_list(&l);
        list_free(&l);
        free(x);
    } else if (strcmp(cmd, "drain") == 0) {
        list l = list_from(count, args);
        int v;
        while (list_pop_front(&l, &v)) {
            printf("%d\n", v);
        }
        list_free(&l);
    } else {
        usage();
        return 2;
    }
    return 0;
}
