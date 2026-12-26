# Contribution Table

| Task / Module | Main contributor | Reviewer | Evidence |
|---|---|---|---|
| Repository setup and folder structure | Ediz Talha Avcıl | Sıla Özalp | Commit "Add project skeleton" |
| Shared types header (include/types.h) | Ediz Talha Avcıl | Sıla Özalp | Commit history of include/types.h |
| Module header files (include/*.h, 14 files) | Ediz Talha Avcıl | Sıla Özalp | Commit "Add module headers" |
| Test plan (docs/test_plan.md) | Ediz Talha Avcıl | Sıla Özalp | Commit "Add test plan" |
| Contribution table and AI usage log | Sıla Özalp | Ediz Talha Avcıl | Commit "Add contribution table and AI usage log" |
| Phase 1: RNG, individual, fitness, validator, selection (src/*.c) + tests 1-5 | Ediz Talha Avcıl | Sıla Özalp | Phase 1 commits, tests/test_a.c (11 passed, 0 failed) |
| Phase 1: crossover, mutation, population, logger (src/*.c) + tests 6-11 | Sıla Özalp | Ediz Talha Avcıl | Phase 1 commits, tests/test_b.c (9 passed, 0 failed) |
| Phase 2: GA loop, random search, console UI, main (src/*.c) + tests 13-16 | Ediz Talha Avcıl | Sıla Özalp | Phase 2 commits, tests/test_c.c (6 passed, 0 failed) |
| Phase 2: config validation, batch experiment mode, Makefile + tests 12, 17 | Sıla Özalp | Ediz Talha Avcıl | Phase 2 commits, tests/test_d.c (13 passed, 0 failed) |
| Phase 3: experimental plan | Ediz Talha Avcıl, Sıla Özalp | - | docs/experiment_plan.md (commit "Add experimental plan") |
| Phase 3: summarize tool, pilot runs and budgets | Ediz Talha Avcıl | Sıla Özalp | tools/summarize.c, results/pilot.csv, results/pilot_summary.md |
| Phase 3: batch logging, convergence tool, Makefile tools target | Sıla Özalp | Ediz Talha Avcıl | src/experiment.c, include/experiment.h, tools/convergence.c, Makefile |
| Phase 3: main experiment run (200 runs) and summary table | Sıla Özalp | Ediz Talha Avcıl | results/experiment_results.csv, results/summary.md, results/logs/ |
| Phase 3: cross-platform reproducibility check | Ediz Talha Avcıl | Sıla Özalp | results/repro_check_mac.csv, results/repro_check_mac_summary.md |
| Phase 3: convergence data and charts (N=8, N=32), findings for all board sizes | Ediz Talha Avcıl | Sıla Özalp | results/convergence_N8.csv, results/convergence_N32.csv, docs/figures/, Findings section of docs/experiment_plan.md |