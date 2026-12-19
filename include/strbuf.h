#ifndef CBL_STRBUF_H
#define CBL_STRBUF_H

#include <stddef.h>

/* A growable, NUL-terminated string buffer. */
typedef struct {
    char *data;
    size_t len;
    size_t cap;
} strbuf;

void strbuf_init(strbuf *sb);
/* Appends s. Returns 0 on success, -1 if memory runs out. */
int strbuf_append(strbuf *sb, const char *s);
/* Always returns a valid C string (empty when nothing was appended). */
const char *strbuf_cstr(const strbuf *sb);
void strbuf_free(strbuf *sb);

#endif
