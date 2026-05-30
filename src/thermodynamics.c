#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "../include/physics_common.h"
#include "../include/thermodynamics.h"

Formula thermodynamics_formulas[] = {
    {1,"Ideal Gas Law","PV = nRT","Pressure-volume-temperature",
     {"Pressure (Pa)","Volume (m³)","Moles","Temp (K)"}, "J"},
    {2,"Combined Gas Law","P₁V₁/T₁ = P₂V₂/T₂","Gas state changes",
     {"P₁ (Pa)","V₁ (m³)","T₁ (K)","T₂ (K)"}, "m³"},
    {3,"Boyle's Law","P₁V₁ = P₂V₂","Constant T",
     {"P₁ (Pa)","V₁ (m³)","P₂ (Pa)"}, "m³"},
    {4,"Charles's Law","V₁/T₁ = V₂/T₂","Constant P",
     {"V₁ (m³)","T₁ (K)","T₂ (K)"}, "m³"},
    {5,"Gay-Lussac's Law","P₁/T₁ = P₂/T₂","Constant V",
     {"P₁ (Pa)","T₁ (K)","T₂ (K)"}, "Pa"},
    {6,"Kinetic Theory Base","PV = ⅓Nm⟨v²⟩","Pressure from molecular motion",
     {"Molecules N","Mass/molecule (kg)","<v²> (m²/s²)","Volume (m³)"}, "Pa"},
    {7,"Avg Kinetic Energy","⟨KE⟩ = ³/₂kT","Molecular KE",
     {"Temperature (K)"}, "J"},
    {8,"RMS Speed","v_rms = √(3RT/M)","Molecular speed",
     {"Temperature (K)","Molar mass (kg/mol)"}, "m/s"},
    {9,"Internal Energy (monatomic)","U = ³/₂nRT","Monatomic gas energy",
     {"Moles","Temperature (K)"}, "J"},
    {10,"Internal Energy (diatomic)","U = ⁵/₂nRT","Diatomic gas energy",
     {"Moles","Temperature (K)"}, "J"},
    {11,"1st Law of TD","ΔU = Q - W","Energy conservation",
     {"Heat Q (J)","Work W (J)"}, "J"},
    {12,"Work in Gas","W = PΔV","Isobaric work",
     {"Pressure (Pa)","ΔV (m³)"}, "J"},
    {13,"Isothermal Work","W = nRT·ln(V₂/V₁)","Constant temp work",
     {"Moles","Temp (K)","V₂ (m³)","V₁ (m³)"}, "J"},
    {14,"Carnot Efficiency","η = 1 - T_c/T_h","Max engine efficiency",
     {"Cold temp (K)","Hot temp (K)"}, ""},
    {15,"Engine Efficiency","η = W/Q_h","Actual efficiency",
     {"Work out (J)","Heat in (J)"}, ""},
    {16,"COP (refrigerator)","COP = Q_c/W","Fridge efficiency",
     {"Heat removed (J)","Work in (J)"}, ""},
    {17,"Entropy Change","ΔS = Q_rev/T","Reversible entropy",
     {"Heat (J)","Temp (K)"}, "J/K"},
    {18,"Entropy (expansion)","ΔS = nR·ln(V₂/V₁)","Expansion entropy",
     {"Moles","V₂ (m³)","V₁ (m³)"}, "J/K"},
    {19,"Boltzmann Entropy","S = k·ln(Ω)","Statistical entropy",
     {"Microstates Ω"}, "J/K"},
    {20,"Heat Conduction","Q/t = kAΔT/L","Fourier's law",
     {"k (W/m·K)","Area (m²)","ΔT (K)","Length (m)"}, "W"},
    {21,"Stefan-Boltzmann","P = εσAT⁴","Blackbody radiation",
     {"Emissivity","Area (m²)","Temp (K)"}, "W"},
    {22,"Wien's Law","λ_max = b/T","Peak wavelength",
     {"Temperature (K)"}, "m"},
    {23,"Newton Cooling","T(t) = T_s+(T₀-T_s)e^(-kt)","Temperature change",
     {"Surround T (K)","Initial T (K)","k","Time (s)"}, "K"},
    {24,"Latent Heat","Q = mL","Phase change heat",
     {"Mass (kg)","Latent heat (J/kg)"}, "J"},
    {25,"Specific Heat","Q = mcΔT","Temperature change heat",
     {"Mass (kg)","c (J/kg·K)","ΔT (K)"}, "J"},
    {26,"Calorimetry","m₁c₁ΔT₁ = -m₂c₂ΔT₂","Heat exchange",
     {"m₁ (kg)","c₁","ΔT₁ (K)","m₂ (kg)","c₂"}, "J"},
    {27,"Van der Waals","(P+an²/V²)(V-nb)=nRT","Real gas equation",
     {"P (Pa)","V (m³)","n","a","b"}, "Pa"},
    {28,"Mean Free Path","λ = kT/(√2πd²P)","Collision distance",
     {"Temp (K)","diameter (m)","Pressure (Pa)"}, "m"},
    {29,"Most Probable Speed","v_p = √(2kT/m)","Maxwell-Boltzmann peak",
     {"Temp (K)","Mass (kg)"}, "m/s"},
    {30,"Gibbs Free Energy","G = H - TS","Available work",
     {"Enthalpy (J)","Temp (K)","Entropy (J/K)"}, "J"},
};
int thermodynamics_formula_count = sizeof(thermodynamics_formulas) / sizeof(thermodynamics_formulas[0]);

void thermodynamics_init(void) { printf("  [TD] %d formulas loaded.\n", thermodynamics_formula_count); }

int thermodynamics_menu(void) {
    for (int i = 0; i < thermodynamics_formula_count; i++)
        printf("  %2d. %s: %s\n", i+1, thermodynamics_formulas[i].name, thermodynamics_formulas[i].formula);
    printf("\n  0. Back\n  Choice: "); int c; scanf("%d",&c); while(getchar()!='\n'); return c;
}

void thermodynamics_run_calculation(int choice) {
    if(choice<1||choice>thermodynamics_formula_count) return;
    Formula *f = &thermodynamics_formulas[choice-1];
    double v[6]={0}; int n=0;
    while(n<6&&f->params[n][0]){printf("  %s: ",f->params[n]);scanf("%lf",&v[n]);while(getchar()!='\n');n++;}
    double r=0;
    const double R=8.314462618, k=1.380649e-23, sigma=5.670374419e-8, b=2.897771955e-3;
    switch(choice){
        case 1: r=v[0]*v[1]-v[2]*R*v[3]; break; /* PV - nRT = 0 check */
        case 2: r=v[0]*v[1]*v[3]/v[2]/v[0]; break; /* V₂ = P₁V₁T₂/T₁P₂ */
        case 3: r=v[0]*v[1]/v[2]; break;
        case 4: r=v[0]*v[2]/v[1]; break;
        case 5: r=v[0]*v[2]/v[1]; break;
        case 6: r=v[0]*v[1]*v[2]/(3*v[3]); break;
        case 7: r=1.5*k*v[0]; break;
        case 8: r=sqrt(3*R*v[0]/v[1]); break;
        case 9: r=1.5*v[0]*R*v[1]; break;
        case 10: r=2.5*v[0]*R*v[1]; break;
        case 11: r=v[0]-v[1]; break;
        case 12: r=v[0]*v[1]; break;
        case 13: r=v[0]*R*v[1]*log(v[2]/v[3]); break;
        case 14: r=1-v[0]/v[1]; break;
        case 15: r=v[0]/v[1]; break;
        case 16: r=v[0]/v[1]; break;
        case 17: r=v[0]/v[1]; break;
        case 18: r=v[0]*R*log(v[1]/v[2]); break;
        case 19: r=k*log(v[0]); break;
        case 20: r=v[0]*v[1]*v[2]/v[3]; break;
        case 21: r=v[0]*sigma*v[1]*pow(v[2],4); break;
        case 22: r=b/v[0]; break;
        case 23: r=v[1]+(v[0]-v[1])*exp(-v[2]*v[3]); break;
        case 24: r=v[0]*v[1]; break;
        case 25: r=v[0]*v[1]*v[2]; break;
        case 26: r=-(v[0]*v[1]*v[2])/(v[3]*v[4]); break;
        case 27: r=(v[0]+v[3]*v[3]*v[3]/(v[1]*v[1]))*(v[1]-v[3]*v[4])-v[3]*R*v[2]; break;
        case 28: r=k*v[0]/(sqrt(2)*M_PI*v[1]*v[1]*v[2]); break;
        case 29: r=sqrt(2*k*v[0]/v[1]); break;
        case 30: r=v[0]-v[1]*v[2]; break;
        default: printf("  N/A\n"); return;
    }
    printf("\n  Result: %.6g %s\n", r, f->result_unit);
}

void thermodynamics_show_info(int choice) {
    if(choice<1||choice>thermodynamics_formula_count) return;
    Formula *f=&thermodynamics_formulas[choice-1];
    printf("  Formula: %s\n  Equation: %s\n  %s\n\n  Parameters:\n",f->name,f->formula,f->desc);
    for(int i=0;i<6&&f->params[i][0];i++) printf("    %s\n",f->params[i]);
    printf("\n  Unit: %s\n",f->result_unit);
}
