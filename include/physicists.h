#ifndef PHYSICISTS_H
#define PHYSICISTS_H

#include "physics_common.h"

extern Physicist physicists[];
extern int physicist_count;

int physicists_menu(void);
void physicists_show_bio(int choice);
void physicists_init(void);

#endif
