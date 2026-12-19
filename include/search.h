#ifndef CBL_SEARCH_H
#define CBL_SEARCH_H

#include <stddef.h>

/* Binary search in an ascending array. Returns the index of key, or -1 if it is absent. */
long bsearch_int(const int *a, size_t n, int key);

#endif
