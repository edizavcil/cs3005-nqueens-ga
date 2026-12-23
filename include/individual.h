#ifndef INDIVIDUAL_H
#define INDIVIDUAL_H
#include "types.h"

/* Functions returning int: 0 = success, -1 = error */

int ind_create(Individual *ind, int n);                  /* allocates genes[n], conflicts = -1 */
void ind_free(Individual *ind);                          /* frees genes, sets pointer to NULL */
int ind_copy(Individual *dst, const Individual *src);    /* deep copy; dst already created with same n */
void ind_init_random(Individual *ind);                   /* random permutation (Fisher-Yates), conflicts = -1 */

#endif