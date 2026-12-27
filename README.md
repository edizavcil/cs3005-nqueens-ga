# N-Queens Genetic Algorithm Solver (CS3005 Term Project 3)

A console application in C that searches for N-Queens solutions with a configurable
genetic algorithm (GA), compares it with a random-search baseline, and runs
reproducible batch experiments.

Team: Ediz Talha Avcıl, Sıla Özalp

## Dependencies
- A C11 compiler: `gcc` (MinGW-w64 UCRT64 via MSYS2 on Windows, Apple clang on macOS)
- GNU make (`mingw32-make` on Windows, `make` on macOS/Linux)
- No external libraries (the analysis tool links the standard math library)

## Build
| Command (macOS/Linux) | Command (Windows) | Result |
|---|---|---|
| `make` | `mingw32-make` | Builds the application `nqueens` |
| `make test` | `mingw32-make test` | Builds and runs all automated tests (39 checks) |
| `make tools` | `mingw32-make tools` | Builds the analysis tools `summarize` and `convergence` |
| `make clean` | `mingw32-make clean` | Removes all built files |

All code compiles with `-Wall -Wextra -std=c11` without warnings.

## Run
macOS/Linux: `./nqueens` · Windows: `.\nqueens.exe`

Main menu:
```
1) Run genetic algorithm
2) Run random search baseline
3) Run batch experiment
4) Show current GA settings
0) Exit
```
Every question shows a default value in brackets; press Enter to keep it.
Invalid input is rejected and the question is asked again.

### Example: single GA run (option 1)
Press Enter for every setting to solve N = 8 with the defaults
(population 100, tournament size 3, OX crossover 0.9, swap mutation 0.1, 2 elites, seed 1).
Answer `y` to "Save per-generation log to CSV?" to write `results/ga_log.csv`.
The result shows whether a validated solution was found, the termination reason,
the best chromosome, conflicts, generations, evaluations, time and the board
(coordinate list for N > 20).

### Example: random search (option 2)
Enter N, the evaluation budget and the seed. Uses the same representation and
validator as the GA.

### Example: batch experiment (option 3)
Asks for board sizes with a budget for each, repetitions, base seed (repetition r uses
seed base + r), mutation probabilities for configurations A-D, which configurations to
run, whether to include random search, whether to save per-generation logs (folder must
exist), and the output CSV file. One CSV row is written per run.

Configurations: A = tournament + baseline mutation, B = rank + baseline mutation,
C = tournament + lower mutation, D = tournament + higher mutation (all swap mutation).

## Analysis tools
```
./summarize results/experiment_results.csv results/summary.md
./convergence results/logs 32 1 10 results/convergence_N32.csv A C D
```
- `summarize`: success rate, evaluations to solution (successful runs only), time and
  final conflicts per board size and configuration, as a Markdown table.
- `convergence`: per-generation mean best conflict count over the runs still running
  at each generation (runs that ended early are not extended).

## Reproducing the experiments
See `docs/experiment_plan.md` for the research question, hypotheses, settings and
budgets. Main run: menu option 3 with N = 4, 8, 16, 32 and budgets 10000, 50000,
200000, 1000000; 10 repetitions; base seed 1; configurations ABCD; random search on;
logs saved to `results/logs`.

## Repository layout
| Path | Content |
|---|---|
| `include/` | Header files (shared types and module interfaces) |
| `src/` | Application source (one module per GA component, UI, batch mode) |
| `tests/` | Automated tests (`test_a.c` ... `test_d.c`) |
| `tools/` | Analysis tools (`summarize.c`, `convergence.c`) |
| `results/` | Raw experiment results, pilot runs, summaries, logs, convergence data |
| `docs/` | Experiment plan, test document, test run output, figures, contribution table, AI usage |

## Sample input and test data
The application takes no input files; all input is entered in the menu.
Test data is built inside the test programs (known chromosomes, fixed seeds).
Raw experiment data used in the report is in `results/`.