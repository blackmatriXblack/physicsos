#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "../include/physics_common.h"
#include "../include/astrophysics.h"

Formula astro_formulas[] = {
    {1,"Distance Modulus","m-M=5·log(d/10)","Mags to distance",
     {"Apparent m","Absolute M"}, "pc"},
    {2,"Luminosity","L=4πR²σT⁴","Stellar output",
     {"R (m)","T (K)"}, "W"},
    {3,"Stefan-Boltzmann (star)","L/L☉=(R/R☉)²(T/T☉)⁴","Relative luminosity",
     {"R/R☉","T/T☉"}, ""},
    {4,"Magnitude Ratio","m₁-m₂=-2.5·log(F₁/F₂)","Flux difference",
     {"F₁ (W/m²)","F₂ (W/m²)"}, "mag"},
    {5,"Parallax Distance","d=1/p","Distance from parallax",
     {"p (arcsec)"}, "pc"},
    {6,"Hubble's Law","v=H₀·d","Galaxy recession",
     {"d (Mpc)"}, "km/s"},
    {7,"Cosmological Redshift","1+z=λ_obs/λ_em","Expansion redshift",
     {"λ_obs (m)","λ_em (m)"}, ""},
    {8,"Chandrasekhar Limit","M_ch≈1.44 M☉","Max white dwarf mass",""},
    {9,"Eddington Luminosity","L_Edd=4πGMm_pc/σ_T","Max stable luminosity",
     {"M (kg)"}, "W"},
    {10,"Tidal Force","F_tidal=2GMmR/r³","Differential gravity",
     {"M (kg)","m (kg)","R (m)","r (m)"}, "N"},
    {11,"Roche Limit","d=R·(2ρ_M/ρ_m)^(1/3)","Tidal disruption",
     {"R (m)","ρ_M (kg/m³)","ρ_m (kg/m³)"}, "m"},
    {12,"Planet Temperature","T_eff=((1-A)L/(16πσd²))^(1/4)","Equilibrium temp",
     {"Albedo A","L (W)","d (m)"}, "K"},
    {13,"Main Sequence Lifetime","τ≈10¹⁰·(M/M☉)⁻²·⁵","Star lifetime",
     {"M/M☉"}, "years"},
    {14,"Critical Density","ρ_c=3H²/8πG","Flat universe density",
     {"H₀"}, "kg/m³"},
    {15,"Drake Equation","N=R*·f_p·n_e·f_l·f_i·f_c·L","Communicating civs estimate",
     {"R*","f_p","n_e","f_l","f_i","f_c"}, "civs"},
};
int astro_formula_count = sizeof(astro_formulas) / sizeof(astro_formulas[0]);

void astro_init(void){printf("  [AST] %d formulas loaded.\n",astro_formula_count);}
int astro_menu(void){for(int i=0;i<astro_formula_count;i++)printf("  %2d. %s: %s\n",i+1,astro_formulas[i].name,astro_formulas[i].formula);printf("\n  0. Back\n  Choice: ");int c;scanf("%d",&c);while(getchar()!='\n');return c;}
void astro_run_calculation(int choice){
    if(choice<1||choice>astro_formula_count)return;Formula *f=&astro_formulas[choice-1];double v[6]={0};int n=0;
    while(n<6&&f->params[n][0]){printf("  %s: ",f->params[n]);scanf("%lf",&v[n]);while(getchar()!='\n');n++;}double r=0;
    const double sigma=5.670374419e-8, G=6.67430e-11, c=299792458, H0=2.2e-18;
    switch(choice){
        case 1: r=pow(10,(v[0]-v[1]+5)/5.0); break;
        case 2: r=4*M_PI*v[0]*v[0]*sigma*pow(v[1],4); break;
        case 3: r=(v[0]*v[0])*pow(v[1],4); break;
        case 4: r=v[0]-v[1]; r=v[0]/v[1]; if(r>0)r=-2.5*log10(v[0]/v[1]); break;
        case 5: r=1.0/v[0]; break;
        case 6: r=H0*3.085677581e22*v[0]*1e-3; break; /* m/s */
        case 7: r=v[0]/v[1]-1; break;
        case 9: r=4*M_PI*G*v[0]*9.1093837015e-31*c/6.652458732e-29; break;
        case 10: r=2*G*v[0]*v[1]*v[2]/(v[3]*v[3]*v[3]); break;
        case 11: r=v[0]*pow(2*v[1]/v[2],1.0/3.0); break;
        case 12: r=pow((1-v[0])*v[1]/(16*M_PI*sigma*v[2]*v[2]),0.25); break;
        case 13: r=1e10/pow(v[0],2.5); break;
        case 14: r=3*v[0]*v[0]/(8*M_PI*G); break;
        case 15: r=v[0]*v[1]*v[2]*v[3]*v[4]*v[5]; break;
        default: printf("  N/A\n"); return;
    }
    printf("\n  Result: %.6g %s\n",r,f->result_unit);
}
void astro_show_info(int choice){
    if(choice<1||choice>astro_formula_count)return;Formula *f=&astro_formulas[choice-1];
    printf("  Formula: %s\n  Equation: %s\n  %s\n\n  Params:\n",f->name,f->formula,f->desc);
    for(int i=0;i<6&&f->params[i][0];i++)printf("    %s\n",f->params[i]);printf("\n  Unit: %s\n",f->result_unit);
}
