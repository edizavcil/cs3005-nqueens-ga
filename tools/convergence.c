#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SERIES 8
#define LINE_SIZE 512

/* per-generation data of one configuration, summed over its runs */
typedef struct {
    char name[16];
    double *sum;    /* sum of best conflict counts at each generation */
    int *count;     /* number of runs that reached each generation */
    int length;     /* longest run, in generations (including generation 0) */
    int capacity;
    int files;      /* number of log files read */
} Series;

static int ensure_capacity(Series *s, int needed)
{
    int new_cap, i;
    double *new_sum;
    int *new_count;

    if (needed <= s->capacity) {
        return 0;
    }
    new_cap = s->capacity == 0 ? 1024 : s->capacity;
    while (new_cap < needed) {
        new_cap *= 2;
    }
    new_sum = realloc(s->sum, (size_t)new_cap * sizeof(double));
    if (new_sum == NULL) {
        return -1;
    }
    s->sum = new_sum;
    new_count = realloc(s->count, (size_t)new_cap * sizeof(int));
    if (new_count == NULL) {
        return -1;
    }
    s->count = new_count;
    for (i = s->capacity; i < new_cap; i++) {
        s->sum[i] = 0.0;
        s->count[i] = 0;
    }
    s->capacity = new_cap;
    return 0;
}

/* Adds one per-generation log (generation,best,average,worst,evaluations).
   Returns 0 on success, -1 if the file cannot be read. */
static int read_log(Series *s, const char *path)
{
    FILE *f = fopen(path, "r");
    char line[LINE_SIZE];
    int gen, best;

    if (f == NULL) {
        return -1;
    }
    if (fgets(line, sizeof(line), f) == NULL) {   /* header line */
        fclose(f);
        return -1;
    }
    while (fgets(line, sizeof(line), f) != NULL) {
        if (sscanf(line, "%d,%d", &gen, &best) != 2 || gen < 0) {
            continue;
        }
        if (ensure_capacity(s, gen + 1) != 0) {
            fclose(f);
            return -1;
        }
        s->sum[gen] += best;
        s->count[gen]++;
        if (gen + 1 > s->length) {
            s->length = gen + 1;
        }
    }
    fclose(f);
    s->files++;
    return 0;
}

int main(int argc, char **argv)
{
    Series series[MAX_SERIES];
    char path[1024];
    FILE *out;
    int n, reps, num_series, i, r, g, max_len = 0, status = 0;
    unsigned int base_seed;

    if (argc < 7) {
        fprintf(stderr,
                "Usage: %s <log_dir> <N> <base_seed> <repetitions> <output.csv> <config> [config ...]\n"
                "Example: %s results/logs 8 1 10 results/convergence_N8.csv A B\n",
                argv[0], argv[0]);
        return 1;
    }
    n = atoi(argv[2]);
    base_seed = (unsigned int)strtoul(argv[3], NULL, 10);
    reps = atoi(argv[4]);
    num_series = argc - 6;
    if (n <= 0 || reps <= 0 || num_series > MAX_SERIES) {
        fprintf(stderr, "Invalid arguments.\n");
        return 1;
    }

    memset(series, 0, sizeof(series));
    for (i = 0; i < num_series; i++) {
        snprintf(series[i].name, sizeof(series[i].name), "%s", argv[6 + i]);
        for (r = 0; r < reps; r++) {
            /* same naming rule as experiment.c */
            snprintf(path, sizeof(path), "%s/N%d_%s_seed%u.csv",
                     argv[1], n, series[i].name, base_seed + (unsigned int)r);
            if (read_log(&series[i], path) != 0) {
                fprintf(stderr, "Warning: cannot read %s\n", path);
            }
        }
        if (series[i].files == 0) {
            fprintf(stderr, "No log files found for configuration %s.\n", series[i].name);
            status = 1;
        }
        printf("Configuration %s: %d log file(s), longest run %d generation(s)\n",
               series[i].name, series[i].files, series[i].length > 0 ? series[i].length - 1 : 0);
        if (series[i].length > max_len) {
            max_len = series[i].length;
        }
    }

    if (status == 0) {
        out = fopen(argv[5], "w");
        if (out == NULL) {
            fprintf(stderr, "Cannot write %s\n", argv[5]);
            status = 1;
        } else {
            /* wide format: one mean column and one running-runs column per configuration */
            fprintf(out, "generation");
            for (i = 0; i < num_series; i++) {
                fprintf(out, ",%s_mean_best,%s_runs_running", series[i].name, series[i].name);
            }
            fprintf(out, "\n");
            for (g = 0; g < max_len; g++) {
                fprintf(out, "%d", g);
                for (i = 0; i < num_series; i++) {
                    if (g < series[i].length && series[i].count[g] > 0) {
                        fprintf(out, ",%.4f,%d", series[i].sum[g] / series[i].count[g],
                                series[i].count[g]);
                    } else {
                        /* no run reached this generation: empty cell, never a fake 0 */
                        fprintf(out, ",,0");
                    }
                }
                fprintf(out, "\n");
            }
            if (fclose(out) != 0) {
                status = 1;
            } else {
                printf("Convergence data written to %s\n", argv[5]);
            }
        }
    }

    for (i = 0; i < num_series; i++) {
        free(series[i].sum);
        free(series[i].count);
    }
    return status;
}