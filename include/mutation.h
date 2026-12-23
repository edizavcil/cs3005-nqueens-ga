#ifndef MUTATION_H
#define MUTATION_H
#include "types.h"

void mutate_swap(Individual *ind);        /* swaps two random positions */
void mutate_inversion(Individual *ind);   /* reverses a random segment */
int mutate(Individual *ind, MutationOp op, double prob);  /* applies op with probability prob
                                                              (per offspring); returns 1 if mutated
                                                              and sets conflicts = -1, else 0 */

#endif