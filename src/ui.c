#include "ui.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <ctype.h>
#include "config.h"
#include "ga.h"
#include "random_search.h"
#include "experiment.h"

#define LINE_SIZE 256
#define UI_MAX_BOARD 1000   /* keep equal to MAX_BOARD_SIZE in config.c */

/* ---------- safe input helpers ---------- */

/* Reads one line from standard input without the newline. The rest of
   an overlong line is discarded. Returns 0, or -1 at end of input. */
static int read_line(char *buf, int size)
{
    int c;

    if (fgets(buf, size, stdin) == NULL) {
        return -1;
    }
    if (strchr(buf, '\n') == NULL) {
        while ((c = getchar()) != '\n' && c != EOF) {
        }
    }
    buf[strcspn(buf, "\r\n")] = '\0';
    return 0;
}

/* Asks for a whole number between lo and hi. Enter keeps the default.
   Repeats the question until the input is valid; never crashes. */
static long long read_number(const char *prompt, long long def, long long lo, long long hi)
{
    char buf[LINE_SIZE];
    char *end;
    long long value;

    for (;;) {
        printf("%s [%ld]: ", prompt, (long)def);
        fflush(stdout);
        if (read_line(buf, LINE_SIZE) != 0 || buf[0] == '\0') {
            return def;
        }
        errno = 0;
        value = strtoll(buf, &end, 10);
        while (*end == ' ' || *end == '\t') {
            end++;
        }
        if (end == buf || *end != '\0' || errno == ERANGE) {
            printf("  Invalid input: please enter a whole number.\n");
            continue;
        }
        if (value < lo || value > hi) {
            printf("  Invalid input: enter a value between %ld and %ld.\n", (long)lo, (long)hi);
            continue;
        }
        return value;
    }
}

/* Asks for a decimal number. Enter keeps the default. The meaning of the
   value (e.g. 0 to 1 for probabilities) is checked later by validate_config. */
static double read_real(const char *prompt, double def)
{
    char buf[LINE_SIZE];
    char *end;
    double value;

    for (;;) {
        printf("%s [%.3f]: ", prompt, def);
        fflush(stdout);
        if (read_line(buf, LINE_SIZE) != 0 || buf[0] == '\0') {
            return def;
        }
        errno = 0;
        value = strtod(buf, &end);
        while (*end == ' ' || *end == '\t') {
            end++;
        }
        if (end == buf || *end != '\0' || errno == ERANGE) {
            printf("  Invalid input: please enter a number such as 0.25.\n");
            continue;
        }
        return value;
    }
}

static unsigned int read_seed(const char *prompt, unsigned int def)
{
    char buf[LINE_SIZE];
    char *end;
    long long value;

    for (;;) {
        printf("%s [%u]: ", prompt, def);
        fflush(stdout);
        if (read_line(buf, LINE_SIZE) != 0 || buf[0] == '\0') {
            return def;
        }
        errno = 0;
        value = strtoll(buf, &end, 10);
        while (*end == ' ' || *end == '\t') {
            end++;
        }
        if (end == buf || *end != '\0' || errno == ERANGE ||
            value < 0 || value > 4294967295LL) {
            printf("  Invalid input: enter a whole number between 0 and 4294967295.\n");
            continue;
        }
        return (unsigned int)value;
    }
}

static int read_yes_no(const char *prompt, int def)
{
    char buf[LINE_SIZE];

    for (;;) {
        printf("%s (y/n) [%s]: ", prompt, def ? "y" : "n");
        fflush(stdout);
        if (read_line(buf, LINE_SIZE) != 0 || buf[0] == '\0') {
            return def;
        }
        if ((buf[0] == 'y' || buf[0] == 'Y') && buf[1] == '\0') {
            return 1;
        }
        if ((buf[0] == 'n' || buf[0] == 'N') && buf[1] == '\0') {
            return 0;
        }
        printf("  Invalid input: please enter y or n.\n");
    }
}

static void read_text(const char *prompt, const char *def, char *out, int size)
{
    char buf[LINE_SIZE];

    printf("%s [%s]: ", prompt, def);
    fflush(stdout);
    if (read_line(buf, LINE_SIZE) != 0 || buf[0] == '\0') {
        snprintf(out, (size_t)size, "%s", def);
    } else {
        snprintf(out, (size_t)size, "%s", buf);
    }
}

/* ---------- output helpers ---------- */

static const char *reason_text(TerminationReason r)
{
    switch (r) {
    case TERM_SOLUTION_FOUND:
        return "validated solution found";
    case TERM_MAX_GENERATIONS:
        return "generation limit reached";
    case TERM_MAX_EVALUATIONS:
        return "fitness-evaluation budget reached";
    }
    return "unknown";
}

static void print_config(const GAConfig *c)
{
    printf("  Board size N:               %d\n", c->n);
    printf("  Population size:            %d\n", c->pop_size);
    printf("  Maximum generations:        %d\n", c->max_generations);
    printf("  Fitness evaluation budget:  %ld\n", c->max_evaluations);
    printf("  Selection method:           %s\n",
           c->selection == SEL_TOURNAMENT ? "tournament" : "rank-based");
    if (c->selection == SEL_TOURNAMENT) {
        printf("  Tournament size:            %d\n", c->tournament_size);
    }
    printf("  Crossover (OX) probability: %.3f\n", c->crossover_prob);
    printf("  Mutation operator:          %s\n",
           c->mutation_op == MUT_SWAP ? "swap" : "inversion");
    printf("  Mutation probability:       %.3f (per offspring)\n", c->mutation_prob);
    printf("  Elite individuals:          %d\n", c->elite_count);
    printf("  Random seed:                %u\n", c->seed);
}

void ui_print_result(const RunResult *res)
{
    const int *g = res->best.genes;
    int n = res->best.n;
    int row, col;

    printf("\n================ Result ================\n");
    if (res->found) {
        printf("Outcome: SUCCESS - valid solution found\n");
        printf("         (confirmed by the independent validator)\n");
    } else {
        printf("Outcome: UNSUCCESSFUL - no valid solution found under the given limits\n");
        printf("         (this does not prove that no solution exists)\n");
    }
    printf("Termination reason:   %s\n", reason_text(res->reason));
    printf("Best conflict count:  %d\n", res->best.conflicts);
    printf("Generations:          %d\n", res->generations);
    printf("Fitness evaluations:  %ld\n", res->evaluations);
    printf("Elapsed time:         %.4f s\n", res->elapsed_sec);

    if (res->config.pop_size > 0) {
        printf("Method:               genetic algorithm\nSettings:\n");
        print_config(&res->config);
    } else {
        printf("Method:               random search baseline\n");
        printf("  Board size N:               %d\n", res->config.n);
        printf("  Fitness evaluation budget:  %ld\n", res->config.max_evaluations);
        printf("  Random seed:                %u\n", res->config.seed);
    }

    if (g == NULL || n <= 0) {
        return;
    }
    printf("Best chromosome (board[column] = row): [");
    for (col = 0; col < n; col++) {
        printf("%s%d", col > 0 ? "," : "", g[col]);
    }
    printf("]\n");

    if (n <= 20) {
        printf("\n");
        for (row = 0; row < n; row++) {
            for (col = 0; col < n; col++) {
                printf("%c ", g[col] == row ? 'Q' : '.');
            }
            printf("\n");
        }
    } else {
        printf("Queen positions (column, row):\n");
        for (col = 0; col < n; col++) {
            printf("(%d,%d)%s", col, g[col], (col + 1) % 8 == 0 ? "\n" : " ");
        }
        printf("\n");
    }
}

/* ---------- menu actions ---------- */

/* Asks for every GA setting (Enter keeps the current value) and checks the
   result with validate_config. Settings change only if they are valid. */
static int edit_ga_settings(GAConfig *cfg)
{
    GAConfig t = *cfg;
    char msg[256];
    long long v;

    printf("\nEnter GA settings (press Enter to keep the value in brackets):\n");
    t.n = (int)read_number("Board size N", t.n, -1000000, 1000000);
    t.pop_size = (int)read_number("Population size", t.pop_size, -1000000, 1000000);
    t.max_generations = (int)read_number("Maximum generations", t.max_generations,
                                         -1000000000LL, 1000000000LL);
    t.max_evaluations = (long)read_number("Fitness evaluation budget", t.max_evaluations,
                                          -2000000000LL, 2000000000LL);
    v = read_number("Selection method (1 = tournament, 2 = rank)",
                    t.selection == SEL_TOURNAMENT ? 1 : 2, 1, 2);
    t.selection = (v == 1) ? SEL_TOURNAMENT : SEL_RANK;
    if (t.selection == SEL_TOURNAMENT) {
        t.tournament_size = (int)read_number("Tournament size", t.tournament_size,
                                             -1000000, 1000000);
    }
    t.crossover_prob = read_real("Crossover probability (0-1)", t.crossover_prob);
    v = read_number("Mutation operator (1 = swap, 2 = inversion)",
                    t.mutation_op == MUT_SWAP ? 1 : 2, 1, 2);
    t.mutation_op = (v == 1) ? MUT_SWAP : MUT_INVERSION;
    t.mutation_prob = read_real("Mutation probability per offspring (0-1)", t.mutation_prob);
    t.elite_count = (int)read_number("Number of elite individuals", t.elite_count,
                                     -1000000, 1000000);
    t.seed = read_seed("Random seed", t.seed);

    if (validate_config(&t, msg, (int)sizeof(msg)) != 0) {
        printf("\nInvalid settings: %s\nSettings were not changed.\n", msg);
        return -1;
    }
    *cfg = t;
    return 0;
}

static void run_ga_menu(GAConfig *cfg)
{
    RunResult res;
    char path[LINE_SIZE];
    int use_log;

    if (edit_ga_settings(cfg) != 0) {
        return;
    }
    use_log = read_yes_no("Save per-generation log to CSV?", 0);
    if (use_log) {
        read_text("Log file name", "results/ga_log.csv", path, LINE_SIZE);
    }
    printf("\nRunning genetic algorithm...\n");
    if (ga_run(cfg, &res, use_log ? path : NULL) != 0) {
        printf("Error: the run could not be completed (memory or file error).\n");
        return;
    }
    ui_print_result(&res);
    if (use_log) {
        printf("\nGeneration log saved to %s\n", path);
    }
    result_free(&res);
}

static void run_random_menu(const GAConfig *cfg)
{
    RunResult res;
    int n;
    long budget;
    unsigned int seed;

    printf("\nRandom search baseline (press Enter to keep the value in brackets):\n");
    n = (int)read_number("Board size N", cfg->n, -1000000, 1000000);
    budget = (long)read_number("Fitness evaluation budget", cfg->max_evaluations,
                               -2000000000LL, 2000000000LL);
    seed = read_seed("Random seed", cfg->seed);

    if (n <= 0) {
        printf("Invalid settings: board size N must be positive.\n");
        return;
    }
    if (n == 2 || n == 3) {
        printf("Invalid settings: no solution exists for N = 2 or N = 3.\n");
        return;
    }
    if (n > UI_MAX_BOARD) {
        printf("Invalid settings: board size N is above the supported range (1-%d).\n",
               UI_MAX_BOARD);
        return;
    }
    if (budget <= 0) {
        printf("Invalid settings: evaluation budget must be positive.\n");
        return;
    }
    printf("\nRunning random search...\n");
    if (random_search_run(n, budget, seed, &res) != 0) {
        printf("Error: the run could not be completed (memory error).\n");
        return;
    }
    ui_print_result(&res);
    result_free(&res);
}

/* Builds an experiment from user input. Configurations A-D differ only in
   selection method and mutation probability; every other setting is taken
   from the current GA settings, so only the compared factors change. */
static void run_batch_menu(const GAConfig *cfg)
{
    ExperimentConfig ec;
    static const int default_sizes[4] = {4, 8, 16, 32};
    static const long default_budgets[4] = {10000, 100000, 500000, 1000000};
    char letters[LINE_SIZE];
    char prompt[96];
    double base_mut, low_mut, high_mut;
    int i, k;

    memset(&ec, 0, sizeof(ec));
    printf("\nBatch experiment (press Enter to keep the value in brackets).\n");
    printf("  A = tournament, baseline mutation    B = rank, baseline mutation\n");
    printf("  C = tournament, lower mutation       D = tournament, higher mutation\n");
    printf("  All configurations use swap mutation; other settings come from option 4.\n\n");

    ec.num_sizes = (int)read_number("Number of board sizes", 4, 1, MAX_SIZES);
    for (i = 0; i < ec.num_sizes; i++) {
        snprintf(prompt, sizeof(prompt), "Board size %d", i + 1);
        ec.board_sizes[i] = (int)read_number(prompt, i < 4 ? default_sizes[i] : 8,
                                             -1000000, 1000000);
        snprintf(prompt, sizeof(prompt), "Evaluation budget for N = %d", ec.board_sizes[i]);
        ec.budgets[i] = (long)read_number(prompt, i < 4 ? default_budgets[i] : 100000,
                                          -2000000000LL, 2000000000LL);
    }
    ec.repetitions = (int)read_number("Repetitions (seeds) per configuration and board size",
                                      10, 1, 100000);
    ec.base_seed = read_seed("Base seed (repetition r uses base seed + r)", 1);
    base_mut = read_real("Baseline mutation probability (A and B)", 0.10);
    low_mut = read_real("Lower mutation probability (C)", 0.02);
    high_mut = read_real("Higher mutation probability (D)", 0.30);
    read_text("Configurations to run (any of A, B, C, D)", "ABCD", letters, LINE_SIZE);

    for (k = 0; letters[k] != '\0' && ec.num_configs < MAX_CONFIGS; k++) {
        GAConfig g = *cfg;
        char letter = (char)toupper((unsigned char)letters[k]);

        if (letter == ' ' || letter == ',') {
            continue;
        }
        if (letter == 'A') {
            g.selection = SEL_TOURNAMENT;
            g.mutation_prob = base_mut;
        } else if (letter == 'B') {
            g.selection = SEL_RANK;
            g.mutation_prob = base_mut;
        } else if (letter == 'C') {
            g.selection = SEL_TOURNAMENT;
            g.mutation_prob = low_mut;
        } else if (letter == 'D') {
            g.selection = SEL_TOURNAMENT;
            g.mutation_prob = high_mut;
        } else {
            printf("  Unknown configuration '%c' ignored.\n", letters[k]);
            continue;
        }
        g.mutation_op = MUT_SWAP;
        ec.configs[ec.num_configs] = g;
        snprintf(ec.config_names[ec.num_configs], sizeof(ec.config_names[0]), "%c", letter);
        ec.num_configs++;
    }
    ec.include_random_search = read_yes_no("Also run the random search baseline?", 1);
        if (read_yes_no("Save per-generation logs for every GA run?", 0)) {
        read_text("Log folder (must already exist)", "results/logs",
                  ec.log_dir, (int)sizeof(ec.log_dir));
    }
    read_text("Output CSV file", "results/experiment_results.csv",
              ec.output_path, (int)sizeof(ec.output_path));

    printf("\nRunning batch experiment...\n");
    if (experiment_run(&ec) != 0) {
        printf("Batch experiment failed.\n");
        return;
    }
    printf("Done. Results saved to %s\n", ec.output_path);
}

/* ---------- main menu ---------- */

void ui_run(void)
{
    char buf[LINE_SIZE];
    GAConfig cfg;

    config_set_defaults(&cfg);
    for (;;) {
        printf("\n===== N-Queens Genetic Algorithm Solver =====\n");
        printf("1) Run genetic algorithm\n");
        printf("2) Run random search baseline\n");
        printf("3) Run batch experiment\n");
        printf("4) Show current GA settings\n");
        printf("0) Exit\n");
        printf("Choice: ");
        fflush(stdout);
        if (read_line(buf, LINE_SIZE) != 0) {
            printf("\nEnd of input. Exiting.\n");
            return;
        }
        if (strcmp(buf, "1") == 0) {
            run_ga_menu(&cfg);
        } else if (strcmp(buf, "2") == 0) {
            run_random_menu(&cfg);
        } else if (strcmp(buf, "3") == 0) {
            run_batch_menu(&cfg);
        } else if (strcmp(buf, "4") == 0) {
            printf("\nCurrent GA settings:\n");
            print_config(&cfg);
        } else if (strcmp(buf, "0") == 0) {
            printf("Goodbye.\n");
            return;
        } else {
            printf("Invalid choice. Please enter a number from 0 to 4.\n");
        }
    }
}