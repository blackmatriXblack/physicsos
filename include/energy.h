#ifndef ENERGY_H
#define ENERGY_H

#include "physics_common.h"

extern Formula energy_formulas[];
extern int energy_formula_count;

int energy_menu(void);
void energy_run_calculation(int choice);
void energy_show_info(int choice);
void energy_init(void);

#endif
