#include "config.h"
#include <stdio.h>

#define MAX_BOARD_SIZE 1000   /* documented supported range: 1-1000 */
#define MAX_POP_SIZE 100000

void config_set_defaults(GAConfig *cfg)
{
    cfg->n = 8;
    cfg->pop_size = 100;
    cfg->max_generations = 100000;
    cfg->max_evaluations = 1000000;
    cfg->selection = SEL_TOURNAMENT;
    cfg->tournament_size = 3;
    cfg->crossover_prob = 0.9;
    cfg->mutation_op = MUT_SWAP;
    cfg->mutation_prob = 0.1;
    cfg->elite_count = 2;
    cfg->seed = 1;
}

static int reject(char *msg, int msg_size, const char *reason)
{
    if (msg != NULL && msg_size > 0) {
        snprintf(msg, (size_t)msg_size, "%s", reason);
    }
    return -1;
}

/* Checks that every setting is meaningful. Returns 0 if valid; otherwise
   returns -1 and writes a human-readable reason into msg. */
int validate_config(const GAConfig *cfg, char *msg, int msg_size)
{
    if (cfg == NULL) {
        return reject(msg, msg_size, "No configuration given.");
    }
    if (cfg->n <= 0) {
        return reject(msg, msg_size, "Board size N must be positive.");
    }
    if (cfg->n == 2 || cfg->n == 3) {
        return reject(msg, msg_size,
                      "No solution exists for N = 2 or N = 3 (impossible case).");
    }
    if (cfg->n > MAX_BOARD_SIZE) {
        return reject(msg, msg_size, "Board size N is above the supported range (1-1000).");
    }
    if (cfg->pop_size < 2 || cfg->pop_size > MAX_POP_SIZE) {
        return reject(msg, msg_size, "Population size must be between 2 and 100000.");
    }
    if (cfg->max_generations < 1) {
        return reject(msg, msg_size, "Maximum generations must be at least 1.");
    }
    if (cfg->max_evaluations < cfg->pop_size) {
        return reject(msg, msg_size,
                      "Evaluation budget must be at least the population size "
                      "(the initial population needs pop_size evaluations).");
    }
    if (cfg->selection != SEL_TOURNAMENT && cfg->selection != SEL_RANK) {
        return reject(msg, msg_size, "Unknown selection method.");
    }
    if (cfg->selection == SEL_TOURNAMENT &&
        (cfg->tournament_size < 1 || cfg->tournament_size > cfg->pop_size)) {
        return reject(msg, msg_size, "Tournament size must be between 1 and the population size.");
    }
    if (!(cfg->crossover_prob >= 0.0 && cfg->crossover_prob <= 1.0)) {
        return reject(msg, msg_size, "Crossover probability must be between 0 and 1.");
    }
    if (cfg->mutation_op != MUT_SWAP && cfg->mutation_op != MUT_INVERSION) {
        return reject(msg, msg_size, "Unknown mutation operator.");
    }
    if (!(cfg->mutation_prob >= 0.0 && cfg->mutation_prob <= 1.0)) {
        return reject(msg, msg_size, "Mutation probability must be between 0 and 1.");
    }
    if (cfg->elite_count < 0 || cfg->elite_count >= cfg->pop_size) {
        return reject(msg, msg_size,
                      "Elite count must be nonnegative and smaller than the population size.");
    }
    if (msg != NULL && msg_size > 0) {
        msg[0] = '\0';
    }
    return 0;
}