#include "logger.h"

FILE *log_open(const char *path)
{
    FILE *f;

    if (path == NULL) {
        return NULL;
    }
    f = fopen(path, "w");
    if (f == NULL) {
        return NULL;
    }
    fprintf(f, "generation,best,average,worst,evaluations\n");
    return f;
}

void log_generation(FILE *f, int gen, const Population *pop, long evals)
{
    int i, best, worst, c;
    long sum = 0;

    if (f == NULL || pop == NULL || pop->size <= 0) {
        return;
    }
    best = pop->members[0].conflicts;
    worst = pop->members[0].conflicts;
    for (i = 0; i < pop->size; i++) {
        c = pop->members[i].conflicts;
        if (c < best) {
            best = c;
        }
        if (c > worst) {
            worst = c;
        }
        sum += c;
    }
    fprintf(f, "%d,%d,%.4f,%d,%ld\n", gen, best,
            (double)sum / pop->size, worst, evals);
}

void log_close(FILE *f)
{
    if (f != NULL) {
        fclose(f);
    }
}