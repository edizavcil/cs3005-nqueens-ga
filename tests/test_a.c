#include <stdio.h>
#include <stdlib.h>
#include "types.h"
#include "rng.h"
#include "individual.h"
#include "fitness.h"
#include "validator.h"
#include "selection.h"

static int passed = 0, failed = 0;
#define CHECK(cond, name) do { \
    if (cond) { printf("PASS: %s\n", name); passed++; } \
    else      { printf("FAIL: %s\n", name); failed++; } \
} while (0)

static void test_known_valid(void)
{
    int g[] = {1, 3, 0, 2};
    CHECK(count_conflicts(g, 4) == 0, "Test 1a: [1,3,0,2] has 0 conflicts");
    CHECK(validate_solution(g, 4) == 1, "Test 1b: [1,3,0,2] is a valid solution");
}

static void test_known_conflicts(void)
{
    int g[] = {0, 1, 2, 3};
    /* all 4 queens on one diagonal: 4*3/2 = 6 conflicting pairs */
    CHECK(count_conflicts(g, 4) == 6, "Test 2a: [0,1,2,3] has 6 conflicts");
    CHECK(validate_solution(g, 4) == 0, "Test 2b: [0,1,2,3] is rejected");
}

static void test_invalid_values(void)
{
    int dup[] = {0, 0, 2, 3};
    int high[] = {0, 1, 2, 4};
    int neg[] = {-1, 1, 2, 3};
    CHECK(!is_permutation(dup, 4) && !validate_solution(dup, 4),
          "Test 3a: duplicate row value rejected");
    CHECK(!is_permutation(high, 4) && !validate_solution(high, 4),
          "Test 3b: row value above range rejected");
    CHECK(!is_permutation(neg, 4) && !validate_solution(neg, 4),
          "Test 3c: negative row value rejected");
}

static void test_init_permutations(void)
{
    Individual ind;
    int t, ok = 1;

    if (ind_create(&ind, 8) != 0) {
        CHECK(0, "Test 4: ind_create failed");
        return;
    }
    for (t = 0; t < 1000; t++) {
        ind.conflicts = 5;   /* must be reset to -1 by init */
        ind_init_random(&ind);
        if (!is_permutation(ind.genes, ind.n) || ind.conflicts != -1) {
            ok = 0;
        }
    }
    CHECK(ok, "Test 4: initialization always generates permutations (1000 trials)");
    ind_free(&ind);
}

static void test_selection_bias(void)
{
    Population pop;
    int count_t[10] = {0}, count_r[10] = {0};
    int i, t;

    /* population built by hand, sorted: individual i has i conflicts */
    pop.size = 10;
    pop.n = 4;
    pop.members = malloc(10 * sizeof(Individual));
    if (pop.members == NULL) {
        CHECK(0, "Test 5: malloc failed");
        return;
    }
    for (i = 0; i < 10; i++) {
        if (ind_create(&pop.members[i], 4) != 0) {
            CHECK(0, "Test 5: ind_create failed");
            while (--i >= 0) {
                ind_free(&pop.members[i]);
            }
            free(pop.members);
            return;
        }
        pop.members[i].conflicts = i;
    }

    for (t = 0; t < 10000; t++) {
        count_t[select_tournament(&pop, 3)]++;
        count_r[select_rank(&pop)]++;
    }
    CHECK(count_t[0] > count_t[9], "Test 5a: tournament selects best more often than worst");
    CHECK(count_r[0] > count_r[9], "Test 5b: rank selects best more often than worst");
    CHECK(count_r[9] > 0, "Test 5c: rank selection still selects the worst sometimes");

    for (i = 0; i < 10; i++) {
        ind_free(&pop.members[i]);
    }
    free(pop.members);
}

int main(void)
{
    rng_seed(42);
    test_known_valid();
    test_known_conflicts();
    test_invalid_values();
    test_init_permutations();
    test_selection_bias();
    printf("\n%d passed, %d failed\n", passed, failed);
    return failed > 0;
}