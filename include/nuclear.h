#ifndef NUCLEAR_H
#define NUCLEAR_H

#include "physics_common.h"

extern Formula nuclear_formulas[];
extern int nuclear_formula_count;

int nuclear_menu(void);
void nuclear_run_calculation(int choice);
void nuclear_show_info(int choice);
void nuclear_init(void);

#endif
