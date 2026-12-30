# AI Usage Log

| Date | Student | Tool | Purpose | How the output was verified / corrected |
|---|---|---|---|---|
| 2026-12-23 | Ediz, Sıla | Claude | Understanding the project specification and choosing Project 3 | Compared the summary with the original PDF requirements |
| 2026-12-23 | Ediz, Sıla | Claude | Planning the module structure and the division of work | Checked the split against the PDF's suggested division and module list |
| 2026-12-23 | Ediz | Claude | Drafting the module header files (include/*.h) | Checked every header with gcc -fsyntax-only; reviewed each prototype against the PDF requirements |
| 2026-12-23 | Ediz | Claude | Drafting the test plan (docs/test_plan.md) | Calculated expected results by hand (e.g. [0,1,2,3] has 6 conflicting pairs); mapped tests to PDF section 13 |
| 2026-12-24 | Ediz | Claude | Drafting the shared types header (include/types.h) | Compiled all headers together; checked deep-copy and ownership rules |
| 2026-12-25 | Sıla | Claude | Windows setup help (MSYS2, Git, VS Code); diagnosing a PATH problem and a wrong Git client (GitHub Desktop) | Verified with gcc --version, mingw32-make --version and git --version |
| 2026-12-25 | Ediz | Claude | Generating Phase 1 code: rng.c, individual.c, fitness.c, validator.c, selection.c, tests/test_a.c | Compiled with -Wall -Wextra (no warnings); 11 passed, 0 failed; checked memory with -fsanitize=address; reviewed by Sıla |
| 2026-12-25 | Sıla | Claude | Generating Phase 1 code: crossover.c, mutation.c, population.c, logger.c, tests/test_b.c | Compiled with -Wall -Wextra; 9 passed, 0 failed; fixed a build error caused by an unsaved test file; checked the OX example by hand ([6,5,2,3,4,1,0,7]); reviewed by Ediz |
| 2026-12-25 | Ediz | Claude | Generating Phase 2 code: ga.c, random_search.c, ui.c, main.c, tests/test_c.c | Compiled with -Wall -Wextra; 6 passed, 0 failed; tested invalid menu inputs by hand; same seed gave identical results on Mac and Windows; reviewed by Sıla |
| 2026-12-25 | Sıla | Claude | Generating Phase 2 code: config.c, experiment.c, Makefile, tests/test_d.c | Compiled with -Wall -Wextra; 13 passed, 0 failed; make test runs all 39 checks on Windows and Mac; reviewed by Ediz |
| 2026-12-25 | Ediz, Sıla | Claude | Drafting the experimental plan and hypotheses | Checked that the plan covers every item in PDF section 12; budgets were decided by our own pilot runs |
| 2026-12-25 | Ediz | Claude | Generating tools/summarize.c | Compared its output with values counted by hand from the pilot CSV; checked that evaluation means use successful runs only |
| 2026-12-25 | Sıla | Claude | Generating logging support in experiment.c and tools/convergence.c | Checked log file names; checked that generations after a run ends are left empty, not zero; all 39 tests still pass |
| 2026-12-26 | Ediz | Claude | Guidance for the reproducibility check, Google Sheets charts, and drafting the Findings text | Success and evaluation counts on macOS matched the Windows run exactly; fixed a chart error caused by the Turkish locale (decimal point read as thousands separator); checked every number in the Findings against results/summary.md |
| 2026-12-30 | Ediz, Sıla | Claude | Drafting the README, test document, AI-use statement, technical report and the video guide with speaking scripts | Checked every number against results/summary.md and docs/test_run_output.txt; ran manual tests M1-M4 ourselves; read and revised the report and scripts together |