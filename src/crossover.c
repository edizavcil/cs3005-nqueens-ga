#include "crossover.h"
#include <stdlib.h>
#include <string.h>
#include "rng.h"

/* Builds one OX child: copies pa[a..b] unchanged, then fills the
   remaining positions (starting after b, wrapping around) with the
   values of pb in their order (also starting after b), skipping
   values already used. The result is always a valid permutation.
   Returns 0 on success, -1 if memory allocation fails. */
static int ox_child(const int *pa, const int *pb, int *child, int n, int a, int b)
{
    int *used = calloc((size_t)n, sizeof(int));
    int k, pos, value;

    if (used == NULL) {
        return -1;
    }
    for (k = a; k <= b; k++) {
        child[k] = pa[k];
        used[pa[k]] = 1;
    }
    pos = (b + 1) % n;
    for (k = 0; k < n; k++) {
        value = pb[(b + 1 + k) % n];
        if (!used[value]) {
            child[pos] = value;
            used[value] = 1;
            pos = (pos + 1) % n;
        }
    }
    free(used);
    return 0;
}

static void copy_genes(Individual *dst, const Individual *src)
{
    /* separate memory: changing the child never changes the parent */
    memcpy(dst->genes, src->genes, (size_t)src->n * sizeof(int));
}

void crossover_ox(const Individual *p1, const Individual *p2,
                  Individual *c1, Individual *c2, double prob)
{
    int n = p1->n;
    int a, b, tmp;

    if (rng_double() >= prob) {
        /* crossover skipped: children are copies of the parents */
        copy_genes(c1, p1);
        copy_genes(c2, p2);
    } else {
        /* two random cut points with a <= b */
        a = rng_int(n);
        b = rng_int(n);
        if (a > b) {
            tmp = a;
            a = b;
            b = tmp;
        }
        if (ox_child(p1->genes, p2->genes, c1->genes, n, a, b) != 0 ||
            ox_child(p2->genes, p1->genes, c2->genes, n, a, b) != 0) {
            /* allocation failure: fall back to copying the parents */
            copy_genes(c1, p1);
            copy_genes(c2, p2);
        }
    }
    c1->conflicts = -1;
    c2->conflicts = -1;
}