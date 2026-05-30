#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "../include/physics_common.h"
#include "../include/relativity.h"

Formula relativity_formulas[] = {
    {1,"Time Dilation","Δt'=γΔt","Moving clock slows",
     {"Proper time (s)","γ"}, "s"},
    {2,"Lorentz Factor","γ=1/√(1-v²/c²)","Relativistic gamma",
     {"Velocity (m/s)"}, ""},
    {3,"Length Contraction","L'=L/γ","Moving length shrinks",
     {"Proper length (m)","γ"}, "m"},
    {4,"Relativistic Mass","m=γm₀","Mass increase",
     {"Rest mass (kg)","γ"}, "kg"},
    {5,"Relativistic Momentum","p=γm₀v","High-speed momentum",
     {"Rest mass (kg)","γ","v (m/s)"}, "kg·m/s"},
    {6,"Rel KE","K=(γ-1)m₀c²","Relativistic kinetic energy",
     {"Rest mass (kg)","γ"}, "J"},
    {7,"Total Energy","E=γm₀c²","Mass-energy equivalence",
     {"Rest mass (kg)","γ"}, "J"},
    {8,"Rest Energy","E₀=m₀c²","Energy of mass at rest",
     {"Rest mass (kg)"}, "J"},
    {9,"Energy-Momentum","E²=(pc)²+(m₀c²)²","Full relativistic energy",
     {"Momentum (kg·m/s)","Rest mass (kg)"}, "J²"},
    {10,"Velocity Addition","u'=(u+v)/(1+uv/c²)","Einstein addition",
     {"u (m/s)","v (m/s)"}, "m/s"},
    {11,"Relativistic Doppler","f'=f·√((1+β)/(1-β))","Light frequency shift",
     {"f (Hz)","β=v/c"}, "Hz"},
    {12,"Lorentz Transform (x)","x'=γ(x-vt)","Space transformation",
     {"x (m)","v (m/s)","t (s)","γ"}, "m"},
    {13,"Lorentz Transform (t)","t'=γ(t-vx/c²)","Time transformation",
     {"x (m)","v (m/s)","t (s)","γ"}, "s"},
    {14,"Spacetime Interval","Δs²=(cΔt)²-Δx²-Δy²-Δz²","Invariant interval",
     {"Δt (s)","Δx (m)","Δy (m)","Δz (m)"}, "m²"},
    {15,"Proper Time","dτ=dt/γ","Time in rest frame",
     {"dt (s)","γ"}, "s"},
    {16,"Rapidity","η=arctanh(v/c)","Hyperbolic velocity",
     {"v (m/s)"}, ""},
    {17,"Schwarzschild Radius","r_s=2GM/c²","Black hole event horizon",
     {"Mass (kg)"}, "m"},
    {18,"Gravitational Time Dilation","Δt'=Δt·√(1-2GM/rc²)","Time near mass",
     {"Mass (kg)","Radius (m)","Proper time (s)"}, "s"},
    {19,"Gravitational Redshift","z≈GM/rc²","","Mass (kg)","Radius (m)"},
    {20,"Friedmann Equation","H²=8πGρ/3-kc²/a²","Universe expansion",
     {"Density (kg/m³)","k","a"}, "s⁻²"},
};
int relativity_formula_count = sizeof(relativity_formulas) / sizeof(relativity_formulas[0]);

void relativity_init(void){printf("  [REL] %d formulas loaded.\n",relativity_formula_count);}
int relativity_menu(void){for(int i=0;i<relativity_formula_count;i++)printf("  %2d. %s: %s\n",i+1,relativity_formulas[i].name,relativity_formulas[i].formula);printf("\n  0. Back\n  Choice: ");int c;scanf("%d",&c);while(getchar()!='\n');return c;}

void relativity_run_calculation(int choice){
    if(choice<1||choice>relativity_formula_count)return;
    Formula *f=&relativity_formulas[choice-1]; double v[6]={0}; int n=0;
    while(n<6&&f->params[n][0]){printf("  %s: ",f->params[n]);scanf("%lf",&v[n]);while(getchar()!='\n');n++;}
    double r=0; const double c=299792458, G=6.67430e-11;
    switch(choice){
        case 1: r=v[0]*v[1]; break;
        case 2: r=1.0/sqrt(1-v[0]*v[0]/(c*c)); break;
        case 3: r=v[0]/v[1]; break;
        case 4: r=v[0]*v[1]; break;
        case 5: r=v[0]*v[1]*v[2]; break;
        case 6: r=(v[1]-1)*v[0]*c*c; break;
        case 7: r=v[1]*v[0]*c*c; break;
        case 8: r=v[0]*c*c; break;
        case 9: r=pow(v[0]*c,2)+pow(v[1]*c*c,2); break;
        case 10: r=(v[0]+v[1])/(1+v[0]*v[1]/(c*c)); break;
        case 11: r=v[0]*sqrt((1+v[1])/(1-v[1])); break;
        case 12: r=v[1]*(v[0]-v[1]*v[2]); break;
        case 13: r=v[1]*(v[2]-v[1]*v[0]/(c*c)); break;
        case 14: r=pow(c*v[0],2)-v[1]*v[1]-v[2]*v[2]-v[3]*v[3]; break;
        case 15: r=v[0]/v[1]; break;
        case 16: r=atanh(v[0]/c); break;
        case 17: r=2*G*v[0]/(c*c); break;
        case 18: r=v[2]*sqrt(1-2*G*v[0]/(c*c*v[1])); break;
        case 19: r=G*v[0]/(c*c*v[1]); break;
        default: printf("  N/A\n"); return;
    }
    printf("\n  Result: %.6g %s\n",r,f->result_unit);
}

void relativity_show_info(int choice){
    if(choice<1||choice>relativity_formula_count)return;
    Formula *f=&relativity_formulas[choice-1];
    printf("  Formula: %s\n  Equation: %s\n  %s\n\n  Params:\n",f->name,f->formula,f->desc);
    for(int i=0;i<6&&f->params[i][0];i++)printf("    %s\n",f->params[i]);
    printf("\n  Unit: %s\n",f->result_unit);
}
