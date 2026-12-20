#include <limits.h>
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

    /* Exact repro for issue #1: joined length of 16 */
    strbuf_init(&sb);
    CHECK(strbuf_append(&sb, "abcdefgh") == 0);
    CHECK(strbuf_append(&sb, " ") == 0);
    CHECK(strbuf_append(&sb, "abcdefg") == 0);
    CHECK(sb.len == 16);
    CHECK(sb.cap > sb.len);
    CHECK(strcmp(strbuf_cstr(&sb), "abcdefgh abcdefg") == 0);
    strbuf_free(&sb);

    /* Empty string append on fresh buffer */
    strbuf_init(&sb);
    CHECK(strbuf_append(&sb, "") == 0);
    CHECK(sb.len == 0);
    CHECK(strcmp(strbuf_cstr(&sb), "") == 0);
    strbuf_free(&sb);

    /* Incremental appends crossing capacity boundaries (16, 32, 64, 128) */
    strbuf_init(&sb);
    char expected[131];
    for (size_t i = 0; i < 130; i++) {
        char ch[2] = {(char)('a' + (i % 26)), '\0'};
        CHECK(strbuf_append(&sb, ch) == 0);
        expected[i] = ch[0];
        expected[i + 1] = '\0';
        CHECK(sb.len == i + 1);
        CHECK(sb.cap > sb.len);
        CHECK(strcmp(strbuf_cstr(&sb), expected) == 0);
    }
    strbuf_free(&sb);

    /* Single appends of exact power-of-two lengths and neighbors */
    const size_t lens[] = {15, 16, 17, 31, 32, 33, 63, 64, 65, 127, 128, 129};
    for (size_t i = 0; i < sizeof(lens) / sizeof(lens[0]); i++) {
        size_t len = lens[i];
        char buf[130];
        memset(buf, 'x', len);
        buf[len] = '\0';
        strbuf_init(&sb);
        CHECK(strbuf_append(&sb, buf) == 0);
        CHECK(sb.len == len);
        CHECK(sb.cap > sb.len);
        CHECK(strcmp(strbuf_cstr(&sb), buf) == 0);
        CHECK(strbuf_append(&sb, "") == 0);
        CHECK(sb.len == len);
        CHECK(strcmp(strbuf_cstr(&sb), buf) == 0);
        strbuf_free(&sb);
    }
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

static void check_list(const list *l, const int *expected, size_t count) {
    CHECK(l->len == count);
    if (count == 0) {
        CHECK(l->head == NULL && l->tail == NULL);
        return;
    }
    CHECK(l->head != NULL && l->tail != NULL);
    const node *n = l->head;
    const node *last = NULL;
    for (size_t i = 0; i < count; i++) {
        if (!n) {
            CHECK(n != NULL);
            return;
        }
        CHECK(n->value == expected[i]);
        last = n;
        n = n->next;
    }
    CHECK(n == NULL);
    CHECK(l->tail == last);
}

static void test_list_remove(void) {
    list l;
    list_init(&l);

    /* Empty list */
    CHECK(list_remove(&l, 1) == 0);
    check_list(&l, NULL, 0);

    /* Remove the only element, then push_back and push_front */
    CHECK(list_push_back(&l, 10) == 0);
    CHECK(list_remove(&l, 99) == 0);
    check_list(&l, (const int[]){10}, 1);
    CHECK(list_remove(&l, 10) == 1);
    check_list(&l, NULL, 0);
    CHECK(list_push_back(&l, 20) == 0);
    CHECK(list_push_front(&l, 10) == 0);
    check_list(&l, (const int[]){10, 20}, 2);
    list_free(&l);

    /* Remove the only element, then push_front */
    CHECK(list_push_back(&l, 10) == 0);
    CHECK(list_remove(&l, 10) == 1);
    check_list(&l, NULL, 0);
    CHECK(list_push_front(&l, 30) == 0);
    check_list(&l, (const int[]){30}, 1);
    list_free(&l);

    /* Remove first element and append (cbl move 1 1 2 3) */
    CHECK(list_push_back(&l, 1) == 0);
    CHECK(list_push_back(&l, 2) == 0);
    CHECK(list_push_back(&l, 3) == 0);
    CHECK(list_remove(&l, 1) == 1);
    check_list(&l, (const int[]){2, 3}, 2);
    CHECK(list_push_back(&l, 1) == 0);
    check_list(&l, (const int[]){2, 3, 1}, 3);
    list_free(&l);

    /* Remove middle element and append (cbl move 2 1 2 3) */
    CHECK(list_push_back(&l, 1) == 0);
    CHECK(list_push_back(&l, 2) == 0);
    CHECK(list_push_back(&l, 3) == 0);
    CHECK(list_remove(&l, 2) == 1);
    check_list(&l, (const int[]){1, 3}, 2);
    CHECK(list_push_back(&l, 2) == 0);
    check_list(&l, (const int[]){1, 3, 2}, 3);
    list_free(&l);

    /* Remove last element and append (cbl move 3 1 2 3) */
    CHECK(list_push_back(&l, 1) == 0);
    CHECK(list_push_back(&l, 2) == 0);
    CHECK(list_push_back(&l, 3) == 0);
    CHECK(list_remove(&l, 3) == 1);
    check_list(&l, (const int[]){1, 2}, 2);
    CHECK(list_push_back(&l, 3) == 0);
    check_list(&l, (const int[]){1, 2, 3}, 3);
    list_free(&l);

    /* Remove last element, then push_front and push_back */
    CHECK(list_push_back(&l, 1) == 0);
    CHECK(list_push_back(&l, 2) == 0);
    CHECK(list_remove(&l, 2) == 1);
    check_list(&l, (const int[]){1}, 1);
    CHECK(list_push_front(&l, 0) == 0);
    CHECK(list_push_back(&l, 3) == 0);
    check_list(&l, (const int[]){0, 1, 3}, 3);
    list_free(&l);

    /* Remove missing element from multi-element list */
    CHECK(list_push_back(&l, 1) == 0);
    CHECK(list_push_back(&l, 2) == 0);
    CHECK(list_push_back(&l, 3) == 0);
    CHECK(list_remove(&l, 4) == 0);
    check_list(&l, (const int[]){1, 2, 3}, 3);
    list_free(&l);

    /* Duplicate values: remove only the first match */
    CHECK(list_push_back(&l, 1) == 0);
    CHECK(list_push_back(&l, 2) == 0);
    CHECK(list_push_back(&l, 1) == 0);
    CHECK(list_remove(&l, 1) == 1);
    check_list(&l, (const int[]){2, 1}, 2);
    list_free(&l);

    CHECK(list_push_back(&l, 1) == 0);
    CHECK(list_push_back(&l, 2) == 0);
    CHECK(list_push_back(&l, 2) == 0);
    CHECK(list_remove(&l, 2) == 1);
    check_list(&l, (const int[]){1, 2}, 2);
    CHECK(list_remove(&l, 2) == 1);
    check_list(&l, (const int[]){1}, 1);
    list_free(&l);
}

static void test_list_pop_front(void) {
    list l;
    int v = -1;
    list_init(&l);

    /* Empty list leaves out unchanged */
    CHECK(list_pop_front(&l, &v) == 0);
    CHECK(v == -1);
    check_list(&l, NULL, 0);

    /* Pop multiple elements in order, then empty list */
    CHECK(list_push_back(&l, 1) == 0);
    CHECK(list_push_back(&l, 2) == 0);
    CHECK(list_push_back(&l, 3) == 0);
    CHECK(list_pop_front(&l, &v) == 1 && v == 1);
    check_list(&l, (const int[]){2, 3}, 2);
    CHECK(list_pop_front(&l, &v) == 1 && v == 2);
    check_list(&l, (const int[]){3}, 1);
    CHECK(list_pop_front(&l, &v) == 1 && v == 3);
    check_list(&l, NULL, 0);
    CHECK(list_pop_front(&l, &v) == 0);
    CHECK(v == 3);
    check_list(&l, NULL, 0);

    /* Pop with NULL out pointer, then push again */
    CHECK(list_push_back(&l, 10) == 0);
    CHECK(list_pop_front(&l, NULL) == 1);
    check_list(&l, NULL, 0);
    CHECK(list_push_back(&l, 20) == 0);
    check_list(&l, (const int[]){20}, 1);
    list_free(&l);
}

static void test_stats(void) {
    int a[] = {2, 4, 6};
    CHECK(fabs(stats_mean(a, 3) - 4.0) < 1e-9);
    CHECK(stats_mean(NULL, 0) == 0.0);
    CHECK(stats_mean(a, 0) == 0.0);

    int frac[] = {1, 2};
    CHECK(fabs(stats_mean(frac, 2) - 1.5) < 1e-9);
    int neg_frac[] = {-1, -2};
    CHECK(fabs(stats_mean(neg_frac, 2) - (-1.5)) < 1e-9);
    int thirds[] = {1, 2, 2};
    CHECK(fabs(stats_mean(thirds, 3) - (5.0 / 3.0)) < 1e-9);
    int single[] = {-5};
    CHECK(fabs(stats_mean(single, 1) - (-5.0)) < 1e-9);

    int hi_one[] = {INT_MAX, 1};
    CHECK(fabs(stats_mean(hi_one, 2) - 1073741824.0) < 1e-9);
    int hi_two[] = {INT_MAX, INT_MAX};
    CHECK(fabs(stats_mean(hi_two, 2) - (double)INT_MAX) < 1e-9);
    int lo_one[] = {INT_MIN, -1};
    CHECK(fabs(stats_mean(lo_one, 2) - (-1073741824.5)) < 1e-9);
    int lo_two[] = {INT_MIN, INT_MIN};
    CHECK(fabs(stats_mean(lo_two, 2) - (double)INT_MIN) < 1e-9);
    int extremes[] = {INT_MAX, INT_MIN};
    CHECK(fabs(stats_mean(extremes, 2) - (-0.5)) < 1e-9);
    int many_hi[] = {INT_MAX, INT_MAX, INT_MAX, 1};
    CHECK(fabs(stats_mean(many_hi, 4) - 1610612735.5) < 1e-9);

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
    test_list_remove();
    test_list_pop_front();
    test_stats();
    test_search();
    test_parse();
    printf("%d checks, %d failures\n", checks, failures);
    return failures ? 1 : 0;
}
