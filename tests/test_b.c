#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "types.h"
#include "rng.h"
#include "individual.h"
#include "validator.h"
#include "crossover.h"
#include "mutation.h"
#include "population.h"

static int passed = 0, failed = 0;
#define CHECK(cond, name) do { \
    if (cond) { printf("PASS: %s\n", name); passed++; } \
    else      { printf("FAIL: %s\n", name); failed++; } \
} while (0)

/* returns 1 if pop contains an individual with exactly these genes */
static int pop_contains(const Population *pop, const int *genes)
{
    int i;
    for (i = 0; i < pop->size; i++) {
        if (memcmp(pop->members[i].genes, genes, (size_t)pop->n * sizeof(int)) == 0) {
            return 1;
        }
    }
    return 0;
}

static void set_test_config(GAConfig *cfg, int n, int pop_size, int elite)
{
    memset(cfg, 0, sizeof(*cfg));
    cfg->n = n;
    cfg->pop_size = pop_size;
    cfg->selection = SEL_TOURNAMENT;
    cfg->tournament_size = 3;
    cfg->crossover_prob = 0.9;
    cfg->mutation_op = MUT_SWAP;
    cfg->mutation_prob = 0.1;
    cfg->elite_count = elite;
}

static void test_crossover_permutations(void)
{
    Individual p1, p2, c1, c2;
    int t, ok = 1;

    ind_create(&p1, 8); ind_create(&p2, 8);
    ind_create(&c1, 8); ind_create(&c2, 8);
    for (t = 0; t < 1000; t++) {
        ind_init_random(&p1);
        ind_init_random(&p2);
        crossover_ox(&p1, &p2, &c1, &c2, 1.0);
        if (!is_permutation(c1.genes, 8) || !is_permutation(c2.genes, 8)) {
            ok = 0;
        }
    }
    CHECK(ok, "Test 6: crossover always generates permutations (1000 trials)");
    ind_free(&p1); ind_free(&p2); ind_free(&c1); ind_free(&c2);
}

static void test_mutation_permutations(void)
{
    Individual ind;
    int t, ok_swap = 1, ok_inv = 1;

    ind_create(&ind, 8);
    for (t = 0; t < 1000; t++) {
        ind_init_random(&ind);
        mutate(&ind, MUT_SWAP, 1.0);
        if (!is_permutation(ind.genes, 8)) ok_swap = 0;

        ind_init_random(&ind);
        mutate(&ind, MUT_INVERSION, 1.0);
        if (!is_permutation(ind.genes, 8)) ok_inv = 0;
    }
    CHECK(ok_swap, "Test 7a: swap mutation preserves permutation (1000 trials)");
    CHECK(ok_inv, "Test 7b: inversion mutation preserves permutation (1000 trials)");
    ind_free(&ind);
}

static void test_mutation_zero(void)
{
    Individual ind, before;
    int t, ok = 1;

    ind_create(&ind, 8);
    ind_create(&before, 8);
    for (t = 0; t < 1000; t++) {
        ind_init_random(&ind);
        ind_copy(&before, &ind);
        if (mutate(&ind, MUT_SWAP, 0.0) != 0 ||
            memcmp(ind.genes, before.genes, 8 * sizeof(int)) != 0) {
            ok = 0;
        }
    }
    CHECK(ok, "Test 8: mutation probability 0 leaves individual unchanged");
    ind_free(&ind); ind_free(&before);
}

static void test_crossover_zero(void)
{
    Individual p1, p2, c1, c2;
    int i;

    ind_create(&p1, 8); ind_create(&p2, 8);
    ind_create(&c1, 8); ind_create(&c2, 8);
    for (i = 0; i < 8; i++) {
        p1.genes[i] = i;
        p2.genes[i] = 7 - i;
    }
    crossover_ox(&p1, &p2, &c1, &c2, 0.0);
    CHECK(memcmp(c1.genes, p1.genes, 8 * sizeof(int)) == 0 &&
          memcmp(c2.genes, p2.genes, 8 * sizeof(int)) == 0,
          "Test 9a: crossover probability 0 copies parents");
    c1.genes[0] = 99;
    CHECK(p1.genes[0] == 0, "Test 9b: changing a child does not change its parent");
    ind_free(&p1); ind_free(&p2); ind_free(&c1); ind_free(&c2);
}

static void test_odd_population(void)
{
    Population pop;
    GAConfig cfg;
    long evals = 0;
    int i, ok = 1;

    set_test_config(&cfg, 8, 11, 1);
    if (pop_create(&pop, 11, 8) != 0) {
        CHECK(0, "Test 10: pop_create failed");
        return;
    }
    pop_init_random(&pop);
    pop_evaluate(&pop, &evals);
    pop_sort(&pop);
    if (pop_next_generation(&pop, &cfg, &evals) != 0) {
        CHECK(0, "Test 10: pop_next_generation failed");
        pop_free(&pop);
        return;
    }
    for (i = 0; i < pop.size; i++) {
        if (!is_permutation(pop.members[i].genes, 8)) ok = 0;
    }
    CHECK(pop.size == 11 && ok, "Test 10: odd population size (11) handled correctly");
    pop_free(&pop);
}

static void test_elitism(void)
{
    Population pop;
    GAConfig cfg;
    long evals = 0;
    int elite0[8], elite1[8];
    int best_before;

    set_test_config(&cfg, 8, 20, 2);
    if (pop_create(&pop, 20, 8) != 0) {
        CHECK(0, "Test 11: pop_create failed");
        return;
    }
    pop_init_random(&pop);
    pop_evaluate(&pop, &evals);
    pop_sort(&pop);
    memcpy(elite0, pop.members[0].genes, sizeof(elite0));
    memcpy(elite1, pop.members[1].genes, sizeof(elite1));
    best_before = pop.members[0].conflicts;

    if (pop_next_generation(&pop, &cfg, &evals) != 0) {
        CHECK(0, "Test 11: pop_next_generation failed");
        pop_free(&pop);
        return;
    }
    CHECK(pop_contains(&pop, elite0) && pop_contains(&pop, elite1),
          "Test 11a: the 2 best individuals are carried over unchanged");
    CHECK(pop.members[0].conflicts <= best_before,
          "Test 11b: best conflict count does not increase");
    pop_free(&pop);
}

int main(void)
{
    rng_seed(42);
    test_crossover_permutations();
    test_mutation_permutations();
    test_mutation_zero();
    test_crossover_zero();
    test_odd_population();
    test_elitism();
    printf("\n%d passed, %d failed\n", passed, failed);
    return failed > 0;
}