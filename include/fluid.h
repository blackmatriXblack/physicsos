#ifndef FLUID_H
#define FLUID_H

#include "physics_common.h"

extern Formula fluid_formulas[];
extern int fluid_formula_count;

int fluid_menu(void);
void fluid_run_calculation(int choice);
void fluid_show_info(int choice);
void fluid_init(void);

#endif
