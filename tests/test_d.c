#include <stdio.h>
#include <string.h>
#include "types.h"
#include "config.h"
#include "experiment.h"

static int passed = 0, failed = 0;
#define CHECK(cond, name) do { \
    if (cond) { printf("PASS: %s\n", name); passed++; } \
    else      { printf("FAIL: %s\n", name); failed++; } \
} while (0)

#define MSG_SIZE 256

static int is_rejected(GAConfig cfg, char *msg)
{
    return validate_config(&cfg, msg, MSG_SIZE) == -1;
}

static void test_invalid_parameters(void)
{
    GAConfig base, c;
    char msg[MSG_SIZE];

    config_set_defaults(&base);
    CHECK(validate_config(&base, msg, MSG_SIZE) == 0, "Test 12a: default settings accepted");

    c = base; c.n = 0;
    CHECK(is_rejected(c, msg), "Test 12b: N = 0 rejected");
    printf("      message: %s\n", msg);

    c = base; c.n = -3;
    CHECK(is_rejected(c, msg), "Test 12c: N = -3 rejected");
    printf("      message: %s\n", msg);

    c = base; c.n = 2;
    CHECK(is_rejected(c, msg) && strstr(msg, "No solution") != NULL,
          "Test 12d: N = 2 rejected as impossible");
    printf("      message: %s\n", msg);

    c = base; c.n = 3;
    CHECK(is_rejected(c, msg) && strstr(msg, "No solution") != NULL,
          "Test 12e: N = 3 rejected as impossible");
    printf("      message: %s\n", msg);

    c = base; c.pop_size = 0;
    CHECK(is_rejected(c, msg), "Test 12f: population size 0 rejected");
    printf("      message: %s\n", msg);

    c = base; c.elite_count = c.pop_size;
    CHECK(is_rejected(c, msg), "Test 12g: elite count equal to population size rejected");
    printf("      message: %s\n", msg);

    c = base; c.mutation_prob = 1.5;
    CHECK(is_rejected(c, msg), "Test 12h: mutation probability 1.5 rejected");
    printf("      message: %s\n", msg);

    c = base; c.crossover_prob = -0.1;
    CHECK(is_rejected(c, msg), "Test 12i: crossover probability -0.1 rejected");
    printf("      message: %s\n", msg);

    c = base; c.tournament_size = 0;
    CHECK(is_rejected(c, msg), "Test 12j: tournament size 0 rejected");
    printf("      message: %s\n", msg);

    c = base; c.n = 1;
    CHECK(validate_config(&c, msg, MSG_SIZE) == 0, "Test 12k: N = 1 accepted (trivial solution)");
}

static int count_lines(const char *path)
{
    FILE *f = fopen(path, "r");
    int ch, lines = 0;

    if (f == NULL) {
        return -1;
    }
    while ((ch = fgetc(f)) != EOF) {
        if (ch == '\n') {
            lines++;
        }
    }
    fclose(f);
    return lines;
}

static void test_batch_rows(void)
{
    ExperimentConfig ec;
    const char *path = "test_batch_output.csv";
    int lines;

    memset(&ec, 0, sizeof(ec));
    ec.num_sizes = 2;
    ec.board_sizes[0] = 4;
    ec.budgets[0] = 2000;
    ec.board_sizes[1] = 8;
    ec.budgets[1] = 5000;

    config_set_defaults(&ec.configs[0]);
    ec.configs[0].selection = SEL_TOURNAMENT;
    snprintf(ec.config_names[0], sizeof(ec.config_names[0]), "A");
    config_set_defaults(&ec.configs[1]);
    ec.configs[1].selection = SEL_RANK;
    snprintf(ec.config_names[1], sizeof(ec.config_names[1]), "B");
    ec.num_configs = 2;

    ec.repetitions = 3;
    ec.base_seed = 1;
    ec.include_random_search = 1;
    snprintf(ec.output_path, sizeof(ec.output_path), "%s", path);

    CHECK(experiment_run(&ec) == 0, "Test 17a: batch experiment completes");
    lines = count_lines(path);
    /* 2 sizes x (2 configs + random search) x 3 repetitions = 18 rows + header */
    CHECK(lines == 19, "Test 17b: output CSV has 1 header row + 18 data rows");
    printf("      lines counted: %d\n", lines);
    remove(path);
}

int main(void)
{
    test_invalid_parameters();
    test_batch_rows();
    printf("\n%d passed, %d failed\n", passed, failed);
    return failed > 0;
}