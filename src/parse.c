#include "parse.h"

#include <stdlib.h>

int parse_port(const char *s) {
    if (!s) {
        return -1;
    }
    return atoi(s);
}
