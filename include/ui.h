#ifndef UI_H
#define UI_H
#include "types.h"

void ui_run(void);                            /* main menu loop */
void ui_print_result(const RunResult *res);   /* prints outcome, board or coordinate list */

#endif