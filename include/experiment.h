#ifndef EXPERIMENT_H
#define EXPERIMENT_H
#include "types.h"

#define MAX_SIZES 8
#define MAX_CONFIGS 8

typedef struct {
    int board_sizes[MAX_SIZES];          /* e.g. 4, 8, 16, 32 */
    long budgets[MAX_SIZES];             /* evaluation budget for each board size */
    int num_sizes;
    GAConfig configs[MAX_CONFIGS];       /* e.g. A, B, C, D */
    char config_names[MAX_CONFIGS][16];
    int num_configs;
    int repetitions;                     /* runs per config and board size (>= 10) */
    unsigned int base_seed;              /* seed of repetition r = base_seed + r */
    int include_random_search;           /* 1 = also run random search baseline */
    char output_path[256];               /* CSV, one row per run */
    char log_dir[256];                   /* empty = no logs; otherwise one CSV per GA run:
                                            <log_dir>/N<n>_<config>_seed<seed>.csv */
} ExperimentConfig;

int experiment_run(const ExperimentConfig *ec);   /* 0 = success, -1 = error */

#endif