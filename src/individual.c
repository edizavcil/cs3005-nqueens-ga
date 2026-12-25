#include "individual.h"
#include <stdlib.h>
#include <string.h>
#include "rng.h"

int ind_create(Individual *ind, int n)
{
    if (ind == NULL || n <= 0) {
        return -1;
    }
    ind->genes = malloc((size_t)n * sizeof(int));
    if (ind->genes == NULL) {
        ind->n = 0;
        ind->conflicts = -1;
        return -1;
    }
    ind->n = n;
    ind->conflicts = -1;
    return 0;
}

void ind_free(Individual *ind)
{
    if (ind == NULL) {
        return;
    }
    free(ind->genes);
    ind->genes = NULL;   /* a second free(NULL) is harmless */
    ind->n = 0;
}

int ind_copy(Individual *dst, const Individual *src)
{
    if (dst == NULL || src == NULL || dst->genes == NULL ||
        src->genes == NULL || dst->n != src->n) {
        return -1;
    }
    /* deep copy: dst gets its own copy of the genes, never a shared pointer */
    memcpy(dst->genes, src->genes, (size_t)src->n * sizeof(int));
    dst->conflicts = src->conflicts;
    return 0;
}

void ind_init_random(Individual *ind)
{
    int i, j, tmp;

    /* start from the identity permutation 0, 1, ..., n-1 */
    for (i = 0; i < ind->n; i++) {
        ind->genes[i] = i;
    }
    /* Fisher-Yates shuffle: every permutation is equally likely */
    for (i = ind->n - 1; i > 0; i--) {
        j = rng_int(i + 1);
        tmp = ind->genes[i];
        ind->genes[i] = ind->genes[j];
        ind->genes[j] = tmp;
    }
    ind->conflicts = -1;
}