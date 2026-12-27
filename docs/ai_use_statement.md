# AI-Use Statement

**Tool used:** Claude (Anthropic), through the chat interface.

**Main purposes**
- Understanding the project specification and choosing among the three projects.
- Planning the module structure, the shared header contract and the division of work.
- Generating code for the modules, tests, Makefile and analysis tools, which we then
  compiled, tested and reviewed.
- Setting up the development environment on macOS and Windows and diagnosing tool
  problems (PATH, Git client, Git divergent branches).
- Drafting the experimental plan, the findings, the README, the test document and the
  report.

**How we verified and corrected the outputs (examples)**
- All code is compiled with `-Wall -Wextra -std=c11`; we kept no warnings. All 39
  automated checks pass (`docs/test_run_output.txt`), and AddressSanitizer reported no
  memory errors.
- Expected test results were calculated by hand, e.g. [0,1,2,3] has 6 conflicting pairs,
  the order-crossover example gives [6,5,2,3,4,1,0,7], and the budget test stops after
  100 + 9 x 98 = 982 evaluations.
- We repeated the N = 8 experiment on a second computer (macOS) and got identical success
  and evaluation counts, which confirmed reproducibility.
- We found and fixed problems ourselves during the work: a build error caused by an
  unsaved test file, a misnamed test file (tests_d.c), committed macOS debug folders
  (.dSYM), and wrong charts caused by the Turkish spreadsheet locale reading the decimal
  point as a thousands separator.
- The evaluation budgets were set by our own pilot runs, and every number in the report
  was checked against `results/summary.md` and `docs/test_run_output.txt`.
- Both team members reviewed each other's modules and can explain every function.

A detailed, dated log of AI use is in `docs/ai_usage_log.md`.