#include "ga.h"
#include <time.h>
#include "rng.h"
#include "individual.h"
#include "population.h"
#include "logger.h"
#include "validator.h"

void result_free(RunResult *res)
{
    if (res != NULL) {
        ind_free(&res->best);
    }
}

/* Runs the genetic algorithm with an already validated configuration
   (see validate_config). Stops when:
   - the best individual is a solution confirmed by the independent validator,
   - the generation limit is reached, or
   - the next generation would exceed the fitness-evaluation budget.
   The number of evaluations therefore never exceeds cfg->max_evaluations.
   Returns 0 on success, -1 on memory or file error. */
int ga_run(const GAConfig *cfg, RunResult *res, const char *log_path)
{
    Population pop;
    FILE *log_file = NULL;
    long evals = 0;
    int gen = 0;
    int offspring;
    clock_t start;

    if (cfg == NULL || res == NULL) {
        return -1;
    }
    res->best.genes = NULL;
    res->best.n = 0;
    res->best.conflicts = -1;
    res->found = 0;
    res->reason = TERM_MAX_GENERATIONS;
    res->generations = 0;
    res->evaluations = 0;
    res->elapsed_sec = 0.0;
    res->config = *cfg;

    start = clock();
    rng_seed(cfg->seed);   /* same seed and settings -> same search */

    if (pop_create(&pop, cfg->pop_size, cfg->n) != 0) {
        return -1;
    }
    if (log_path != NULL) {
        log_file = log_open(log_path);
        if (log_file == NULL) {
            pop_free(&pop);
            return -1;
        }
    }

    /* generation 0: random initial population (pop_size evaluations) */
    pop_init_random(&pop);
    pop_evaluate(&pop, &evals);
    pop_sort(&pop);
    log_generation(log_file, gen, &pop, evals);

    /* every new generation evaluates exactly pop_size - elite_count children */
    offspring = cfg->pop_size - cfg->elite_count;

    for (;;) {
        /* a solution is accepted only after the independent validator confirms it */
        if (pop.members[0].conflicts == 0 &&
            validate_solution(pop.members[0].genes, pop.n)) {
            res->found = 1;
            res->reason = TERM_SOLUTION_FOUND;
            break;
        }
        if (gen >= cfg->max_generations) {
            res->reason = TERM_MAX_GENERATIONS;
            break;
        }
        /* do not start a generation that would exceed the budget */
        if (evals + offspring > cfg->max_evaluations) {
            res->reason = TERM_MAX_EVALUATIONS;
            break;
        }
        if (pop_next_generation(&pop, cfg, &evals) != 0) {
            log_close(log_file);
            pop_free(&pop);
            return -1;
        }
        gen++;
        log_generation(log_file, gen, &pop, evals);
    }

    /* the result owns its own copy of the best individual */
    if (ind_create(&res->best, pop.n) != 0) {
        log_close(log_file);
        pop_free(&pop);
        return -1;
    }
    ind_copy(&res->best, &pop.members[0]);
    res->generations = gen;
    res->evaluations = evals;
    res->elapsed_sec = (double)(clock() - start) / CLOCKS_PER_SEC;

    log_close(log_file);
    pop_free(&pop);
    return 0;
}