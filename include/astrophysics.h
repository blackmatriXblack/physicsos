#ifndef ASTROPHYSICS_H
#define ASTROPHYSICS_H

#include "physics_common.h"

extern Formula astro_formulas[];
extern int astro_formula_count;

int astro_menu(void);
void astro_run_calculation(int choice);
void astro_show_info(int choice);
void astro_init(void);

#endif
