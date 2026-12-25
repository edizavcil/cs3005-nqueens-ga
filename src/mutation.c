#include "mutation.h"
#include "rng.h"

/* Swap mutation: picks two distinct positions uniformly at random
   and exchanges their values. */
void mutate_swap(Individual *ind)
{
    int n = ind->n;
    int i, j, tmp;

    if (n < 2) {
        return;
    }
    i = rng_int(n);
    do {
        j = rng_int(n);
    } while (j == i);
    tmp = ind->genes[i];
    ind->genes[i] = ind->genes[j];
    ind->genes[j] = tmp;
}

/* Inversion mutation: picks two distinct positions uniformly at
   random as segment endpoints (a < b) and reverses genes[a..b]. */
void mutate_inversion(Individual *ind)
{
    int n = ind->n;
    int a, b, tmp;

    if (n < 2) {
        return;
    }
    a = rng_int(n);
    do {
        b = rng_int(n);
    } while (b == a);
    if (a > b) {
        tmp = a;
        a = b;
        b = tmp;
    }
    while (a < b) {
        tmp = ind->genes[a];
        ind->genes[a] = ind->genes[b];
        ind->genes[b] = tmp;
        a++;
        b--;
    }
}

/* Mutation probability is defined per offspring: with probability
   prob the selected operator is applied once to this individual. */
int mutate(Individual *ind, MutationOp op, double prob)
{
    if (rng_double() < prob) {
        if (op == MUT_SWAP) {
            mutate_swap(ind);
        } else {
            mutate_inversion(ind);
        }
        ind->conflicts = -1;   /* genes changed: fitness must be recomputed */
        return 1;
    }
    return 0;
}