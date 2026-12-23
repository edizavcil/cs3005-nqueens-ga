#ifndef CONFIG_H
#define CONFIG_H
#include "types.h"

void config_set_defaults(GAConfig *cfg);
int validate_config(const GAConfig *cfg, char *msg, int msg_size);
    /* returns 0 if valid; -1 if invalid and writes the reason into msg */

#endif