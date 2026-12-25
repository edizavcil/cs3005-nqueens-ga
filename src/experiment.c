#include "experiment.h"
#include <stdio.h>
#include "config.h"
#include "ga.h"
#include "random_search.h"

static const char *selection_name(SelectionMethod s)
{
    return s == SEL_TOURNAMENT ? "tournament" : "rank";
}

static const char *mutation_name(MutationOp m)
{
    return m == MUT_SWAP ? "swap" : "inversion";
}

static const char *reason_name(TerminationReason r)
{
    switch (r) {
    case TERM_SOLUTION_FOUND:
        return "solution_found";
    case TERM_MAX_GENERATIONS:
        return "max_generations";
    case TERM_MAX_EVALUATIONS:
        return "max_evaluations";
    }
    return "unknown";
}

/* One CSV row per run: seed, settings, outcome and measurements.
   GA-only columns are left empty for random-search rows. */
static void write_row(FILE *f, int run_id, int is_ga, const char *name,
                      const RunResult *res, long budget)
{
    const GAConfig *c = &res->config;

    fprintf(f, "%d,%s,%s,%d,%u,", run_id, is_ga ? "GA" : "RS", name, c->n, c->seed);
    if (is_ga) {
        fprintf(f, "%d,%s,%d,%.3f,%s,%.3f,%d,", c->pop_size, selection_name(c->selection),
                c->tournament_size, c->crossover_prob, mutation_name(c->mutation_op),
                c->mutation_prob, c->elite_count);
    } else {
        fprintf(f, ",,,,,,,");
    }
    fprintf(f, "%ld,%d,%s,%d,%d,%ld,%.6f\n", budget, res->found, reason_name(res->reason),
            res->best.conflicts, res->generations, res->evaluations, res->elapsed_sec);
}

/* Runs every selected configuration for every board size and repetition.
   Repetition r uses seed base_seed + r for every method, so all methods
   are compared on the same seeds. All settings are validated before the
   first run, so an invalid setting never leaves a half-written file.
   If log_dir is set, each GA run writes its per-generation log to
   <log_dir>/N<n>_<config>_seed<seed>.csv (the folder must exist). */
int experiment_run(const ExperimentConfig *ec)
{
    FILE *f;
    GAConfig cfg;
    RunResult res;
    char msg[256];
    char log_path[600];
    int s, c, r, n, run_id = 0, done = 0, total;
    long budget;

    if (ec == NULL || ec->num_sizes < 1 || ec->num_sizes > MAX_SIZES ||
        ec->num_configs < 0 || ec->num_configs > MAX_CONFIGS || ec->repetitions < 1) {
        printf("Invalid experiment settings.\n");
        return -1;
    }
    if (ec->num_configs == 0 && !ec->include_random_search) {
        printf("Nothing to run: no configuration selected.\n");
        return -1;
    }

    /* validate everything before starting */
    for (s = 0; s < ec->num_sizes; s++) {
        n = ec->board_sizes[s];
        budget = ec->budgets[s];
        for (c = 0; c < ec->num_configs; c++) {
            cfg = ec->configs[c];
            cfg.n = n;
            cfg.max_evaluations = budget;
            if (validate_config(&cfg, msg, (int)sizeof(msg)) != 0) {
                printf("Configuration %s with N = %d is invalid: %s\n",
                       ec->config_names[c], n, msg);
                return -1;
            }
        }
        if (ec->include_random_search &&
            (n <= 0 || n == 2 || n == 3 || n > 1000 || budget <= 0)) {
            printf("Random search with N = %d and budget %ld is invalid.\n", n, budget);
            return -1;
        }
    }

    f = fopen(ec->output_path, "w");
    if (f == NULL) {
        printf("Cannot open output file %s\n", ec->output_path);
        return -1;
    }
    fprintf(f, "run_id,method,config,n,seed,pop_size,selection,tournament_size,"
               "crossover_prob,mutation_op,mutation_prob,elite_count,budget,found,"
               "termination,best_conflicts,generations,evaluations,elapsed_sec\n");

    total = ec->num_sizes * ec->repetitions *
            (ec->num_configs + (ec->include_random_search ? 1 : 0));

    for (s = 0; s < ec->num_sizes; s++) {
        n = ec->board_sizes[s];
        budget = ec->budgets[s];
        for (c = 0; c < ec->num_configs; c++) {
            for (r = 0; r < ec->repetitions; r++) {
                cfg = ec->configs[c];
                cfg.n = n;
                cfg.max_evaluations = budget;
                cfg.seed = ec->base_seed + (unsigned int)r;
                if (ec->log_dir[0] != '\0') {
                    snprintf(log_path, sizeof(log_path), "%s/N%d_%s_seed%u.csv",
                             ec->log_dir, n, ec->config_names[c], cfg.seed);
                }
                if (ga_run(&cfg, &res, ec->log_dir[0] != '\0' ? log_path : NULL) != 0) {
                    printf("\nGA run failed (memory error, or the log folder %s does not exist).\n",
                           ec->log_dir);
                    fclose(f);
                    return -1;
                }
                write_row(f, ++run_id, 1, ec->config_names[c], &res, budget);
                result_free(&res);
                printf("\r  Progress: %d / %d runs", ++done, total);
                fflush(stdout);
            }
        }
        if (ec->include_random_search) {
            for (r = 0; r < ec->repetitions; r++) {
                if (random_search_run(n, budget, ec->base_seed + (unsigned int)r, &res) != 0) {
                    printf("\nRandom search run failed (memory error).\n");
                    fclose(f);
                    return -1;
                }
                write_row(f, ++run_id, 0, "RS", &res, budget);
                result_free(&res);
                printf("\r  Progress: %d / %d runs", ++done, total);
                fflush(stdout);
            }
        }
    }
    printf("\n");

    if (ferror(f)) {
        fclose(f);
        printf("Error while writing %s\n", ec->output_path);
        return -1;
    }
    if (fclose(f) != 0) {
        return -1;
    }
    return 0;
}