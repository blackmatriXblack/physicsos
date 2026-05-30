#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "../include/physics_common.h"
#include "../include/particlephys.h"

Formula particle_formulas[] = {
    {1,"Running Coupling (QCD)","α_s=12π/(33-2N_f)·ln(Q²/Λ²)","Strong coupling",
     {"Q² (GeV²)","Λ (GeV)","N_f"}, ""},
    {2,"Mandelstam s","s=(p₁+p₂)²","Invariant s",
     {"p₁ (GeV)","p₂ (GeV)"}, "GeV²"},
    {3,"Decay Width","Γ=ħ/τ","Particle decay rate",
     {"τ (s)"}, "eV"},
    {4,"Branching Ratio","BR=Γ_i/Γ_total","Decay fraction",
     {"Γ_i (eV)","Γ_total (eV)"}, ""},
    {5,"Neutrino Oscillations","P=sin²(2θ)·sin²(Δm²L/4E)","Flavor change",
     {"sin²(2θ)","Δm² (eV²)","L (km)","E (GeV)"}, ""},
    {6,"Planck Mass","M_Pl=√(ħc/G)","Quantum gravity scale",""},
    {7,"GUT Scale","E_GUT≈10¹⁶GeV","Grand unification",""},
    {8,"Asymmetry Parameter","A=(σ_L-σ_R)/(σ_L+σ_R)","Parity violation",
     {"σ_L","σ_R"}, ""},
    {9,"CKM Matrix (2 flavor)","","Quark mixing",
     {"V_ud","V_us","V_cd","V_cs"}, ""},
    {10,"Anomalous Magnetic Moment","a=(g-2)/2","Muon anomaly",""},
};
int particle_formula_count = sizeof(particle_formulas) / sizeof(particle_formulas[0]);

void particlephys_init(void){printf("  [PP] %d formulas loaded.\n",particle_formula_count);}
int particlephys_menu(void){for(int i=0;i<particle_formula_count;i++)printf("  %2d. %s: %s\n",i+1,particle_formulas[i].name,particle_formulas[i].formula);printf("\n  0. Back\n  Choice: ");int c;scanf("%d",&c);while(getchar()!='\n');return c;}
void particlephys_run_calculation(int choice){
    if(choice<1||choice>particle_formula_count)return;Formula *f=&particle_formulas[choice-1];double v[6]={0};int n=0;
    while(n<6&&f->params[n][0]){printf("  %s: ",f->params[n]);scanf("%lf",&v[n]);while(getchar()!='\n');n++;}double r=0;
    switch(choice){
        case 1: r=12*M_PI/((33-2*v[2])*log(v[0]/(v[1]*v[1]))); break;
        case 2: r=v[0]*v[0]+2*v[0]*v[1]+v[1]*v[1]; break;
        case 3: r=6.582119569e-16/v[0]; break;
        case 4: r=v[0]/v[1]; break;
        case 5: r=v[0]*pow(sin(v[1]*v[2]/(4*v[3])),2); break;
        case 8: r=(v[0]-v[1])/(v[0]+v[1]); break;
        default: printf("  N/A\n"); return;
    }
    printf("\n  Result: %.6g %s\n",r,f->result_unit);
}
void particlephys_show_info(int choice){
    if(choice<1||choice>particle_formula_count)return;Formula *f=&particle_formulas[choice-1];
    printf("  Formula: %s\n  Equation: %s\n  %s\n\n  Params:\n",f->name,f->formula,f->desc);
    for(int i=0;i<6&&f->params[i][0];i++)printf("    %s\n",f->params[i]);printf("\n  Unit: %s\n",f->result_unit);
}
