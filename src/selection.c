#include "selection.h"
#include "rng.h"

/* Tournament selection: draws k individuals uniformly at random
   (with replacement) and returns the one with the fewest conflicts.
   Weak individuals can still win when all k drawn are weak. */
int select_tournament(const Population *pop, int k)
{
    int best, i, candidate;

    if (k < 1) {
        k = 1;
    }
    best = rng_int(pop->size);
    for (i = 1; i < k; i++) {
        candidate = rng_int(pop->size);
        if (pop->members[candidate].conflicts < pop->members[best].conflicts) {
            best = candidate;
        }
    }
    return best;
}

/* Linear rank selection. Precondition: pop is sorted by conflicts,
   ascending (index 0 = best). The individual at rank i gets weight
   (size - i): the best gets size, the worst gets 1. Selection
   probability = weight / (size * (size + 1) / 2). Every individual
   keeps a non-zero chance of being selected. */
int select_rank(const Population *pop)
{
    int size = pop->size;
    int total = size * (size + 1) / 2;
    int r = rng_int(total);
    int cumulative = 0;
    int i;

    for (i = 0; i < size; i++) {
        cumulative += size - i;
        if (r < cumulative) {
            return i;
        }
    }
    return size - 1;   /* not reached; kept for safety */
}