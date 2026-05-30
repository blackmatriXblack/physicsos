#ifndef MECHANICS_H
#define MECHANICS_H

#include "physics_common.h"

extern Formula mechanics_formulas[];
extern int mechanics_formula_count;

int mechanics_menu(void);
void mechanics_run_calculation(int choice);
void mechanics_show_info(int choice);
void mechanics_init(void);

#endif
