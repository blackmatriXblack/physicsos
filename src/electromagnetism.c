#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "../include/physics_common.h"
#include "../include/electromagnetism.h"

Formula electromagnetism_formulas[] = {
    {1,"Coulomb's Law","F = k·q₁q₂/r²","Force between charges",
     {"q₁ (C)","q₂ (C)","Distance (m)"}, "N"},
    {2,"Electric Field (point)","E = k·q/r²","Field from point charge",
     {"Charge (C)","Distance (m)"}, "N/C"},
    {3,"Electric Potential (point)","V = k·q/r","Potential from point charge",
     {"Charge (C)","Distance (m)"}, "V"},
    {4,"Potential Energy","U = k·q₁q₂/r","Electrostatic PE",
     {"q₁ (C)","q₂ (C)","Distance (m)"}, "J"},
    {5,"Ohm's Law","V = IR","Voltage-current-resistance",
     {"Current (A)","Resistance (Ω)"}, "V"},
    {6,"Electrical Power","P = IV","Power in circuit",
     {"Current (A)","Voltage (V)"}, "W"},
    {7,"Joule Heating","P = I²R","Heat dissipated",
     {"Current (A)","Resistance (Ω)"}, "W"},
    {8,"Resistors Series","R_tot = R₁+R₂","Total series",
     {"R₁ (Ω)","R₂ (Ω)"}, "Ω"},
    {9,"Resistors Parallel","1/R_tot = 1/R₁+1/R₂","Total parallel",
     {"R₁ (Ω)","R₂ (Ω)"}, "Ω"},
    {10,"Capacitance","C = Q/V","Charge storage",
     {"Charge (C)","Voltage (V)"}, "F"},
    {11,"Parallel Plate","C = ε₀A/d","Capacitance of plates",
     {"Area (m²)","Separation (m)"}, "F"},
    {12,"Capacitors Series","1/C_tot = 1/C₁+1/C₂","Total series C",
     {"C₁ (F)","C₂ (F)"}, "F"},
    {13,"Capacitors Parallel","C_tot = C₁+C₂","Total parallel C",
     {"C₁ (F)","C₂ (F)"}, "F"},
    {14,"Energy in Capacitor","U = ½CV²","Stored energy",
     {"Capacitance (F)","Voltage (V)"}, "J"},
    {15,"RC Time Constant","τ = RC","Charging/discharging rate",
     {"R (Ω)","C (F)"}, "s"},
    {16,"RC Charging","V(t) = V₀(1-e^(-t/RC))","Capacitor charging",
     {"Source V (V)","R (Ω)","C (F)","Time (s)"}, "V"},
    {17,"RC Discharging","V(t) = V₀e^(-t/RC)","Capacitor discharging",
     {"Initial V (V)","R (Ω)","C (F)","Time (s)"}, "V"},
    {18,"Lorentz Force","F = qvB·sin(θ)","Force on moving charge in B field",
     {"Charge (C)","Velocity (m/s)","Field (T)","Angle (°)"}, "N"},
    {19,"Force on Wire","F = ILB·sin(θ)","Force on current wire",
     {"Current (A)","Length (m)","Field (T)","Angle (°)"}, "N"},
    {20,"B Field (wire)","B = μ₀I/2πr","Field around straight wire",
     {"Current (A)","Distance (m)"}, "T"},
    {21,"B Field (solenoid)","B = μ₀nI","Field inside solenoid",
     {"Turns/m","Current (A)"}, "T"},
    {22,"Faraday's Law","ε = -N·dΦ/dt","Induced EMF",
     {"Turns","Flux change (Wb/s)"}, "V"},
    {23,"Magnetic Flux","Φ = BA·cos(θ)","B field through area",
     {"Field (T)","Area (m²)","Angle (°)"}, "Wb"},
    {24,"Inductance","ε = -L·dI/dt","EMF from current change",
     {"Inductance (H)","dI/dt (A/s)"}, "V"},
    {25,"Energy in Inductor","U = ½LI²","Magnetic stored energy",
     {"Inductance (H)","Current (A)"}, "J"},
    {26,"RL Time Constant","τ = L/R","Inductor rate",
     {"L (H)","R (Ω)"}, "s"},
    {27,"LC Frequency","f = 1/(2π√(LC))","Resonant frequency",
     {"L (H)","C (F)"}, "Hz"},
    {28,"AC Impedance (R)","Z_R = R","","Resistance (Ω)"},
    {29,"AC Impedance (C)","Z_C = 1/(ωC)","","Capacitance (F)","ω (rad/s)"},
    {30,"AC Impedance (L)","Z_L = ωL","","L (H)","ω (rad/s)"},
    {31,"RLC Impedance","Z = √(R²+(ωL-1/ωC)²)","Total impedance",
     {"R (Ω)","ω","L (H)","C (F)"}, "Ω"},
    {32,"EM Wave Speed","c = 1/√(μ₀ε₀)","Speed of light",""},
    {33,"Poynting Vector","S = EB/μ₀","Energy flow","E (V/m)","B (T)"},
    {34,"Electric Dipole Moment","p = qd","","Charge (C)","Separation (m)"},
    {35,"Hall Voltage","V_H = IB/(nqd)","","I (A)","B (T)","n (m⁻³)","q (C)","d (m)"},
};
int electromagnetism_formula_count = sizeof(electromagnetism_formulas) / sizeof(electromagnetism_formulas[0]);

void electromagnetism_init(void) { printf("  [EM] %d formulas loaded.\n", electromagnetism_formula_count); }
int electromagnetism_menu(void) { for(int i=0;i<electromagnetism_formula_count;i++) printf("  %2d. %s: %s\n",i+1,electromagnetism_formulas[i].name,electromagnetism_formulas[i].formula); printf("\n  0. Back\n  Choice: "); int c; scanf("%d",&c); while(getchar()!='\n'); return c; }

void electromagnetism_run_calculation(int choice) {
    if(choice<1||choice>electromagnetism_formula_count) return;
    Formula *f=&electromagnetism_formulas[choice-1]; double v[6]={0}; int n=0;
    while(n<6&&f->params[n][0]){printf("  %s: ",f->params[n]);scanf("%lf",&v[n]);while(getchar()!='\n');n++;}
    double r=0; const double k=8.987551787e9, e0=8.8541878128e-12, u0=1.25663706212e-6;
    switch(choice){
        case 1: r=k*v[0]*v[1]/(v[2]*v[2]); break;
        case 2: r=k*v[0]/(v[1]*v[1]); break;
        case 3: r=k*v[0]/v[1]; break;
        case 4: r=k*v[0]*v[1]/v[2]; break;
        case 5: r=v[0]*v[1]; break;
        case 6: r=v[0]*v[1]; break;
        case 7: r=v[0]*v[0]*v[1]; break;
        case 8: r=v[0]+v[1]; break;
        case 9: r=1.0/(1.0/v[0]+1.0/v[1]); break;
        case 10: r=v[0]/v[1]; break;
        case 11: r=e0*v[0]/v[1]; break;
        case 12: r=1.0/(1.0/v[0]+1.0/v[1]); break;
        case 13: r=v[0]+v[1]; break;
        case 14: r=0.5*v[0]*v[1]*v[1]; break;
        case 15: r=v[0]*v[1]; break;
        case 16: r=v[0]*(1-exp(-v[3]/(v[1]*v[2]))); break;
        case 17: r=v[0]*exp(-v[3]/(v[1]*v[2])); break;
        case 18: r=v[0]*v[1]*v[2]*sin(v[3]*M_PI/180.0); break;
        case 19: r=v[0]*v[1]*v[2]*sin(v[3]*M_PI/180.0); break;
        case 20: r=u0*v[0]/(2*M_PI*v[1]); break;
        case 21: r=u0*v[0]*v[1]; break;
        case 22: r=-v[0]*v[1]; break;
        case 23: r=v[0]*v[1]*cos(v[2]*M_PI/180.0); break;
        case 24: r=-v[0]*v[1]; break;
        case 25: r=0.5*v[0]*v[1]*v[1]; break;
        case 26: r=v[0]/v[1]; break;
        case 27: r=1.0/(2*M_PI*sqrt(v[0]*v[1])); break;
        case 31: r=sqrt(v[0]*v[0]+pow(v[1]*v[2]-1.0/(v[1]*v[3]),2)); break;
        default: printf("  N/A\n"); return;
    }
    printf("\n  Result: %.6g %s\n", r, f->result_unit);
}

void electromagnetism_show_info(int choice) {
    if(choice<1||choice>electromagnetism_formula_count) return;
    Formula *f=&electromagnetism_formulas[choice-1];
    printf("  Formula: %s\n  Equation: %s\n  %s\n\n  Parameters:\n",f->name,f->formula,f->desc);
    for(int i=0;i<6&&f->params[i][0];i++) printf("    %s\n",f->params[i]);
    printf("\n  Unit: %s\n",f->result_unit);
}
