#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/physics_common.h"
#include "../include/constants.h"

Constant constants[] = {
    {"Speed of Light","c",299792458,"m/s"},
    {"Gravitational Constant","G",6.67430e-11,"N·m²/kg²"},
    {"Planck Constant","h",6.62607015e-34,"J·s"},
    {"Reduced Planck","ħ",1.054571817e-34,"J·s"},
    {"Boltzmann Constant","k_B",1.380649e-23,"J/K"},
    {"Avogadro Number","N_A",6.02214076e23,"mol⁻¹"},
    {"Gas Constant","R",8.314462618,"J/(mol·K)"},
    {"Elementary Charge","e",1.602176634e-19,"C"},
    {"Electron Mass","m_e",9.1093837015e-31,"kg"},
    {"Proton Mass","m_p",1.67262192369e-27,"kg"},
    {"Neutron Mass","m_n",1.67492749804e-27,"kg"},
    {"Fine-Structure α","α",7.2973525693e-3,"dimensionless"},
    {"Vacuum Permittivity","ε₀",8.8541878128e-12,"F/m"},
    {"Vacuum Permeability","μ₀",1.25663706212e-6,"H/m"},
    {"Stefan-Boltzmann","σ",5.670374419e-8,"W/(m²·K⁴)"},
    {"Bohr Radius","a₀",5.29177210903e-11,"m"},
    {"Rydberg Constant","R_∞",10973731.568160,"m⁻¹"},
    {"Standard Gravity","g",9.80665,"m/s²"},
    {"Earth Mass","M_⊕",5.972168e24,"kg"},
    {"Earth Radius","R_⊕",6371008,"m"},
    {"Sun Mass","M_☉",1.98847e30,"kg"},
    {"Sun Radius","R_☉",695700000,"m"},
    {"Astronomical Unit","AU",149597870700,"m"},
    {"Parsec","pc",3.085677581e16,"m"},
    {"Light Year","ly",9.4607304725808e15,"m"},
    {"Hubble Constant","H₀",2.2e-18,"s⁻¹"},
    {"Planck Mass","m_P",2.176434e-8,"kg"},
    {"Planck Length","l_P",1.616255e-35,"m"},
    {"Planck Time","t_P",5.391247e-44,"s"},
    {"Electron Volt","eV",1.602176634e-19,"J"},
    {"Bohr Magneton","μ_B",9.274009994e-24,"J/T"},
    {"Nuclear Magneton","μ_N",5.050783746e-27,"J/T"},
    {"Classical Electron Radius","r_e",2.8179403262e-15,"m"},
    {"Compton Wavelength (e)","λ_C",2.42631023867e-12,"m"},
    {"Thomson Cross Section","σ_T",6.652458732e-29,"m²"},
};
int constant_count = sizeof(constants) / sizeof(constants[0]);

void constants_init(void){printf("  [CONST] %d constants loaded.\n",constant_count);}

void constants_menu(void) {
    while (1) {
        set_color(C_CYAN);
        printf("  ======================== PHYSICAL CONSTANTS ========================\n");
        set_color(C_RESET);
        printf("  %-28s %-8s %-16s %s\n", "Name", "Symbol", "Value", "Unit");
        for (int i = 0; i < constant_count; i++)
            printf("  %-28s %-8s %-16.6g %s\n", constants[i].name, constants[i].symbol, constants[i].value, constants[i].unit);
        set_color(C_GREEN);
        printf("  ==================================================================\n");
        set_color(C_RESET);
        printf("  0. Back\n  Choice: "); int c; scanf("%d",&c); while(getchar()!='\n');
        if (c == 0) break;
    }
}
