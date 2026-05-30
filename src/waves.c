#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "../include/physics_common.h"
#include "../include/waves.h"

Formula waves_formulas[] = {
    {1,"Wave Speed","v=λf","Speed from wavelength and frequency",
     {"λ (m)","f (Hz)"}, "m/s"},
    {2,"Angular Frequency","ω=2πf","Radians per second",
     {"f (Hz)"}, "rad/s"},
    {3,"Wave Number","k=2π/λ","Spatial frequency",
     {"λ (m)"}, "m⁻¹"},
    {4,"Traveling Wave","y=Asin(kx-ωt+φ)","Standard wave eq",
     {"A (m)","k (m⁻¹)","ω (rad/s)","x (m)","t (s)","φ (rad)"}, "m"},
    {5,"Fundamental (string)","f₁=v/2L","Lowest string frequency",
     {"v (m/s)","L (m)"}, "Hz"},
    {6,"Harmonics (string)","f_n=n·v/2L","String overtones",
     {"n","v (m/s)","L (m)"}, "Hz"},
    {7,"Beat Frequency","f_beat=|f₁-f₂|","Interference beats",
     {"f₁ (Hz)","f₂ (Hz)"}, "Hz"},
    {8,"Doppler (sound)","f'=f·(v±v_o)/(v∓v_s)","Sound frequency shift",
     {"f (Hz)","v (m/s)","v_o (m/s)","v_s (m/s)"}, "Hz"},
    {9,"Sound Level","β=10·log(I/I₀)","Decibel intensity",
     {"I (W/m²)"}, "dB"},
    {10,"Sound Intensity","I=P/4πr²","Inverse square",
     {"P (W)","r (m)"}, "W/m²"},
    {11,"Open Pipe","f_n=n·v/2L","Open at both ends",
     {"n","v (m/s)","L (m)"}, "Hz"},
    {12,"Closed Pipe","f_n=n·v/4L (n odd)","One end closed",
     {"n","v (m/s)","L (m)"}, "Hz"},
    {13,"String Tension","v=√(T/μ)","Speed from tension",
     {"T (N)","μ (kg/m)"}, "m/s"},
    {14,"Acoustic Impedance","Z=ρv","Sound medium property",
     {"ρ (kg/m³)","v (m/s)"}, "rayl"},
    {15,"Standing Wave","y=2Asin(kx)cos(ωt)","Counter-propagating superposition",
     {"A (m)","k (m⁻¹)","ω (rad/s)","x (m)","t (s)"}, "m"},
    {16,"Mach Number","M=v/v_sound","Speed relative to sound",
     {"v (m/s)","v_sound (m/s)"}, ""},
};
int waves_formula_count = sizeof(waves_formulas) / sizeof(waves_formulas[0]);

void waves_init(void){printf("  [WAV] %d formulas loaded.\n",waves_formula_count);}
int waves_menu(void){for(int i=0;i<waves_formula_count;i++)printf("  %2d. %s: %s\n",i+1,waves_formulas[i].name,waves_formulas[i].formula);printf("\n  0. Back\n  Choice: ");int c;scanf("%d",&c);while(getchar()!='\n');return c;}
void waves_run_calculation(int choice){
    if(choice<1||choice>waves_formula_count)return;
    Formula *f=&waves_formulas[choice-1];double v[6]={0};int n=0;
    while(n<6&&f->params[n][0]){printf("  %s: ",f->params[n]);scanf("%lf",&v[n]);while(getchar()!='\n');n++;}
    double r=0;
    switch(choice){
        case 1: r=v[0]*v[1]; break;
        case 2: r=2*M_PI*v[0]; break;
        case 3: r=2*M_PI/v[0]; break;
        case 4: r=v[0]*sin(v[1]*v[3]-v[2]*v[4]+v[5]); break;
        case 5: r=v[0]/(2*v[1]); break;
        case 6: r=v[0]*v[1]/(2*v[2]); break;
        case 7: r=fabs(v[0]-v[1]); break;
        case 8: r=v[0]*(v[1]+v[2])/(v[1]-v[3]); break;
        case 9: r=10*log10(v[0]/1e-12); break;
        case 10: r=v[0]/(4*M_PI*v[1]*v[1]); break;
        case 11: r=v[0]*v[1]/(2*v[2]); break;
        case 12: r=v[0]*v[1]/(4*v[2]); break;
        case 13: r=sqrt(v[0]/v[1]); break;
        case 14: r=v[0]*v[1]; break;
        case 15: r=2*v[0]*sin(v[1]*v[3])*cos(v[2]*v[4]); break;
        case 16: r=v[0]/v[1]; break;
        default: printf("  N/A\n"); return;
    }
    printf("\n  Result: %.6g %s\n",r,f->result_unit);
}
void waves_show_info(int choice){
    if(choice<1||choice>waves_formula_count)return;
    Formula *f=&waves_formulas[choice-1];
    printf("  Formula: %s\n  Equation: %s\n  %s\n\n  Params:\n",f->name,f->formula,f->desc);
    for(int i=0;i<6&&f->params[i][0];i++)printf("    %s\n",f->params[i]);
    printf("\n  Unit: %s\n",f->result_unit);
}
