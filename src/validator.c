#include "validator.h"
#include <stdlib.h>

int is_permutation(const int *genes, int n)
{
    int i, *seen;

    if (genes == NULL || n <= 0) {
        return 0;
    }
    seen = calloc((size_t)n, sizeof(int));
    if (seen == NULL) {
        return 0;
    }
    for (i = 0; i < n; i++) {
        /* out of range or already used -> not a permutation */
        if (genes[i] < 0 || genes[i] >= n || seen[genes[i]]) {
            free(seen);
            return 0;
        }
        seen[genes[i]] = 1;
    }
    free(seen);
    return 1;
}

int validate_solution(const int *genes, int n)
{
    int i, j, d;

    /* range, duplicates, one queen per row and column */
    if (!is_permutation(genes, n)) {
        return 0;
    }
    /* diagonal check, written independently of fitness.c on purpose */
    for (i = 0; i < n; i++) {
        for (j = i + 1; j < n; j++) {
            d = genes[i] - genes[j];
            if (d < 0) {
                d = -d;
            }
            if (d == j - i) {
                return 0;
            }
        }
    }
    return 1;
}