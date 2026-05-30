#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "../include/physics_common.h"
#include "../include/energy.h"

Formula energy_formulas[] = {
    {1,"Wind Power","P=½ρAv³","Wind turbine output",
     {"ρ (kg/m³)","A (m²)","v (m/s)"}, "W"},
    {2,"Solar Power","P=η·A·G","Solar panel output",
     {"η","A (m²)","G (W/m²)"}, "W"},
    {3,"Hydro Power","P=η·ρ·g·h·Q","Hydroelectric power",
     {"η","h (m)","Q (m³/s)"}, "W"},
    {4,"Nuclear Energy Density","E/m≈80TJ/kg","Energy per kg nuclear fuel",""},
    {5,"Specific Impulse","I_sp=F/(ṁ·g₀)","Rocket efficiency",
     {"F (N)","ṁ (kg/s)"}, "s"},
    {6,"Rocket Equation","Δv=I_sp·g₀·ln(m₀/m_f)","Tsiolkovsky equation",
     {"I_sp (s)","m₀ (kg)","m_f (kg)"}, "m/s"},
    {7,"Carnot Limit","η_max=1-T_c/T_h","Max efficiency",
     {"T_c (K)","T_h (K)"}, ""},
    {8,"Betz Limit","C_p_max=16/27≈0.593","Max wind efficiency",""},
    {9,"Carbon Footprint","CO₂=E·EF","Emissions from energy",
     {"E (kWh)","EF (kg/kWh)"}, "kg"},
    {10,"EROI","EROI=E_out/E_in","Energy return on investment",
     {"E_out (J)","E_in (J)"}, ""},
};
int energy_formula_count = sizeof(energy_formulas) / sizeof(energy_formulas[0]);

void energy_init(void){printf("  [ENR] %d formulas loaded.\n",energy_formula_count);}
int energy_menu(void){for(int i=0;i<energy_formula_count;i++)printf("  %2d. %s: %s\n",i+1,energy_formulas[i].name,energy_formulas[i].formula);printf("\n  0. Back\n  Choice: ");int c;scanf("%d",&c);while(getchar()!='\n');return c;}
void energy_run_calculation(int choice){
    if(choice<1||choice>energy_formula_count)return;Formula *f=&energy_formulas[choice-1];double v[6]={0};int n=0;
    while(n<6&&f->params[n][0]){printf("  %s: ",f->params[n]);scanf("%lf",&v[n]);while(getchar()!='\n');n++;}double r=0;
    switch(choice){
        case 1: r=0.5*v[0]*v[1]*v[2]*v[2]*v[2]; break;
        case 2: r=v[0]*v[1]*v[2]; break;
        case 3: r=v[0]*1000*9.81*v[1]*v[2]; break;
        case 5: r=v[0]/(v[1]*9.80665); break;
        case 6: r=v[0]*9.80665*log(v[1]/v[2]); break;
        case 7: r=1-v[0]/v[1]; break;
        case 9: r=v[0]*v[1]; break;
        case 10: r=v[0]/v[1]; break;
        default: printf("  N/A\n"); return;
    }
    printf("\n  Result: %.6g %s\n",r,f->result_unit);
}
void energy_show_info(int choice){
    if(choice<1||choice>energy_formula_count)return;Formula *f=&energy_formulas[choice-1];
    printf("  Formula: %s\n  Equation: %s\n  %s\n\n  Params:\n",f->name,f->formula,f->desc);
    for(int i=0;i<6&&f->params[i][0];i++)printf("    %s\n",f->params[i]);printf("\n  Unit: %s\n",f->result_unit);
}
