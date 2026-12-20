#include "search.h"

long bsearch_int(const int *a, size_t n, int key) {
    if (n == 0) {
        return -1;
    }
    size_t lo = 0;
    size_t hi = n - 1;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (a[mid] == key) {
            return (long)mid;
        }
        if (a[mid] < key) {
            lo = mid + 1;
        } else {
            hi = mid;
        }
    }
    return a[lo] == key ? (long)lo : -1;
}
