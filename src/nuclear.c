#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "../include/physics_common.h"
#include "../include/nuclear.h"

Formula nuclear_formulas[] = {
    {1,"Radioactive Decay","N=N₀e^(-λt)","Exponential decay",
     {"Initial N","λ (s⁻¹)","Time (s)"}, "nuclei"},
    {2,"Half-Life","t_½=ln(2)/λ","Time for half decay",
     {"λ (s⁻¹)"}, "s"},
    {3,"Mean Lifetime","τ=1/λ","Average lifetime",
     {"λ (s⁻¹)"}, "s"},
    {4,"Activity","A=λN","Decays per second",
     {"λ (s⁻¹)","N"}, "Bq"},
    {5,"Mass Defect","Δm=Z·mp+N·mn-m_nucl","Mass difference",
     {"Z","N","m_p (kg)","m_n (kg)","m_nucl (kg)"}, "kg"},
    {6,"Binding Energy","B=Δm·c²","Nuclear binding energy",
     {"Δm (kg)"}, "J"},
    {7,"Binding per Nucleon","B/A=Δm·c²/A","Avg binding per nucleon",
     {"B (J)","A"}, "J"},
    {8,"SEMF Volume Term","B_v=a_v·A","Volume contribution",
     {"A","a_v=15.56"}, "MeV"},
    {9,"SEMF Surface","B_s=-a_s·A^(2/3)","Surface contribution",
     {"A","a_s=17.23"}, "MeV"},
    {10,"SEMF Coulomb","B_c=-a_c·Z²/A^(1/3)","Coulomb contribution",
     {"Z","A","a_c=0.697"}, "MeV"},
    {11,"SEMF Asymmetry","B_a=-a_a·(A-2Z)²/A","Asymmetry term",
     {"A","Z","a_a=23.285"}, "MeV"},
    {12,"Nuclear Radius","R=R₀·A^(1/3)","Nuclear size",
     {"A"}, "m"},
    {13,"Fission Energy","E_fission≈200 MeV","U-235 fission",""},
    {14,"Fusion (D-T)","²H+³H→⁴He+n+17.6MeV","Deuterium-tritium",
     {"",""}, "MeV"},
    {15,"Q-Value","Q=(m_initial-m_final)c²","Reaction energy",
     {"m_i (kg)","m_f (kg)"}, "J"},
    {16,"Neutron Cross Section","σ=N_r/(N_t·Φ)","Interaction probability",
     {"Reactions","Targets","Flux (m⁻²·s⁻¹)"}, "m²"},
    {17,"SMM Formula (total)","B = a_vA - a_sA^(2/3) - a_cZ²/A^(1/3) - a_a(A-2Z)²/A + δ","Liquid drop model",
     {"A","Z"}, "MeV"},
    {18,"Geiger-Nuttall","logλ = a - b·Z/√(E_α)","Alpha decay half-life",
     {"Z","E_α (MeV)"}, "s⁻¹"},
    {19,"Pairing Term","δ = a_p·A^(-3/2)","Even-odd effect",
     {"A","a_p=11.4"}, "MeV"},
    {20,"Bethe Cycle Energy","4p→⁴He+26.73MeV","PP chain output",
     {"",""}, "MeV"},
};
int nuclear_formula_count = sizeof(nuclear_formulas) / sizeof(nuclear_formulas[0]);

void nuclear_init(void){printf("  [NUC] %d formulas loaded.\n",nuclear_formula_count);}
int nuclear_menu(void){for(int i=0;i<nuclear_formula_count;i++)printf("  %2d. %s: %s\n",i+1,nuclear_formulas[i].name,nuclear_formulas[i].formula);printf("\n  0. Back\n  Choice: ");int c;scanf("%d",&c);while(getchar()!='\n');return c;}

void nuclear_run_calculation(int choice){
    if(choice<1||choice>nuclear_formula_count)return;
    Formula *f=&nuclear_formulas[choice-1];double v[6]={0};int n=0;
    while(n<6&&f->params[n][0]){printf("  %s: ",f->params[n]);scanf("%lf",&v[n]);while(getchar()!='\n');n++;}
    double r=0; const double c=299792458;
    switch(choice){
        case 1: r=v[0]*exp(-v[1]*v[2]); break;
        case 2: r=log(2)/v[0]; break;
        case 3: r=1.0/v[0]; break;
        case 4: r=v[0]*v[1]; break;
        case 5: r=v[2]*v[0]+v[3]*v[1]-v[4]; break;
        case 6: r=v[0]*c*c; break;
        case 7: r=v[0]/v[1]; break;
        case 8: r=15.56*v[0]; break;
        case 9: r=-17.23*pow(v[0],2.0/3.0); break;
        case 10: r=-0.697*v[1]*v[1]/pow(v[0],1.0/3.0); break;
        case 11: r=-23.285*pow(v[0]-2*v[1],2)/v[0]; break;
        case 12: r=1.2e-15*pow(v[0],1.0/3.0); break;
        case 15: r=(v[0]-v[1])*c*c; break;
        case 16: r=v[0]/(v[1]*v[2]); break;
        case 17: r=15.56*v[0]-17.23*pow(v[0],2.0/3.0)-0.697*v[1]*v[1]/pow(v[0],1.0/3.0)-23.285*pow(v[0]-2*v[1],2)/v[0]+11.4*pow(v[0],-1.5); break;
        case 18: r=pow(10,-50.15+1.31*v[0]/sqrt(v[1])); break;
        case 19: r=11.4*pow(v[0],-1.5); break;
        default: printf("  N/A\n"); return;
    }
    printf("\n  Result: %.6g %s\n",r,f->result_unit);
}

void nuclear_show_info(int choice){
    if(choice<1||choice>nuclear_formula_count)return;
    Formula *f=&nuclear_formulas[choice-1];
    printf("  Formula: %s\n  Equation: %s\n  %s\n\n  Params:\n",f->name,f->formula,f->desc);
    for(int i=0;i<6&&f->params[i][0];i++)printf("    %s\n",f->params[i]);
    printf("\n  Unit: %s\n",f->result_unit);
}
