#include "fitness.h"
#include <stdlib.h>

int count_conflicts(const int *genes, int n)
{
    int i, j, conflicts = 0;

    for (i = 0; i < n; i++) {
        for (j = i + 1; j < n; j++) {
            /* same diagonal: row distance equals column distance */
            if (abs(genes[i] - genes[j]) == j - i) {
                conflicts++;
            }
        }
    }
    return conflicts;
}

void ind_evaluate(Individual *ind, long *eval_count)
{
    ind->conflicts = count_conflicts(ind->genes, ind->n);
    if (eval_count != NULL) {
        (*eval_count)++;   /* every evaluation counts toward the budget */
    }
}