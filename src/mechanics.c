#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "../include/physics_common.h"
#include "../include/mechanics.h"

Formula mechanics_formulas[] = {
    {1,"Newton's 2nd Law","F = ma","Force equals mass times acceleration",
     {"Force (N)","Mass (kg)","Acceleration (m/s²)"}, "N"},
    {2,"Kinetic Energy","K = ½mv²","Energy of motion",
     {"Mass (kg)","Velocity (m/s)"}, "J"},
    {3,"Gravitational Potential","U = mgh","PE due to gravity",
     {"Mass (kg)","Gravity (m/s²)","Height (m)"}, "J"},
    {4,"Hooke's Law","F = -kx","Spring force",
     {"Spring constant (N/m)","Displacement (m)"}, "N"},
    {5,"Spring PE","U = ½kx²","Energy in spring",
     {"Spring constant (N/m)","Displacement (m)"}, "J"},
    {6,"Work","W = F·d·cos(θ)","Work by force",
     {"Force (N)","Distance (m)","Angle (°)"}, "J"},
    {7,"Power","P = W/t","Rate of work",
     {"Work (J)","Time (s)"}, "W"},
    {8,"Momentum","p = mv","Quantity of motion",
     {"Mass (kg)","Velocity (m/s)"}, "kg·m/s"},
    {9,"Impulse","J = F·Δt","Change in momentum",
     {"Force (N)","Time (s)"}, "N·s"},
    {10,"Conservation of Momentum","m₁v₁+m₂v₂=m₁v₁'+m₂v₂'","Momentum conserved in collisions",
     {"m₁ (kg)","v₁ (m/s)","m₂ (kg)","v₂ (m/s)","v₁' (m/s)","v₂' (m/s)"}, "m/s"},
    {11,"Centripetal Force","F_c = mv²/r","Force toward center",
     {"Mass (kg)","Velocity (m/s)","Radius (m)"}, "N"},
    {12,"Centripetal Acceleration","a_c = v²/r","Circular acceleration",
     {"Velocity (m/s)","Radius (m)"}, "m/s²"},
    {13,"Angular Velocity","ω = v/r","Angular displacement rate",
     {"Velocity (m/s)","Radius (m)"}, "rad/s"},
    {14,"Torque","τ = rF·sin(θ)","Rotational force",
     {"Radius (m)","Force (N)","Angle (°)"}, "N·m"},
    {15,"Moment of Inertia (point)","I = mr²","Point mass inertia",
     {"Mass (kg)","Radius (m)"}, "kg·m²"},
    {16,"Moment of Inertia (rod)","I = 1/12 ML²","Rod about center",
     {"Mass (kg)","Length (m)"}, "kg·m²"},
    {17,"Moment of Inertia (disk)","I = ½MR²","Disk about center",
     {"Mass (kg)","Radius (m)"}, "kg·m²"},
    {18,"Moment of Inertia (sphere)","I = 2/5 MR²","Sphere about center",
     {"Mass (kg)","Radius (m)"}, "kg·m²"},
    {19,"Rotational KE","K_rot = ½Iω²","Rotating body energy",
     {"Inertia (kg·m²)","Ang vel (rad/s)"}, "J"},
    {20,"Angular Momentum","L = Iω","Rotational momentum",
     {"Inertia (kg·m²)","Ang vel (rad/s)"}, "kg·m²/s"},
    {21,"Newton's Gravitation","F = Gm₁m₂/r²","Universal gravity",
     {"m₁ (kg)","m₂ (kg)","Distance (m)"}, "N"},
    {22,"Universal Grav PE","U = -GMm/r","General gravitational PE",
     {"Mass (kg)","Other mass (kg)","Distance (m)"}, "J"},
    {23,"Escape Velocity","v_esc = √(2GM/r)","Escape gravity well",
     {"Mass (kg)","Radius (m)"}, "m/s"},
    {24,"Orbital Velocity","v_orb = √(GM/r)","Circular orbit speed",
     {"Mass (kg)","Radius (m)"}, "m/s"},
    {25,"Orbital Period","T = 2π√(r³/GM)","Period of circular orbit",
     {"Mass (kg)","Radius (m)"}, "s"},
    {26,"Friction Force","f = μN","Friction proportional to normal",
     {"Coefficient","Normal force (N)"}, "N"},
    {27,"Terminal Velocity","v_t = √(2mg/ρAC)","Constant falling speed",
     {"Mass (kg)","Gravity (m/s²)","Density (kg/m³)","Area (m²)","Drag coeff"}, "m/s"},
    {28,"Drag Force","F_d = ½ρv²C_dA","Air resistance",
     {"Density (kg/m³)","Velocity (m/s)","C_d","Area (m²)"}, "N"},
    {29,"Bernoulli's Principle","P + ½ρv² + ρgh = const","Fluid energy conservation",
     {"Pressure (Pa)","Density (kg/m³)","Velocity (m/s)","Height (m)"}, "Pa"},
    {30,"Continuity Equation","A₁v₁ = A₂v₂","Mass flow conservation",
     {"Area₁ (m²)","Velocity₁ (m/s)","Area₂ (m²)"}, "m/s"},
    {31,"Buoyant Force","F_b = ρgV","Archimedes' principle",
     {"Density (kg/m³)","Gravity (m/s²)","Volume (m³)"}, "N"},
    {32,"Pascal's Principle","P = F/A","Pressure transmission",
     {"Force (N)","Area (m²)"}, "Pa"},
    {33,"Simple Pendulum","T = 2π√(L/g)","Small-angle period",
     {"Length (m)","Gravity (m/s²)"}, "s"},
    {34,"SHM Spring Period","T = 2π√(m/k)","Mass on spring period",
     {"Mass (kg)","Spring constant (N/m)"}, "s"},
    {35,"SHM Position","x(t) = Acos(ωt+φ)","Harmonic position",
     {"Amplitude (m)","Ang freq (rad/s)","Phase","Time (s)"}, "m"},
    {36,"SHM Velocity","v = -Aωsin(ωt+φ)","Harmonic velocity",
     {"Amplitude (m)","Ang freq","Phase","Time (s)"}, "m/s"},
    {37,"SHM Acceleration","a = -Aω²cos(ωt+φ)","Harmonic acceleration",
     {"Amplitude (m)","Ang freq","Phase","Time (s)"}, "m/s²"},
    {38,"Kinematics (v)","v = v₀ + at","Velocity under constant accel",
     {"Initial v (m/s)","Accel (m/s²)","Time (s)"}, "m/s"},
    {39,"Kinematics (x)","Δx = v₀t + ½at²","Displacement",
     {"Initial v (m/s)","Time (s)","Accel (m/s²)"}, "m"},
    {40,"Kinematics (v²)","v² = v₀² + 2aΔx","Velocity-displacement relation",
     {"Initial v (m/s)","Accel (m/s²)","Displacement (m)"}, "m/s"},
    {41,"Projectile Range","R = v₀²sin(2θ)/g","Horizontal range",
     {"Initial v (m/s)","Angle (°)","Gravity (m/s²)"}, "m"},
    {42,"Max Height","h = v₀²sin²(θ)/2g","Peak height",
     {"Initial v (m/s)","Angle (°)","Gravity (m/s²)"}, "m"},
    {43,"Time of Flight","T = 2v₀sin(θ)/g","Total air time",
     {"Initial v (m/s)","Angle (°)","Gravity (m/s²)"}, "s"},
    {44,"Banked Curve (no friction)","v = √(rg·tan(θ))","Safe speed on curve",
     {"Radius (m)","Gravity (m/s²)","Angle (°)"}, "m/s"},
    {45,"Parallel Axis Theorem","I = I_cm + mh²","Inertia about offset axis",
     {"CM inertia (kg·m²)","Mass (kg)","Offset (m)"}, "kg·m²"},
    {46,"Center of Mass","R_cm = Σm_ir_i/Σm_i","Weighted average position",
     {"m₁ (kg)","x₁ (m)","m₂ (kg)","x₂ (m)"}, "m"},
    {47,"Elastic Collision (1D)","v₁' = ((m₁-m₂)v₁+2m₂v₂)/(m₁+m₂)","Velocity after elastic collision",
     {"m₁ (kg)","v₁ (m/s)","m₂ (kg)","v₂ (m/s)"}, "m/s"},
    {48,"Inelastic Collision","v' = (m₁v₁+m₂v₂)/(m₁+m₂)","Stick together collision",
     {"m₁ (kg)","v₁ (m/s)","m₂ (kg)","v₂ (m/s)"}, "m/s"},
    {49,"Restitution Coefficient","e = (v₂'-v₁')/(v₁-v₂)","Bounciness",
     {"v₁ (m/s)","v₂ (m/s)","v₁' (m/s)","v₂' (m/s)"}, ""},
    {50,"Rotational Power","P = τω","Rotational power",
     {"Torque (N·m)","Ang vel (rad/s)"}, "W"},
};
int mechanics_formula_count = sizeof(mechanics_formulas) / sizeof(mechanics_formulas[0]);

void mechanics_init(void) { printf("  [MECH] %d formulas loaded.\n", mechanics_formula_count); }

int mechanics_menu(void) {
    for (int i = 0; i < mechanics_formula_count; i++)
        printf("  %2d. %s: %s\n", i+1, mechanics_formulas[i].name, mechanics_formulas[i].formula);
    printf("\n  0. Back\n  Choice: ");
    int c; scanf("%d", &c); while(getchar()!='\n'); return c;
}

void mechanics_run_calculation(int choice) {
    if (choice < 1 || choice > mechanics_formula_count) return;
    Formula *f = &mechanics_formulas[choice-1];
    double vals[6] = {0}; int n = 0;
    while (n < 6 && f->params[n][0]) {
        printf("  %s: ", f->params[n]);
        if (scanf("%lf", &vals[n]) != 1) vals[n] = 0;
        while(getchar()!='\n'); n++;
    }
    double r = 0;
    switch (choice) {
        case 1: r = vals[0] * vals[1]; break;                         /* F = ma */
        case 2: r = 0.5 * vals[0] * vals[1] * vals[1]; break;        /* KE */
        case 3: r = vals[0] * vals[1] * vals[2]; break;              /* U = mgh */
        case 4: r = -vals[0] * vals[1]; break;                       /* Hooke */
        case 5: r = 0.5 * vals[0] * vals[1] * vals[1]; break;       /* Spring PE */
        case 6: r = vals[0] * vals[1] * cos(vals[2]*M_PI/180.0); break; /* Work */
        case 7: r = vals[0] / vals[1]; break;                        /* Power */
        case 8: r = vals[0] * vals[1]; break;                        /* Momentum */
        case 9: r = vals[0] * vals[1]; break;                        /* Impulse */
        case 10: r = (vals[0]*vals[1] + vals[2]*vals[3] - vals[0]*vals[4]) / vals[2]; break;
        case 11: r = vals[0] * vals[1]*vals[1] / vals[2]; break;     /* Centripetal */
        case 12: r = vals[0]*vals[0] / vals[1]; break;               /* a_c */
        case 13: r = vals[0] / vals[1]; break;                       /* omega */
        case 14: r = vals[0] * vals[1] * sin(vals[2]*M_PI/180.0); break; /* torque */
        case 15: r = vals[0] * vals[1] * vals[1]; break;              /* I = mr² */
        case 16: r = vals[0] * vals[1] * vals[1] / 12.0; break;      /* I rod */
        case 17: r = 0.5 * vals[0] * vals[1] * vals[1]; break;       /* I disk */
        case 18: r = 0.4 * vals[0] * vals[1] * vals[1]; break;       /* I sphere */
        case 19: r = 0.5 * vals[0] * vals[1] * vals[1]; break;       /* Rot KE */
        case 20: r = vals[0] * vals[1]; break;                        /* Ang mom */
        case 21: r = 6.67430e-11 * vals[0] * vals[1] / (vals[2]*vals[2]); break; /* Grav */
        case 22: r = -6.67430e-11 * vals[0] * vals[1] / vals[2]; break; /* U grav */
        case 23: r = sqrt(2*6.67430e-11*vals[0]/vals[1]); break;      /* escape v */
        case 24: r = sqrt(6.67430e-11*vals[0]/vals[1]); break;        /* orbital v */
        case 25: r = 2*M_PI*sqrt(vals[1]*vals[1]*vals[1]/(6.67430e-11*vals[0])); break; /* period */
        case 26: r = vals[0] * vals[1]; break;                        /* friction */
        case 27: r = sqrt(2*vals[0]*vals[1]/(vals[2]*vals[3]*vals[4])); break; /* terminal v */
        case 28: r = 0.5*vals[0]*vals[1]*vals[1]*vals[2]*vals[3]; break; /* drag */
        case 33: r = 2*M_PI*sqrt(vals[0]/vals[1]); break;             /* pendulum */
        case 34: r = 2*M_PI*sqrt(vals[0]/vals[1]); break;             /* SHM spring */
        case 38: r = vals[0] + vals[1]*vals[2]; break;                /* v = v0+at */
        case 39: r = vals[0]*vals[1] + 0.5*vals[2]*vals[1]*vals[1]; break; /* x = v0t+½at² */
        case 40: r = sqrt(vals[0]*vals[0] + 2*vals[1]*vals[2]); break; /* v² = v0²+2ax */
        case 41: r = vals[0]*vals[0]*sin(2*vals[1]*M_PI/180.0)/vals[2]; break; /* range */
        case 42: r = vals[0]*vals[0]*pow(sin(vals[1]*M_PI/180.0),2)/(2*vals[2]); break;
        case 43: r = 2*vals[0]*sin(vals[1]*M_PI/180.0)/vals[2]; break; /* time of flight */
        case 44: r = sqrt(vals[0]*vals[1]*tan(vals[2]*M_PI/180.0)); break; /* banked */
        case 45: r = vals[0] + vals[1]*vals[2]*vals[2]; break;        /* parallel axis */
        case 46: r = (vals[0]*vals[1] + vals[2]*vals[3])/(vals[0]+vals[2]); break; /* CM */
        case 47: r = ((vals[0]-vals[2])*vals[1]+2*vals[2]*vals[3])/(vals[0]+vals[2]); break;
        case 48: r = (vals[0]*vals[1]+vals[2]*vals[3])/(vals[0]+vals[2]); break;
        case 49: if(vals[1]-vals[0]!=0) r=(vals[3]-vals[2])/(vals[1]-vals[0]); break;
        case 50: r = vals[0] * vals[1]; break;
        default: printf("  Calculation not implemented for this formula.\n"); return;
    }
    printf("\n  Result: %.6g %s\n", r, f->result_unit);
}

void mechanics_show_info(int choice) {
    if (choice < 1 || choice > mechanics_formula_count) return;
    Formula *f = &mechanics_formulas[choice-1];
    printf("  Formula: %s\n", f->name);
    printf("  Equation: %s\n", f->formula);
    printf("  Description: %s\n\n", f->desc);
    printf("  Parameters:\n");
    for (int i = 0; i < 6 && f->params[i][0]; i++)
        printf("    %s\n", f->params[i]);
    printf("\n  Result unit: %s\n", f->result_unit);
}
