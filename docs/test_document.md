# Test Document

All automated tests are run with `make test` (Windows: `mingw32-make test`).
Full output of the final run: `docs/test_run_output.txt`.
Test code: `tests/test_a.c` (tests 1-5), `tests/test_b.c` (6-11), `tests/test_c.c` (13-16),
`tests/test_d.c` (12, 17). Manual tests M1-M4 were run through the console menu (`./nqueens`).

Test types: N = normal case, B = boundary case, I = invalid input.

| # | Type | Test | Input | Expected result | Actual result | Pass/Fail |
|---|---|---|---|---|---|---|
| 1 | N | Known valid chromosome | N=4, genes = [1,3,0,2] | count_conflicts = 0; validate_solution = 1 | count_conflicts = 0; validate_solution = 1 | Pass |
| 2 | N | Chromosome with known diagonal conflicts | N=4, genes = [0,1,2,3] | count_conflicts = 6; validate_solution = 0 | count_conflicts = 6; validate_solution = 0 | Pass |
| 3 | I | Duplicate or out-of-range row values | N=4: [0,0,2,3], [0,1,2,4], [-1,1,2,3] | is_permutation = 0 and validate_solution = 0 for all three | 0 and 0 for all three | Pass |
| 4 | N | Initialization always generates permutations | N=8, seed 42, 1000 calls of ind_init_random | is_permutation = 1 every time; conflicts = -1 after init | All 1000 valid permutations; conflicts = -1 | Pass |
| 5 | N | Selection favors better individuals | Sorted population of 10 (conflicts 0..9), 10000 selections each | Best selected more often than worst (tournament and rank); worst still selected sometimes (rank) | All three conditions held | Pass |
| 6 | N | Crossover always generates permutations | N=8, 1000 random parent pairs, crossover_prob = 1.0 | Both children are permutations in every trial | All 2000 children valid | Pass |
| 7 | N | Mutation preserves permutation validity | N=8, 1000 individuals each for swap and inversion, prob = 1.0 | is_permutation = 1 after every mutation | All valid for swap and inversion | Pass |
| 8 | B | Mutation probability zero | N=8, 1000 individuals, mutation_prob = 0.0 | Genes unchanged; mutate returns 0 | Unchanged in all 1000 trials; returned 0 | Pass |
| 9 | B | Crossover probability zero | p1 = [0..7], p2 = [7..0], crossover_prob = 0.0 | c1 = p1, c2 = p2; changing c1 does not change p1 | Children equal parents; p1[0] stayed 0 after c1[0] = 99 | Pass |
| 10 | B | Odd population size | pop_size = 11, elite_count = 1, one generation | New population has 11 members, all permutations | 11 members, all valid | Pass |
| 11 | N | Elitism keeps the best individuals | pop_size = 20, elite_count = 2, one generation | Both elites present unchanged; best conflict count does not increase | Both elites found; best did not increase | Pass |
| 12 | I | Invalid parameter values rejected | N=0, N=-3, N=2, N=3, pop_size=0, elite_count=pop_size, mutation_prob=1.5, crossover_prob=-0.1, tournament_size=0; N=1 | -1 with message for each invalid value; N=2 and N=3 reported as impossible; N=1 and defaults accepted | All 9 invalid settings rejected with messages; "No solution exists for N = 2 or N = 3"; N=1 and defaults accepted | Pass |
| 13 | N | Reproducibility with a fixed seed | GA and random search, N=8, seed 123, each run twice | Same best chromosome, generations and evaluations | Identical for GA and random search | Pass |
| 14 | B | Termination at the evaluation budget | N=32, budget 1000, max generations 1000000 | reason = TERM_MAX_EVALUATIONS; evaluations <= 1000 | reason = TERM_MAX_EVALUATIONS; evaluations used: 982 (100 + 9 x 98) | Pass |
| 15 | B | Correct failure reporting | N=32, budget 100 (GA and random search) | found = 0; reason = budget; best conflicts > 0 | found = 0, budget reached, best conflicts > 0 for both | Pass |
| 16 | N | Final validation of every claimed solution | GA and random search, N=4 and N=8, seeds 1-10 | validate_solution = 1 for every run with found = 1 | All claimed solutions valid; claimed solutions checked: 40 (all 40 runs found a solution) | Pass |
| 17 | N | Batch mode writes the correct number of rows | 2 sizes x (2 configs + random search) x 3 repetitions | CSV with 1 header row + 18 data rows | 19 lines counted | Pass |
| M1 | I | Non-numeric menu input | Option 1, Board size N: `abc` | "Invalid input" message, question repeated, no crash | "Invalid input: please enter a whole number."; question repeated | Pass |
| M2 | I | Impossible board size through the menu | Option 1, N = 3, other settings default | Settings rejected with explanation, return to menu | "Invalid settings: No solution exists for N = 2 or N = 3 (impossible case). Settings were not changed." | Pass |
| M3 | B | Unsuccessful search message | Option 1, N = 32, budget 100 | Run labelled unsuccessful, not as proof of no solution | "UNSUCCESSFUL - no valid solution found under the given limits (this does not prove that no solution exists)"; 0 generations, 100 evaluations | Pass |
| M4 | N | Normal run with board display and log | Option 1, N = 8, defaults, save log = y | Valid solution, board printed, CSV log written | Solution found and validated; 8x8 board printed; results/ga_log.csv written | Pass |

Summary: 17 automated tests (39 checks) and 4 manual tests; all passed.
Memory checks: all test programs were also run with AddressSanitizer on macOS
(`-g -fsanitize=address`) without errors.