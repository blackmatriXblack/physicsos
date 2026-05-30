#ifndef QUANTUM_H
#define QUANTUM_H

#include "physics_common.h"

extern Formula quantum_formulas[];
extern int quantum_formula_count;

int quantum_menu(void);
void quantum_run_calculation(int choice);
void quantum_show_info(int choice);
void quantum_init(void);

#endif
