#ifndef VALIDATOR_H
#define VALIDATOR_H
#include "types.h"

int is_permutation(const int *genes, int n);     /* 1 = each value 0..n-1 appears exactly once, 0 = not */
int validate_solution(const int *genes, int n);  /* 1 = valid N-Queens solution, 0 = not; checks the
                                                    chromosome directly, never trusts stored fitness */

#endif