#ifndef GA_H
#define GA_H
#include "types.h"

int ga_run(const GAConfig *cfg, RunResult *res, const char *log_path);
    /* runs until solution / generation limit / evaluation budget;
       fills res; log_path NULL = no per-generation log.
       returns 0 = success, -1 = error */
void result_free(RunResult *res);   /* frees res->best */

#endif