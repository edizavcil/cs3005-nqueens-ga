#ifndef POPULATION_H
#define POPULATION_H
#include "types.h"

/* Functions returning int: 0 = success, -1 = error */

int pop_create(Population *pop, int size, int n);
void pop_free(Population *pop);
void pop_init_random(Population *pop);                     /* every member gets a random permutation */
void pop_evaluate(Population *pop, long *eval_count);      /* evaluates only members with conflicts == -1 */
void pop_sort(Population *pop);                            /* ascending by conflicts (best first) */
int pop_next_generation(Population *pop, const GAConfig *cfg, long *eval_count);
    /* keeps cfg->elite_count best, fills the rest with offspring
       (selection + crossover + mutation), handles odd sizes,
       evaluates new children, leaves pop sorted */

#endif