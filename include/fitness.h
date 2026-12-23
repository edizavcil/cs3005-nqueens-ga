#ifndef FITNESS_H
#define FITNESS_H
#include "types.h"

int count_conflicts(const int *genes, int n);            /* number of diagonal conflict pairs (i < j) */
void ind_evaluate(Individual *ind, long *eval_count);    /* sets ind->conflicts, increments *eval_count by 1 */

#endif