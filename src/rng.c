#include "rng.h"

/* xorshift32 generator state; must never be 0 */
static unsigned int state = 1u;

/* Produces the next 32-bit pseudo-random number (xorshift32) */
static unsigned int rng_next(void)
{
    state ^= state << 13;
    state ^= state >> 17;
    state ^= state << 5;
    return state;
}

void rng_seed(unsigned int seed)
{
    int i;
    /* xorshift gets stuck at 0, so seed 0 is replaced by 1 */
    state = (seed == 0u) ? 1u : seed;
    /* warm-up: small seeds give poor first values, so skip a few */
    for (i = 0; i < 10; i++) {
        rng_next();
    }
}

int rng_int(int max)
{
    if (max <= 0) {
        return 0;
    }
    /* modulo introduces a negligible bias for small max values */
    return (int)(rng_next() % (unsigned int)max);
}

double rng_double(void)
{
    /* divide by 2^32 to get a value in [0, 1) */
    return rng_next() / 4294967296.0;
}