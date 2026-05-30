#ifndef WAVES_H
#define WAVES_H

#include "physics_common.h"

extern Formula waves_formulas[];
extern int waves_formula_count;

int waves_menu(void);
void waves_run_calculation(int choice);
void waves_show_info(int choice);
void waves_init(void);

#endif
