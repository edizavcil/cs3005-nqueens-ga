#include "population.h"
#include <stdlib.h>
#include "individual.h"
#include "fitness.h"
#include "selection.h"
#include "crossover.h"
#include "mutation.h"

int pop_create(Population *pop, int size, int n)
{
    int i;

    if (pop == NULL || size <= 0 || n <= 0) {
        return -1;
    }
    pop->members = malloc((size_t)size * sizeof(Individual));
    if (pop->members == NULL) {
        pop->size = 0;
        return -1;
    }
    for (i = 0; i < size; i++) {
        if (ind_create(&pop->members[i], n) != 0) {
            /* free the individuals created so far, then give up */
            while (--i >= 0) {
                ind_free(&pop->members[i]);
            }
            free(pop->members);
            pop->members = NULL;
            pop->size = 0;
            return -1;
        }
    }
    pop->size = size;
    pop->n = n;
    return 0;
}

void pop_free(Population *pop)
{
    int i;

    if (pop == NULL || pop->members == NULL) {
        return;
    }
    for (i = 0; i < pop->size; i++) {
        ind_free(&pop->members[i]);
    }
    free(pop->members);
    pop->members = NULL;
    pop->size = 0;
}

void pop_init_random(Population *pop)
{
    int i;

    for (i = 0; i < pop->size; i++) {
        ind_init_random(&pop->members[i]);
    }
}

void pop_evaluate(Population *pop, long *eval_count)
{
    int i;

    for (i = 0; i < pop->size; i++) {
        /* only new or modified individuals are evaluated */
        if (pop->members[i].conflicts == -1) {
            ind_evaluate(&pop->members[i], eval_count);
        }
    }
}

/* Orders by conflicts (ascending); ties are broken by comparing genes
   so that the order is identical on every platform (qsort is not stable). */
static int compare_individuals(const void *a, const void *b)
{
    const Individual *x = (const Individual *)a;
    const Individual *y = (const Individual *)b;
    int i;

    if (x->conflicts != y->conflicts) {
        return (x->conflicts > y->conflicts) - (x->conflicts < y->conflicts);
    }
    for (i = 0; i < x->n; i++) {
        if (x->genes[i] != y->genes[i]) {
            return (x->genes[i] > y->genes[i]) - (x->genes[i] < y->genes[i]);
        }
    }
    return 0;
}

void pop_sort(Population *pop)
{
    qsort(pop->members, (size_t)pop->size, sizeof(Individual), compare_individuals);
}

static int choose_parent(const Population *pop, const GAConfig *cfg)
{
    if (cfg->selection == SEL_TOURNAMENT) {
        return select_tournament(pop, cfg->tournament_size);
    }
    return select_rank(pop);
}

/* Precondition: pop is evaluated and sorted (best first).
   Builds the next generation in a separate population so that parent
   data is never overwritten while it is still needed. The best
   cfg->elite_count individuals are copied unchanged; the remaining
   places are filled with offspring (selection, crossover, mutation).
   On return pop holds the new generation, evaluated and sorted. */
int pop_next_generation(Population *pop, const GAConfig *cfg, long *eval_count)
{
    Population next;
    Individual tmp;
    int i, e, p1, p2;

    if (pop_create(&next, pop->size, pop->n) != 0) {
        return -1;
    }

    /* elitism: copy the best individuals unchanged */
    for (e = 0; e < cfg->elite_count && e < pop->size; e++) {
        ind_copy(&next.members[e], &pop->members[e]);
    }

    i = e;
    while (i < pop->size) {
        p1 = choose_parent(pop, cfg);
        p2 = choose_parent(pop, cfg);
        if (i + 1 < pop->size) {
            /* two free places: keep both children */
            crossover_ox(&pop->members[p1], &pop->members[p2],
                         &next.members[i], &next.members[i + 1],
                         cfg->crossover_prob);
            mutate(&next.members[i], cfg->mutation_op, cfg->mutation_prob);
            mutate(&next.members[i + 1], cfg->mutation_op, cfg->mutation_prob);
            i += 2;
        } else {
            /* one free place left (odd size): keep one child, discard the other */
            if (ind_create(&tmp, pop->n) != 0) {
                pop_free(&next);
                return -1;
            }
            crossover_ox(&pop->members[p1], &pop->members[p2],
                         &next.members[i], &tmp, cfg->crossover_prob);
            mutate(&next.members[i], cfg->mutation_op, cfg->mutation_prob);
            ind_free(&tmp);
            i += 1;
        }
    }

    pop_evaluate(&next, eval_count);
    pop_sort(&next);

    /* replace the old generation; ownership of the memory moves to pop */
    pop_free(pop);
    *pop = next;
    return 0;
}