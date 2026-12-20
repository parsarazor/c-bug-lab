#include "strbuf.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

void strbuf_init(strbuf *sb) {
    sb->data = NULL;
    sb->len = 0;
    sb->cap = 0;
}

int strbuf_append(strbuf *sb, const char *s) {
    size_t n = strlen(s);
    if (n >= SIZE_MAX - sb->len) {
        return -1;
    }
    size_t need = sb->len + n + 1;
    if (need > sb->cap) {
        size_t cap = sb->cap ? sb->cap : 16;
        while (cap < need) {
            if (cap > SIZE_MAX / 2) {
                cap = need;
                break;
            }
            cap *= 2;
        }
        char *p = realloc(sb->data, cap);
        if (!p) {
            return -1;
        }
        sb->data = p;
        sb->cap = cap;
    }
    memcpy(sb->data + sb->len, s, n + 1);
    sb->len += n;
    return 0;
}

const char *strbuf_cstr(const strbuf *sb) {
    return sb->data ? sb->data : "";
}

void strbuf_free(strbuf *sb) {
    free(sb->data);
    strbuf_init(sb);
}
