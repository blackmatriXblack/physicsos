#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "../include/physics_common.h"
#include "../include/fluid.h"

Formula fluid_formulas[] = {
    {1,"Hydrostatic Pressure","P=ρgh","Pressure in fluid column",
     {"ρ (kg/m³)","g (m/s²)","h (m)"}, "Pa"},
    {2,"Archimedes Principle","F_b=ρgV","Buoyant force",
     {"ρ (kg/m³)","V (m³)"}, "N"},
    {3,"Volume Flow Rate","Q=Av","Flow rate",
     {"A (m²)","v (m/s)"}, "m³/s"},
    {4,"Venturi Effect","P₁+½ρv₁²=P₂+½ρv₂²","Pressure-speed tradeoff",
     {"P₁ (Pa)","v₁ (m/s)","P₂ (Pa)","ρ (kg/m³)"}, "Pa"},
    {5,"Torricelli's Law","v=√(2gh)","Efflux speed",
     {"h (m)"}, "m/s"},
    {6,"Viscosity (Newtonian)","τ=μ·dv/dy","Shear stress",
     {"μ (Pa·s)","dv/dy (s⁻¹)"}, "Pa"},
    {7,"Stokes' Law","F_d=6πηrv","Drag on sphere",
     {"η (Pa·s)","r (m)","v (m/s)"}, "N"},
    {8,"Drag Force","F_d=½ρv²C_dA","Quadratic drag",
     {"ρ (kg/m³)","v (m/s)","C_d","A (m²)"}, "N"},
    {9,"Surface Tension","γ=F/L","Force per length",
     {"F (N)","L (m)"}, "N/m"},
    {10,"Capillary Rise","h=2γ·cos(θ)/(ρgr)","Liquid height in tube",
     {"γ (N/m)","θ (°)","ρ (kg/m³)","r (m)"}, "m"},
    {11,"Reynolds Number","Re=ρvL/η","Turbulence indicator",
     {"ρ (kg/m³)","v (m/s)","L (m)","η (Pa·s)"}, ""},
    {12,"Poiseuille's Law","Q=πr⁴ΔP/8ηL","Pipe flow rate",
     {"r (m)","ΔP (Pa)","η (Pa·s)","L (m)"}, "m³/s"},
    {13,"Pascal's Principle","P=F/A","Pressure transmission",
     {"F (N)","A (m²)"}, "Pa"},
    {14,"Manometer","P=ρgh","Pressure measurement",
     {"ρ (kg/m³)","h (m)"}, "Pa"},
    {15,"Continuity Equation","A₁v₁=A₂v₂","Flow conservation",
     {"A₁ (m²)","v₁ (m/s)","A₂ (m²)"}, "m/s"},
};
int fluid_formula_count = sizeof(fluid_formulas) / sizeof(fluid_formulas[0]);

void fluid_init(void){printf("  [FLD] %d formulas loaded.\n",fluid_formula_count);}
int fluid_menu(void){for(int i=0;i<fluid_formula_count;i++)printf("  %2d. %s: %s\n",i+1,fluid_formulas[i].name,fluid_formulas[i].formula);printf("\n  0. Back\n  Choice: ");int c;scanf("%d",&c);while(getchar()!='\n');return c;}
void fluid_run_calculation(int choice){
    if(choice<1||choice>fluid_formula_count)return;Formula *f=&fluid_formulas[choice-1];double v[6]={0};int n=0;
    while(n<6&&f->params[n][0]){printf("  %s: ",f->params[n]);scanf("%lf",&v[n]);while(getchar()!='\n');n++;}double r=0;
    switch(choice){
        case 1: r=v[0]*v[1]*v[2]; break;
        case 2: r=v[0]*v[1]; break;
        case 3: r=v[0]*v[1]; break;
        case 4: r=v[0]+0.5*v[3]*v[1]*v[1]-0.5*v[3]*v[2]*v[2]; break;
        case 5: r=sqrt(2*9.81*v[0]); break;
        case 6: r=v[0]*v[1]; break;
        case 7: r=6*M_PI*v[0]*v[1]*v[2]; break;
        case 8: r=0.5*v[0]*v[1]*v[1]*v[2]*v[3]; break;
        case 9: r=v[0]/v[1]; break;
        case 10: r=2*v[0]*cos(v[1]*M_PI/180.0)/(v[2]*9.81*v[3]); break;
        case 11: r=v[0]*v[1]*v[2]/v[3]; break;
        case 12: r=M_PI*v[0]*v[0]*v[0]*v[0]*v[1]/(8*v[2]*v[3]); break;
        case 13: r=v[0]/v[1]; break;
        case 14: r=v[0]*9.81*v[1]; break;
        case 15: r=v[0]*v[1]/v[2]; break;
        default: printf("  N/A\n"); return;
    }
    printf("\n  Result: %.6g %s\n",r,f->result_unit);
}
void fluid_show_info(int choice){
    if(choice<1||choice>fluid_formula_count)return;Formula *f=&fluid_formulas[choice-1];
    printf("  Formula: %s\n  Equation: %s\n  %s\n\n  Params:\n",f->name,f->formula,f->desc);
    for(int i=0;i<6&&f->params[i][0];i++)printf("    %s\n",f->params[i]);printf("\n  Unit: %s\n",f->result_unit);
}
