#ifndef RNG_H
#define RNG_H

/* Seeded pseudo-random number generator (same seed -> same sequence) */

void rng_seed(unsigned int seed);   /* set the seed; call once before a run */
int rng_int(int max);               /* returns an integer in 0..max-1 */
double rng_double(void);            /* returns a value in [0, 1) */

#endif