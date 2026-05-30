#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "../include/physics_common.h"
#include "../include/optics.h"

Formula optics_formulas[] = {
    {1,"Snell's Law","n₁sin(θ₁)=n₂sin(θ₂)","Refraction law",
     {"n₁","θ₁ (°)","n₂"}, "°"},
    {2,"Critical Angle","θ_c=arcsin(n₂/n₁)","Total internal reflection",
     {"n₁","n₂"}, "°"},
    {3,"Lens Maker","1/f=(n-1)(1/R₁-1/R₂)","Thin lens focal length",
     {"n","R₁ (m)","R₂ (m)"}, "m⁻¹"},
    {4,"Thin Lens Eq","1/f=1/d_o+1/d_i","Object-image relation",
     {"f (m)","d_o (m)"}, "m"},
    {5,"Magnification","M=-d_i/d_o","Lens magnification",
     {"d_i (m)","d_o (m)"}, ""},
    {6,"Mirror Equation","1/f=1/d_o+1/d_i","Spherical mirror",
     {"f (m)","d_o (m)"}, "m"},
    {7,"Focal Length (mirror)","f=R/2","Half radius",
     {"R (m)"}, "m"},
    {8,"Double Slit Max","d·sin(θ)=mλ","Constructive interference",
     {"d (m)","θ (°)","Order m"}, "m"},
    {9,"Fringe Spacing","Δy=λL/d","Young's experiment",
     {"λ (m)","L (m)","d (m)"}, "m"},
    {10,"Single Slit Min","a·sin(θ)=mλ","Diffraction minima",
     {"a (m)","θ (°)","Order m"}, "m"},
    {11,"Diffraction Grating","d·sin(θ)=mλ","Grating maxima",
     {"d (m)","θ (°)","Order m"}, "m"},
    {12,"Brewster's Angle","θ_B=arctan(n₂/n₁)","Polarization by reflection",
     {"n₂","n₁"}, "°"},
    {13,"Malus's Law","I=I₀cos²(θ)","Intensity after polarizer",
     {"I₀ (W/m²)","θ (°)"}, "W/m²"},
    {14,"Fresnel Reflection","R=((n₁-n₂)/(n₁+n₂))²","Normal reflectance",
     {"n₁","n₂"}, ""},
    {15,"Lens Power","P=1/f","Diopters",
     {"f (m)"}, "D"},
    {16,"Rayleigh Criterion","θ_min=1.22λ/D","Resolution limit",
     {"λ (m)","D (m)"}, "rad"},
    {17,"Thin Film (bright)","2nt=(m+½)λ","Constructive reflection",
     {"n","t (m)","Order m","λ (m)"}, "m"},
    {18,"Beer-Lambert","I=I₀e^(-μx)","Absorption in medium",
     {"I₀ (W/m²)","μ (m⁻¹)","x (m)"}, "W/m²"},
    {19,"Numerical Aperture","NA=n·sin(α)","Light gathering",
     {"n","α (°)"}, ""},
    {20,"Angular Dispersion","D=m/(d·cos(θ))","Grating dispersion",
     {"Order m","d (m)","θ (°)"}, "rad/m"},
};
int optics_formula_count = sizeof(optics_formulas) / sizeof(optics_formulas[0]);

void optics_init(void){printf("  [OPT] %d formulas loaded.\n",optics_formula_count);}
int optics_menu(void){for(int i=0;i<optics_formula_count;i++)printf("  %2d. %s: %s\n",i+1,optics_formulas[i].name,optics_formulas[i].formula);printf("\n  0. Back\n  Choice: ");int c;scanf("%d",&c);while(getchar()!='\n');return c;}

void optics_run_calculation(int choice){
    if(choice<1||choice>optics_formula_count)return;
    Formula *f=&optics_formulas[choice-1];double v[6]={0};int n=0;
    while(n<6&&f->params[n][0]){printf("  %s: ",f->params[n]);scanf("%lf",&v[n]);while(getchar()!='\n');n++;}
    double r=0;
    switch(choice){
        case 1: r=asin(v[0]*sin(v[1]*M_PI/180.0)/v[2])*180.0/M_PI; break;
        case 2: r=asin(v[1]/v[0])*180.0/M_PI; break;
        case 3: r=(v[0]-1)*(1.0/v[1]-1.0/v[2]); break;
        case 4: r=1.0/(1.0/v[0]-1.0/v[1]); break;
        case 5: r=-v[0]/v[1]; break;
        case 6: r=1.0/(1.0/v[0]-1.0/v[1]); break;
        case 7: r=v[0]/2.0; break;
        case 8: r=v[0]*sin(v[1]*M_PI/180.0)/v[2]; break;
        case 9: r=v[0]*v[1]/v[2]; break;
        case 10: r=v[0]*sin(v[1]*M_PI/180.0)/v[2]; break;
        case 11: r=v[0]*sin(v[1]*M_PI/180.0)/v[2]; break;
        case 12: r=atan(v[0]/v[1])*180.0/M_PI; break;
        case 13: r=v[0]*pow(cos(v[1]*M_PI/180.0),2); break;
        case 14: r=pow((v[0]-v[1])/(v[0]+v[1]),2); break;
        case 15: r=1.0/v[0]; break;
        case 16: r=1.22*v[0]/v[1]; break;
        case 17: r=2.0*v[0]*v[1]/(v[3])-0.5; break;
        case 18: r=v[0]*exp(-v[1]*v[2]); break;
        case 19: r=v[0]*sin(v[1]*M_PI/180.0); break;
        case 20: r=v[0]/(v[1]*cos(v[2]*M_PI/180.0)); break;
        default: printf("  N/A\n"); return;
    }
    printf("\n  Result: %.6g %s\n",r,f->result_unit);
}

void optics_show_info(int choice){
    if(choice<1||choice>optics_formula_count)return;
    Formula *f=&optics_formulas[choice-1];
    printf("  Formula: %s\n  Equation: %s\n  %s\n\n  Params:\n",f->name,f->formula,f->desc);
    for(int i=0;i<6&&f->params[i][0];i++)printf("    %s\n",f->params[i]);
    printf("\n  Unit: %s\n",f->result_unit);
}
