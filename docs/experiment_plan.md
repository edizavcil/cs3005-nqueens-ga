# Experimental Plan

## Research question
How do selection method and mutation rate influence the success and search effort
of a genetic algorithm for the N-Queens problem?

## Hypotheses
- **H1 (GA vs random search):** For N >= 8, the GA (configuration A) has a higher success
  rate than random search under the same evaluation budget, and the gap grows with N.
- **H2 (selection method):** Tournament selection with k = 3 (A) applies stronger selection
  pressure than linear rank selection (B), so A needs fewer fitness evaluations to reach
  the first solution, with a similar success rate.
- **H3 (mutation rate):** A low mutation probability (C) reduces population diversity and
  lowers the success rate at large N (N = 32). A higher mutation probability (D) performs
  at least as well as the baseline (A).

## Variables
- **Independent variables:** selection method (tournament / rank), mutation probability
  (0.02 / 0.10 / 0.30), board size N (4, 8, 16, 32), search method (GA / random search).
- **Dependent variables (measurements):** success rate, fitness evaluations to the first
  solution (successful runs only), execution time per run, final best conflict count
  (unsuccessful runs only).
- **Controlled variables (identical for all GA configurations):** population size 100,
  order crossover (OX) with probability 0.9, swap mutation, 2 elite individuals,
  tournament size 3 (where tournament selection is used), maximum generations 100000
  (never binding: the evaluation budget always stops the search first), the same
  10 seeds, the same computer.

## Configurations
| Configuration | Selection | Mutation operator | Mutation probability (per offspring) |
|---|---|---|---|
| A | Tournament (k = 3) | Swap | 0.10 (baseline) |
| B | Rank-based (linear) | Swap | 0.10 (same as A) |
| C | Tournament (k = 3) | Swap | 0.02 (lower than A) |
| D | Tournament (k = 3) | Swap | 0.30 (higher than A) |
| RS | Random search baseline | - | - |

## Board sizes and evaluation budgets
The same budget is used for every method at a given board size.

| N | Fitness-evaluation budget | How chosen |
|---|---|---|
| 4 | 10000 | Fixed (small problem) |
| 8 | 50000 | Fixed (small problem) |
| 16 | 200000 | Pilot: A solved 3/3 runs at 200000 (max 103000 evaluations used) |
| 32 | 1000000 | Pilot: A solved 3/3 runs at 1000000 (max 370148 evaluations used) |

**Pilot procedure:** configuration A, 3 seeds (1-3), N = 16 with budget 200000 and
N = 32 with budget 1000000. Rule: if A solves at least 1 of the 3 pilot runs, the
budget is kept. If A solves 0 of 3, the budget is doubled once and that value is used
regardless of the outcome. Pilot results: `results/pilot.csv`, `results/pilot_summary.md`.

## Repetitions and seeds
10 independent runs per configuration and board size. Repetition r (r = 0..9) uses
seed 1 + r for every method, so all methods are compared on the same seeds.

## Measurements
- **Success rate:** successful runs / total runs.
- **Evaluations to first solution:** reported for successful runs only, always shown
  together with the success rate (mean, standard deviation, min-max).
- **Execution time:** CPU time per run (C `clock()`), mean and standard deviation.
- **Final best conflict count:** for unsuccessful runs only (mean, standard deviation).
- **Convergence:** per-generation best conflict count, averaged at each generation over
  the runs that were still running at that generation. Runs that stopped early are not
  extended and are not counted as zero-conflict values; the number of runs still
  running is reported for every generation.

## Execution environment
- Computer: 13th Gen Intel(R) Core(TM) i7-13620H (2.40 GHz), 16,0 GB RAM (laptop plugged in, other applications closed)
- Operating system: Windows 11 Pro 26H2
- Compiler: (Rev7, Built by MSYS2 project) 16.2.0, flags -Wall -Wextra -std=c11

## Procedure
1. Build: `mingw32-make` and `mingw32-make tools`.
2. Run the batch experiment (menu option 3) with the settings above; per-generation logs
   are saved in `results/logs/`.
3. Raw results: `results/experiment_results.csv`.
4. Summary table: `summarize results/experiment_results.csv results/summary.md`.
5. Convergence data: `convergence results/logs <N> 1 10 <output.csv> <configs...>`.

## Reproducibility check
The N = 8 experiment was repeated on a second computer (macOS, Apple clang) with the
same seeds and settings (`results/repro_check_mac.csv`). Success counts and evaluation
counts were identical to the main run on Windows; only execution times differed.


## Findings
All statements refer to `results/summary.md` (10 runs per setting). Mean evaluations
to the first solution use successful runs only and are always read together with the
success rate.

- **H1 (GA vs random search): partly supported.** At N = 4 and N = 8 both the GA and
  random search solved all 10 runs, so the GA showed no advantage at these sizes. At
  N = 4 random search even needed fewer evaluations (10 +/- 9 vs 100), because the GA
  always evaluates its whole initial population of 100 individuals before checking for a
  solution, and 2 of the 24 permutations are solutions. At N = 8 the GA configurations
  needed 188-355 evaluations on average versus 359 for random search, a small difference
  compared with the standard deviations. The gap appears at larger boards: at N = 16 the
  GA succeeded in 90-100 % of runs versus 10 % (1/10) for random search, and at N = 32 in
  90-100 % versus 0 %. Unsuccessful random-search runs at N = 32 ended with
  5.20 +/- 0.42 conflicts, while every unsuccessful GA run ended with exactly 1 conflict.
- **Effect of N:** Search effort grew steeply with N. For configuration A the mean number
  of evaluations to the first solution rose from 100 (N = 4) to 355 (N = 8),
  23306 (N = 16) and 289919 (N = 32), and the mean time per run from about 0.0005 s to
  0.53 s. Variation grew as well: at N = 16 and N = 32 the standard deviation is about as
  large as the mean or larger (e.g. A at N = 32: 289919 +/- 359644, range 6274-910814),
  so individual runs differ strongly depending on the seed. The N = 32 convergence chart
  shows a fast drop from about 11 to 1-2 conflicts in the first few hundred generations,
  followed by a long plateau at about one conflict: removing the last conflict is the
  hardest part of the search.
- **H2 (selection method): not supported.** Tournament selection (A) and rank selection (B)
  reached the same success rates at every board size (100 % / 100 % up to N = 16,
  90 % / 90 % at N = 32). A did not need fewer evaluations than B: 355 vs 296 at N = 8,
  23306 vs 23571 at N = 16 and 289919 vs 210680 at N = 32. These differences are small
  compared with the standard deviations, so with 10 runs no clear difference between the
  two selection methods can be claimed. At N = 8 all runs finished within 8 generations,
  so the convergence curves are based on very few runs after the first generations and
  are not informative for this comparison.
- **H3 (mutation rate): partly supported.** The prediction that the low mutation
  probability (C, 0.02) lowers the success rate at N = 32 was not confirmed: C solved
  9/10 runs, the same as A. C failed one run at N = 16 (90 % vs 100 % for A), which is
  only a weak hint. The prediction that the higher mutation probability (D, 0.30)
  performs at least as well as A was supported: at N = 32, D was the only GA
  configuration that solved all 10 runs, with the lowest mean number of evaluations
  (99776 +/- 193978 vs 289919 +/- 359644 for A) and the lowest mean time (0.17 s vs
  0.53 s). In the N = 32 convergence chart all D runs had finished by about generation
  6400, while A and C still had runs at one conflict when the evaluation budget ran out
  (about generation 10200). This suggests that more mutation helps the population leave
  the one-conflict plateau.
- **Limitations:** Only 10 seeds per setting were used, so a single run changes a success
  rate by 10 percentage points, and the large standard deviations mean that most
  differences in evaluations are not conclusive. Only three mutation probabilities, one
  population size (100), one crossover operator (OX) and one tournament size (3) were
  tested, and the budgets were chosen from a pilot with configuration A only. At N = 4 the
  GA's evaluation count cannot be lower than the population size. Execution time is CPU
  time on one computer and includes the GA's extra work per evaluation (selection,
  crossover, sorting), which the evaluation count does not capture. Results may differ
  with other budgets or parameter values.