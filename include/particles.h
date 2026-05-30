#ifndef PARTICLES_H
#define PARTICLES_H

#include "physics_common.h"

extern Particle particles[];
extern int particle_count;

void particles_menu(void);
void particles_init(void);

#endif
