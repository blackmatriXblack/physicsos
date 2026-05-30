#ifndef THERMODYNAMICS_H
#define THERMODYNAMICS_H

#include "physics_common.h"

extern Formula thermodynamics_formulas[];
extern int thermodynamics_formula_count;

int thermodynamics_menu(void);
void thermodynamics_run_calculation(int choice);
void thermodynamics_show_info(int choice);
void thermodynamics_init(void);

#endif
