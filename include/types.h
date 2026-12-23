#ifndef TYPES_H
#define TYPES_H

/* A candidate solution: genes[column] = row, length n */
typedef struct {
    int *genes;
    int n;
    int conflicts;      /* -1 = not evaluated yet */
} Individual;

typedef struct {
    Individual *members;
    int size;           /* number of individuals */
    int n;              /* board size */
} Population;

typedef enum { SEL_TOURNAMENT, SEL_RANK } SelectionMethod;
typedef enum { MUT_SWAP, MUT_INVERSION } MutationOp;
typedef enum {
    TERM_SOLUTION_FOUND,
    TERM_MAX_GENERATIONS,
    TERM_MAX_EVALUATIONS
} TerminationReason;

typedef struct {
    int n;
    int pop_size;
    int max_generations;
    long max_evaluations;
    SelectionMethod selection;
    int tournament_size;
    double crossover_prob;
    MutationOp mutation_op;
    double mutation_prob;   /* per offspring */
    int elite_count;
    unsigned int seed;
} GAConfig;

typedef struct {
    int found;              /* 1 = valid solution found */
    TerminationReason reason;
    Individual best;        /* owns its memory, freed by result_free */
    int generations;
    long evaluations;
    double elapsed_sec;
    GAConfig config;        /* settings and seed used for this run */
} RunResult;

#endif