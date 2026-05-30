#ifndef ELECTROMAGNETISM_H
#define ELECTROMAGNETISM_H

#include "physics_common.h"

extern Formula electromagnetism_formulas[];
extern int electromagnetism_formula_count;

int electromagnetism_menu(void);
void electromagnetism_run_calculation(int choice);
void electromagnetism_show_info(int choice);
void electromagnetism_init(void);

#endif
