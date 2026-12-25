#include "random_search.h"
#include <string.h>
#include <time.h>
#include "rng.h"
#include "individual.h"
#include "fitness.h"
#include "validator.h"

/* Random-search baseline: generates random permutations, evaluates each,
   keeps the best one, and stops at a validated solution or when the
   evaluation budget is used up. Uses the same representation and the
   same validator as the GA. pop_size in res->config stays 0, which marks
   the result as a random-search result. Returns 0 or -1 on error. */
int random_search_run(int n, long max_evaluations, unsigned int seed, RunResult *res)
{
    Individual candidate;
    long evals = 0;
    clock_t start;

    if (res == NULL) {
        return -1;
    }
    memset(res, 0, sizeof(*res));   /* also sets res->best.genes to NULL */
    res->best.conflicts = -1;
    res->reason = TERM_MAX_EVALUATIONS;
    res->config.n = n;
    res->config.max_evaluations = max_evaluations;
    res->config.seed = seed;
    if (n <= 0 || max_evaluations <= 0) {
        return -1;
    }

    start = clock();
    rng_seed(seed);
    if (ind_create(&candidate, n) != 0) {
        return -1;
    }
    if (ind_create(&res->best, n) != 0) {
        ind_free(&candidate);
        return -1;
    }

    while (evals < max_evaluations) {
        ind_init_random(&candidate);
        ind_evaluate(&candidate, &evals);
        if (res->best.conflicts == -1 || candidate.conflicts < res->best.conflicts) {
            ind_copy(&res->best, &candidate);
        }
        if (candidate.conflicts == 0 && validate_solution(candidate.genes, n)) {
            res->found = 1;
            res->reason = TERM_SOLUTION_FOUND;
            break;
        }
    }

    res->evaluations = evals;
    res->elapsed_sec = (double)(clock() - start) / CLOCKS_PER_SEC;
    ind_free(&candidate);
    return 0;
}