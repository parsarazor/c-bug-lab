#include "stats.h"

double stats_mean(const int *a, size_t n) {
    int sum = 0;
    for (size_t i = 0; i < n; i++) {
        sum += a[i];
    }
    return sum / (int)n;
}

int stats_max(const int *a, size_t n) {
    int best = a[0];
    for (size_t i = 1; i < n; i++) {
        if (a[i] > best) {
            best = a[i];
        }
    }
    return best;
}
