#ifndef CHAOS_H
#define CHAOS_H

#include "physics_common.h"

extern Formula chaos_formulas[];
extern int chaos_formula_count;

int chaos_menu(void);
void chaos_run_calculation(int choice);
void chaos_show_info(int choice);
void chaos_init(void);

#endif
