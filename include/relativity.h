#ifndef RELATIVITY_H
#define RELATIVITY_H

#include "physics_common.h"

extern Formula relativity_formulas[];
extern int relativity_formula_count;

int relativity_menu(void);
void relativity_run_calculation(int choice);
void relativity_show_info(int choice);
void relativity_init(void);

#endif
