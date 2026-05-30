#ifndef OPTICS_H
#define OPTICS_H

#include "physics_common.h"

extern Formula optics_formulas[];
extern int optics_formula_count;

int optics_menu(void);
void optics_run_calculation(int choice);
void optics_show_info(int choice);
void optics_init(void);

#endif
