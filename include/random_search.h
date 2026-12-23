#ifndef RANDOM_SEARCH_H
#define RANDOM_SEARCH_H
#include "types.h"

int random_search_run(int n, long max_evaluations, unsigned int seed, RunResult *res);
    /* random permutations until solution or budget; same validator as GA.
       returns 0 = success, -1 = error */

#endif