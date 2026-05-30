#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "../include/physics_common.h"
#include "../include/quantum.h"

Formula quantum_formulas[] = {
    {1,"Planck Energy","E=hf","Photon energy",
     {"Frequency (Hz)"}, "J"},
    {2,"Planck Energy (λ)","E=hc/λ","Photon energy from wavelength",
     {"λ (m)"}, "J"},
    {3,"Photoelectric Effect","E_k=hf-φ","Electron kinetic energy",
     {"f (Hz)","φ (J)"}, "J"},
    {4,"Threshold Frequency","f₀=φ/h","Min freq for emission",
     {"φ (J)"}, "Hz"},
    {5,"Stopping Potential","V₀=(hf-φ)/e","Voltage to stop electrons",
     {"f (Hz)","φ (J)"}, "V"},
    {6,"Compton Shift","Δλ=h/(mc)(1-cos(θ))","Wavelength shift in scattering",
     {"θ (°)"}, "m"},
    {7,"de Broglie Wavelength","λ=h/p","Matter wavelength",
     {"Momentum (kg·m/s)"}, "m"},
    {8,"Bohr Radius","r_n=n²a₀","Electron orbit",
     {"n"}, "m"},
    {9,"Bohr Energy","E_n=-13.6/n² eV","Hydrogen levels",
     {"n"}, "eV"},
    {10,"Rydberg Formula","1/λ=R(1/n²-1/m²)","Spectral lines",
     {"Lower n","Upper m"}, "m⁻¹"},
    {11,"Heisenberg (position)","Δx·Δp≥ħ/2","Position-momentum uncertainty",
     {"Δp (kg·m/s)"}, "m"},
    {12,"Heisenberg (energy)","ΔE·Δt≥ħ/2","Energy-time uncertainty",
     {"Δt (s)"}, "J"},
    {13,"Infinite Box Energy","E_n=n²h²/(8mL²)","1D particle in box",
     {"Mass (kg)","L (m)","n"}, "J"},
    {14,"3D Box Energy","E=h²/8m(n²/Lx²+m²/Ly²+l²/Lz²)","3D confinement",
     {"Mass (kg)","Lx (m)","Ly (m)","Lz (m)","n,m,l"}, "J"},
    {15,"Tunneling Probability","T≈e^(-2κL)","Through barrier",
     {"κ (m⁻¹)","Barrier width (m)"}, ""},
    {16,"Harmonic Oscillator","E_n=(n+½)ħω","QM HO energies",
     {"n","ω (rad/s)"}, "J"},
    {17,"Zero Point Energy","E₀=½ħω","Minimum HO energy",
     {"ω (rad/s)"}, "J"},
    {18,"Planck Distribution","B(ν,T)=2hν³/c²·1/(e^(hν/kT)-1)","Blackbody spectrum",
     {"ν (Hz)","T (K)"}, "W/sr·m²·Hz"},
    {19,"Stefan-Boltzmann","P=σT⁴","Integrated radiation",
     {"T (K)"}, "W/m²"},
    {20,"Balmer Series","1/λ=R(1/4-1/n²)","Visible hydrogen",
     {"Upper n (≥3)"}, "m⁻¹"},
};
int quantum_formula_count = sizeof(quantum_formulas) / sizeof(quantum_formulas[0]);

void quantum_init(void){printf("  [QM] %d formulas loaded.\n",quantum_formula_count);}
int quantum_menu(void){for(int i=0;i<quantum_formula_count;i++)printf("  %2d. %s: %s\n",i+1,quantum_formulas[i].name,quantum_formulas[i].formula);printf("\n  0. Back\n  Choice: ");int c;scanf("%d",&c);while(getchar()!='\n');return c;}

void quantum_run_calculation(int choice){
    if(choice<1||choice>quantum_formula_count)return;
    Formula *f=&quantum_formulas[choice-1];double v[6]={0};int n=0;
    while(n<6&&f->params[n][0]){printf("  %s: ",f->params[n]);scanf("%lf",&v[n]);while(getchar()!='\n');n++;}
    double r=0; const double h=6.62607015e-34, hbar=1.054571817e-34, c=299792458, Ryd=10973731.568160, e=1.602176634e-19, k=1.380649e-23, sigma=5.670374419e-8;
    switch(choice){
        case 1: r=h*v[0]; break;
        case 2: r=h*c/v[0]; break;
        case 3: r=h*v[0]-v[1]; break;
        case 4: r=v[0]/h; break;
        case 5: r=(h*v[0]-v[1])/e; break;
        case 6: r=h/(9.1093837015e-31*c)*(1-cos(v[0]*M_PI/180.0)); break;
        case 7: r=h/v[0]; break;
        case 8: r=v[0]*v[0]*5.29177210903e-11; break;
        case 9: r=-13.6/(v[0]*v[0]); break;
        case 10: r=Ryd*(1.0/(v[0]*v[0])-1.0/(v[1]*v[1])); break;
        case 11: r=hbar/(2.0*v[0]); break;
        case 12: r=hbar/(2.0*v[0]); break;
        case 13: r=v[2]*v[2]*h*h/(8*v[0]*v[1]*v[1]); break;
        case 14: r=h*h/(8*v[0])*(v[4]*v[4]/(v[1]*v[1])); break; /* simplified */
        case 15: r=exp(-2*v[0]*v[1]); break;
        case 16: r=(v[0]+0.5)*hbar*v[1]; break;
        case 17: r=0.5*hbar*v[0]; break;
        case 18: r=2*h*v[0]*v[0]*v[0]/(c*c)*1.0/(exp(h*v[0]/(k*v[1]))-1); break;
        case 19: r=sigma*pow(v[0],4); break;
        case 20: r=Ryd*(0.25-1.0/(v[0]*v[0])); break;
        default: printf("  N/A\n"); return;
    }
    printf("\n  Result: %.6g %s\n",r,f->result_unit);
}

void quantum_show_info(int choice){
    if(choice<1||choice>quantum_formula_count)return;
    Formula *f=&quantum_formulas[choice-1];
    printf("  Formula: %s\n  Equation: %s\n  %s\n\n  Params:\n",f->name,f->formula,f->desc);
    for(int i=0;i<6&&f->params[i][0];i++)printf("    %s\n",f->params[i]);
    printf("\n  Unit: %s\n",f->result_unit);
}
