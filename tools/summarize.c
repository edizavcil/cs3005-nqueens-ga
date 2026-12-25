#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_GROUPS 64
#define MAX_FIELDS 32
#define LINE_SIZE 1024
#define EXPECTED_FIELDS 19

/* running statistics without storing every value */
typedef struct {
    int count;
    double sum;
    double sumsq;
    double min;
    double max;
} Stat;

/* one row of the summary table: all runs with the same N, method and configuration */
typedef struct {
    int n;
    char method[8];
    char config[16];
    int runs;
    int successes;
    Stat evals_success;    /* evaluations to first solution, successful runs only */
    Stat time_all;         /* elapsed time, all runs */
    Stat conflicts_fail;   /* final best conflict count, unsuccessful runs only */
} Group;

static void stat_add(Stat *s, double x)
{
    if (s->count == 0 || x < s->min) {
        s->min = x;
    }
    if (s->count == 0 || x > s->max) {
        s->max = x;
    }
    s->count++;
    s->sum += x;
    s->sumsq += x * x;
}

static double stat_mean(const Stat *s)
{
    return s->count > 0 ? s->sum / s->count : 0.0;
}

/* sample standard deviation (n - 1 in the denominator) */
static double stat_sd(const Stat *s)
{
    double var;

    if (s->count < 2) {
        return 0.0;
    }
    var = (s->sumsq - s->sum * s->sum / s->count) / (s->count - 1);
    return var > 0.0 ? sqrt(var) : 0.0;
}

/* Splits a CSV line in place at commas. Unlike strtok, empty fields
   (",,") are kept, which matters for random-search rows. */
static int split_csv(char *line, char **fields, int max_fields)
{
    int count = 0;
    char *p = line;

    line[strcspn(line, "\r\n")] = '\0';
    fields[count++] = p;
    while (*p != '\0' && count < max_fields) {
        if (*p == ',') {
            *p = '\0';
            fields[count++] = p + 1;
        }
        p++;
    }
    return count;
}

static Group *find_group(Group *groups, int *count, int n, const char *method, const char *config)
{
    int i;

    for (i = 0; i < *count; i++) {
        if (groups[i].n == n && strcmp(groups[i].method, method) == 0 &&
            strcmp(groups[i].config, config) == 0) {
            return &groups[i];
        }
    }
    if (*count >= MAX_GROUPS) {
        return NULL;
    }
    memset(&groups[*count], 0, sizeof(Group));
    groups[*count].n = n;
    snprintf(groups[*count].method, sizeof(groups[*count].method), "%s", method);
    snprintf(groups[*count].config, sizeof(groups[*count].config), "%s", config);
    (*count)++;
    return &groups[*count - 1];
}

static void write_table(FILE *f, const Group *groups, int count, const char *source)
{
    int i;
    const Group *g;

    fprintf(f, "Source: %s\n\n", source);
    fprintf(f, "| N | Method | Config | Runs | Successes | Success rate | "
               "Evaluations to solution (successful runs only): mean +/- sd [min-max] | "
               "Time per run (s): mean +/- sd | "
               "Final best conflicts (unsuccessful runs only): mean +/- sd |\n");
    fprintf(f, "|---|---|---|---|---|---|---|---|---|\n");
    for (i = 0; i < count; i++) {
        g = &groups[i];
        fprintf(f, "| %d | %s | %s | %d | %d | %.0f%% | ", g->n, g->method, g->config,
                g->runs, g->successes, g->runs > 0 ? 100.0 * g->successes / g->runs : 0.0);
        if (g->evals_success.count > 0) {
            fprintf(f, "%.0f +/- %.0f [%.0f-%.0f] (n=%d) | ", stat_mean(&g->evals_success),
                    stat_sd(&g->evals_success), g->evals_success.min, g->evals_success.max,
                    g->evals_success.count);
        } else {
            fprintf(f, "- (no successful runs) | ");
        }
        fprintf(f, "%.4f +/- %.4f | ", stat_mean(&g->time_all), stat_sd(&g->time_all));
        if (g->conflicts_fail.count > 0) {
            fprintf(f, "%.2f +/- %.2f (n=%d) |\n", stat_mean(&g->conflicts_fail),
                    stat_sd(&g->conflicts_fail), g->conflicts_fail.count);
        } else {
            fprintf(f, "- (no unsuccessful runs) |\n");
        }
    }
    fprintf(f, "\nNote: evaluation means use successful runs only and must be read "
               "together with the success rate.\n");
}

int main(int argc, char **argv)
{
    FILE *in;
    FILE *out;
    char line[LINE_SIZE];
    char *fields[MAX_FIELDS];
    Group groups[MAX_GROUPS];
    Group *g;
    int group_count = 0, line_no = 0, skipped = 0, nf;

    if (argc != 3) {
        fprintf(stderr, "Usage: %s <experiment_results.csv> <summary.md>\n", argv[0]);
        return 1;
    }
    in = fopen(argv[1], "r");
    if (in == NULL) {
        fprintf(stderr, "Cannot open %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, sizeof(line), in) != NULL) {
        line_no++;
        if (line_no == 1) {
            if (strncmp(line, "run_id", 6) != 0) {
                fprintf(stderr, "%s does not look like a batch experiment file.\n", argv[1]);
                fclose(in);
                return 1;
            }
            continue;
        }
        if (line[0] == '\n' || line[0] == '\r' || line[0] == '\0') {
            continue;
        }
        nf = split_csv(line, fields, MAX_FIELDS);
        if (nf < EXPECTED_FIELDS) {
            fprintf(stderr, "Line %d skipped: expected %d fields, found %d.\n",
                    line_no, EXPECTED_FIELDS, nf);
            skipped++;
            continue;
        }
        /* columns: 1 method, 2 config, 3 n, 13 found, 15 best_conflicts,
           17 evaluations, 18 elapsed_sec */
        g = find_group(groups, &group_count, atoi(fields[3]), fields[1], fields[2]);
        if (g == NULL) {
            fprintf(stderr, "Too many groups (maximum %d).\n", MAX_GROUPS);
            fclose(in);
            return 1;
        }
        g->runs++;
        stat_add(&g->time_all, strtod(fields[18], NULL));
        if (atoi(fields[13]) == 1) {
            g->successes++;
            stat_add(&g->evals_success, strtod(fields[17], NULL));
        } else {
            stat_add(&g->conflicts_fail, strtod(fields[15], NULL));
        }
    }
    fclose(in);

    if (skipped > 0) {
        fprintf(stderr, "Warning: %d malformed line(s) skipped.\n", skipped);
    }
    write_table(stdout, groups, group_count, argv[1]);

    out = fopen(argv[2], "w");
    if (out == NULL) {
        fprintf(stderr, "Cannot write %s\n", argv[2]);
        return 1;
    }
    write_table(out, groups, group_count, argv[1]);
    if (fclose(out) != 0) {
        fprintf(stderr, "Error while writing %s\n", argv[2]);
        return 1;
    }
    printf("\nSummary written to %s\n", argv[2]);
    return 0;
}