#include "stats.h"

double stats_mean(const int *a, size_t n) {
    if (n == 0) {
        return 0.0;
    }
    double sum = 0.0;
    for (size_t i = 0; i < n; i++) {
        sum += a[i];
    }
    return sum / (double)n;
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
