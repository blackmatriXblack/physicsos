#ifndef PARTICLEPHYS_H
#define PARTICLEPHYS_H

#include "physics_common.h"

extern Formula particle_formulas[];
extern int particle_formula_count;

int particlephys_menu(void);
void particlephys_run_calculation(int choice);
void particlephys_show_info(int choice);
void particlephys_init(void);

#endif
