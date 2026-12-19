#ifndef CBL_STATS_H
#define CBL_STATS_H

#include <stddef.h>

/* Arithmetic mean of a[0..n-1]. Returns 0.0 for an empty array. */
double stats_mean(const int *a, size_t n);
/* Largest value in a[0..n-1]. n must be at least 1. */
int stats_max(const int *a, size_t n);

#endif
