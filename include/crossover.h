#ifndef CROSSOVER_H
#define CROSSOVER_H
#include "types.h"

/* Order crossover (OX). c1 and c2 must already be created with the same n.
   With probability (1 - prob) crossover is skipped and parents are copied.
   Children never share memory with parents. Sets children's conflicts = -1. */
void crossover_ox(const Individual *p1, const Individual *p2,
                  Individual *c1, Individual *c2, double prob);

#endif