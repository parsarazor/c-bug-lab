#include <math.h>
#include <stdio.h>
#include <string.h>

#include "list.h"
#include "parse.h"
#include "search.h"
#include "stats.h"
#include "strbuf.h"

static int failures;
static int checks;

#define CHECK(cond)                                                       \
    do {                                                                  \
        checks++;                                                         \
        if (!(cond)) {                                                    \
            failures++;                                                   \
            fprintf(stderr, "%s:%d: CHECK failed: %s\n", __FILE__, __LINE__, #cond); \
        }                                                                 \
    } while (0)

static void test_strbuf(void) {
    strbuf sb;
    strbuf_init(&sb);
    CHECK(strcmp(strbuf_cstr(&sb), "") == 0);
    CHECK(strbuf_append(&sb, "hello") == 0);
    CHECK(strbuf_append(&sb, ", ") == 0);
    CHECK(strbuf_append(&sb, "world") == 0);
    CHECK(strcmp(strbuf_cstr(&sb), "hello, world") == 0);
    CHECK(sb.len == 12);
    CHECK(strbuf_append(&sb, " and a longer tail") == 0);
    CHECK(strcmp(strbuf_cstr(&sb), "hello, world and a longer tail") == 0);
    strbuf_free(&sb);
}

static void test_list(void) {
    list l;
    list_init(&l);
    CHECK(list_push_back(&l, 2) == 0);
    CHECK(list_push_back(&l, 3) == 0);
    CHECK(list_push_front(&l, 1) == 0);
    CHECK(l.len == 3);
    CHECK(l.head->value == 1 && l.tail->value == 3);
    CHECK(list_contains(&l, 2));
    CHECK(!list_contains(&l, 4));
    list_free(&l);
    CHECK(l.len == 0 && l.head == NULL);
}

static void test_stats(void) {
    int a[] = {2, 4, 6};
    CHECK(fabs(stats_mean(a, 3) - 4.0) < 1e-9);
    int b[] = {-5, 10, 3};
    CHECK(stats_max(b, 3) == 10);
}

static void test_search(void) {
    int a[] = {1, 3, 5, 7, 9};
    CHECK(bsearch_int(a, 5, 1) == 0);
    CHECK(bsearch_int(a, 5, 3) == 1);
    CHECK(bsearch_int(a, 5, 5) == 2);
    CHECK(bsearch_int(a, 5, 4) == -1);
}

static void test_parse(void) {
    CHECK(parse_port("1") == 1);
    CHECK(parse_port("443") == 443);
    CHECK(parse_port("8080") == 8080);
    CHECK(parse_port("65535") == 65535);
    CHECK(parse_port("080") == 80);

    CHECK(parse_port(NULL) == -1);
    CHECK(parse_port("") == -1);
    CHECK(parse_port("0") == -1);
    CHECK(parse_port("00") == -1);
    CHECK(parse_port("-1") == -1);
    CHECK(parse_port("-80") == -1);
    CHECK(parse_port("+80") == -1);
    CHECK(parse_port("abc") == -1);
    CHECK(parse_port("80x") == -1);
    CHECK(parse_port("x80") == -1);
    CHECK(parse_port(" 80") == -1);
    CHECK(parse_port("80 ") == -1);
    CHECK(parse_port("\t80") == -1);
    CHECK(parse_port("80\n") == -1);
    CHECK(parse_port("80.0") == -1);
    CHECK(parse_port("0x50") == -1);
    CHECK(parse_port("65536") == -1);
    CHECK(parse_port("70000") == -1);
    CHECK(parse_port("999999999999999999999999999999") == -1);
    CHECK(parse_port("000000000000000000000000000000080") == 80);
}

int main(void) {
    test_strbuf();
    test_list();
    test_stats();
    test_search();
    test_parse();
    printf("%d checks, %d failures\n", checks, failures);
    return failures ? 1 : 0;
}
