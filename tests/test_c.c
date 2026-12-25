#include <stdio.h>
#include <string.h>
#include "types.h"
#include "ga.h"
#include "random_search.h"
#include "validator.h"

static int passed = 0, failed = 0;
#define CHECK(cond, name) do { \
    if (cond) { printf("PASS: %s\n", name); passed++; } \
    else      { printf("FAIL: %s\n", name); failed++; } \
} while (0)

static void make_config(GAConfig *cfg, int n, long budget, unsigned int seed)
{
    memset(cfg, 0, sizeof(*cfg));
    cfg->n = n;
    cfg->pop_size = 100;
    cfg->max_generations = 1000000;
    cfg->max_evaluations = budget;
    cfg->selection = SEL_TOURNAMENT;
    cfg->tournament_size = 3;
    cfg->crossover_prob = 0.9;
    cfg->mutation_op = MUT_SWAP;
    cfg->mutation_prob = 0.1;
    cfg->elite_count = 2;
    cfg->seed = seed;
}

static void test_reproducibility(void)
{
    GAConfig cfg;
    RunResult r1, r2, s1, s2;

    make_config(&cfg, 8, 100000, 123);
    if (ga_run(&cfg, &r1, NULL) != 0) {
        CHECK(0, "Test 13a: ga_run failed");
        return;
    }
    if (ga_run(&cfg, &r2, NULL) != 0) {
        CHECK(0, "Test 13a: ga_run failed");
        result_free(&r1);
        return;
    }
    CHECK(r1.found == r2.found && r1.generations == r2.generations &&
          r1.evaluations == r2.evaluations &&
          memcmp(r1.best.genes, r2.best.genes, 8 * sizeof(int)) == 0,
          "Test 13a: GA with the same seed reproduces the same search");
    result_free(&r1);
    result_free(&r2);

    if (random_search_run(8, 100000, 123, &s1) != 0) {
        CHECK(0, "Test 13b: random_search_run failed");
        return;
    }
    if (random_search_run(8, 100000, 123, &s2) != 0) {
        CHECK(0, "Test 13b: random_search_run failed");
        result_free(&s1);
        return;
    }
    CHECK(s1.found == s2.found && s1.evaluations == s2.evaluations &&
          memcmp(s1.best.genes, s2.best.genes, 8 * sizeof(int)) == 0,
          "Test 13b: random search with the same seed reproduces the same search");
    result_free(&s1);
    result_free(&s2);
}

static void test_budget_termination(void)
{
    GAConfig cfg;
    RunResult r;

    make_config(&cfg, 32, 1000, 7);
    if (ga_run(&cfg, &r, NULL) != 0) {
        CHECK(0, "Test 14: ga_run failed");
        return;
    }
    CHECK(r.reason == TERM_MAX_EVALUATIONS && r.evaluations <= 1000,
          "Test 14: GA stops at the evaluation budget (N=32, budget 1000)");
    printf("      evaluations used: %ld\n", r.evaluations);
    result_free(&r);
}

static void test_failure_reporting(void)
{
    GAConfig cfg;
    RunResult r, s;

    make_config(&cfg, 32, 100, 7);
    if (ga_run(&cfg, &r, NULL) != 0) {
        CHECK(0, "Test 15a: ga_run failed");
        return;
    }
    CHECK(r.found == 0 && r.reason == TERM_MAX_EVALUATIONS && r.best.conflicts > 0 &&
          r.evaluations <= 100,
          "Test 15a: unsuccessful GA run reported as not found, with best conflicts > 0");
    result_free(&r);

    if (random_search_run(32, 100, 7, &s) != 0) {
        CHECK(0, "Test 15b: random_search_run failed");
        return;
    }
    CHECK(s.found == 0 && s.reason == TERM_MAX_EVALUATIONS && s.evaluations == 100 &&
          s.best.conflicts > 0,
          "Test 15b: unsuccessful random search reported correctly");
    result_free(&s);
}

static void test_final_validation(void)
{
    static const int sizes[2] = {4, 8};
    GAConfig cfg;
    RunResult r;
    int i, seed, ok = 1, found = 0;

    for (i = 0; i < 2; i++) {
        for (seed = 1; seed <= 10; seed++) {
            make_config(&cfg, sizes[i], 100000, (unsigned int)seed);
            if (ga_run(&cfg, &r, NULL) != 0) {
                ok = 0;
                continue;
            }
            if (r.found) {
                found++;
                if (!validate_solution(r.best.genes, r.best.n)) {
                    ok = 0;
                }
            }
            result_free(&r);

            if (random_search_run(sizes[i], 100000, (unsigned int)seed, &r) != 0) {
                ok = 0;
                continue;
            }
            if (r.found) {
                found++;
                if (!validate_solution(r.best.genes, r.best.n)) {
                    ok = 0;
                }
            }
            result_free(&r);
        }
    }
    CHECK(ok && found > 0,
          "Test 16: every claimed solution passes the validator (N=4 and N=8, 10 seeds)");
    printf("      claimed solutions checked: %d\n", found);
}

int main(void)
{
    test_reproducibility();
    test_budget_termination();
    test_failure_reporting();
    test_final_validation();
    printf("\n%d passed, %d failed\n", passed, failed);
    return failed > 0;
}