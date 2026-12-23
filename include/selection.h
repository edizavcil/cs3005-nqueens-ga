#ifndef SELECTION_H
#define SELECTION_H
#include "types.h"

int select_tournament(const Population *pop, int k);  /* picks k random individuals, returns index of best */
int select_rank(const Population *pop);               /* returns index; assumes pop is sorted by
                                                         conflicts ascending (best first) */

#endif