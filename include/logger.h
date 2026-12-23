#ifndef LOGGER_H
#define LOGGER_H
#include <stdio.h>
#include "types.h"

FILE *log_open(const char *path);   /* opens file, writes CSV header; returns NULL on error */
void log_generation(FILE *f, int gen, const Population *pop, long evals);
    /* writes: generation,best,average,worst,evaluations */
void log_close(FILE *f);

#endif