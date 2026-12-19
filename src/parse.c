#include "parse.h"

int parse_port(const char *s) {
    if (!s || *s == '\0') {
        return -1;
    }
    long value = 0;
    for (const unsigned char *p = (const unsigned char *)s; *p != '\0'; p++) {
        if (*p < '0' || *p > '9') {
            return -1;
        }
        value = value * 10 + (*p - '0');
        if (value > 65535) {
            return -1;
        }
    }
    return value >= 1 ? (int)value : -1;
}
