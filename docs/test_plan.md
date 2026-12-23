# Test Plan

Each test lists the input and the expected result defined before implementation.
"Actual result" and "Pass/Fail" columns will be added in the final test document.

| # | Test | Input | Expected result | Owner |
|---|---|---|---|---|
| 1 | Known valid chromosome | N=4, genes = [1,3,0,2] | count_conflicts = 0; validate_solution = 1 | Ediz |
| 2 | Chromosome with known diagonal conflicts | N=4, genes = [0,1,2,3] | count_conflicts = 6; validate_solution = 0 | Ediz |
| 3 | Duplicate or out-of-range row values | N=4: [0,0,2,3], [0,1,2,4], [-1,1,2,3] | is_permutation = 0 and validate_solution = 0 for all three | Ediz |
| 4 | Initialization always generates permutations | N=8, seed=42, 1000 calls of ind_init_random | is_permutation = 1 for every generated individual; conflicts = -1 after init | Ediz |
| 5 | Selection favors better individuals | Sorted population of 10 with conflicts 0..9; 10000 selections each with tournament (k=3) and rank | Best individual (index 0) selected more often than worst (index 9); worst still selected at least once with rank selection | Ediz |
| 6 | Crossover always generates permutations | N=8, 1000 random parent pairs, crossover_prob = 1.0 | is_permutation = 1 for both children in every trial | Sıla |
| 7 | Mutation preserves permutation validity | N=8, 1000 random individuals, swap and inversion, mutation_prob = 1.0 | is_permutation = 1 after every mutation | Sıla |
| 8 | Mutation probability zero | N=8, 1000 random individuals, mutation_prob = 0.0 | Genes unchanged; mutate returns 0 every time | Sıla |
| 9 | Crossover probability zero | p1 = [0,1,2,3,4,5,6,7], p2 = [7,6,5,4,3,2,1,0], crossover_prob = 0.0 | c1 equals p1, c2 equals p2; changing c1 does not change p1 (separate memory) | Sıla |
| 10 | Odd population size | pop_size = 11, elite_count = 1, one generation | New population has exactly 11 members, all valid permutations, no memory errors | Sıla |
| 11 | Elitism keeps the best individuals | pop_size = 20, elite_count = 2, one generation | The 2 best individuals of the old generation appear unchanged in the new one; best conflict count does not increase | Sıla |
| 12 | Invalid parameter values rejected | N=0, N=-3, N=2, N=3, pop_size=0, elite_count = pop_size, mutation_prob=1.5, crossover_prob=-0.1, tournament_size=0 | validate_config returns -1 with an explanatory message for each; N=2 and N=3 message states that no solution exists; N=1 is accepted | Sıla |
| 13 | Reproducibility with a fixed seed | N=8, config A, seed=123, run twice | Same best chromosome, same generations, same evaluations in both runs | Ediz |
| 14 | Termination at the evaluation budget | N=32, max_evaluations = 1000, max_generations = 1000000 | reason = TERM_MAX_EVALUATIONS; evaluations <= 1000 | Ediz |
| 15 | Correct failure reporting | N=32, max_evaluations = 100 | found = 0; output says "No valid solution found under the given limits" (not "no solution exists"); best conflict count > 0 is shown | Ediz |
| 16 | Final validation of every claimed solution | N=4 and N=8, 10 seeds each, config A | For every run with found = 1, validate_solution(best) = 1 | Ediz |
| 17 | Batch mode writes the correct number of rows | 2 board sizes x 2 configs x 3 repetitions + random search (2 x 3) | Output CSV has 1 header row + 18 data rows | Sıla |