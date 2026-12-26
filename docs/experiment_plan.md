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
(Filled in after the experiments.)