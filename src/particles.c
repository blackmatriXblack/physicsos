#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/physics_common.h"
#include "../include/particles.h"

Particle particles[] = {
    {"Electron","e⁻",0.511,-1,"Lepton"},
    {"Muon","μ⁻",105.66,-1,"Lepton"},
    {"Tau","τ⁻",1776.86,-1,"Lepton"},
    {"Electron Neutrino","ν_e",0.0001,0,"Lepton"},
    {"Muon Neutrino","ν_μ",0.17,0,"Lepton"},
    {"Tau Neutrino","ν_τ",18.2,0,"Lepton"},
    {"Up Quark","u",2.2,0.667,"Quark"},
    {"Down Quark","d",4.7,-0.333,"Quark"},
    {"Charm Quark","c",1280,0.667,"Quark"},
    {"Strange Quark","s",96,-0.333,"Quark"},
    {"Top Quark","t",173100,0.667,"Quark"},
    {"Bottom Quark","b",4180,-0.333,"Quark"},
    {"Photon","γ",0,0,"Gauge Boson"},
    {"Gluon","g",0,0,"Gauge Boson"},
    {"W Boson","W±",80377,1,"Gauge Boson"},
    {"Z Boson","Z⁰",91187.6,0,"Gauge Boson"},
    {"Higgs Boson","H⁰",125250,0,"Scalar Boson"},
    {"Graviton","G",0,0,"Hypothetical"},
    {"Proton","p",938.272,1,"Baryon"},
    {"Neutron","n",939.565,0,"Baryon"},
    {"Pion+","π⁺",139.57,1,"Meson"},
    {"Pion0","π⁰",134.977,0,"Meson"},
    {"Kaon+","K⁺",493.677,1,"Meson"},
    {"Kaon0","K⁰",497.614,0,"Meson"},
    {"Lambda","Λ⁰",1115.68,0,"Baryon"},
    {"Sigma+","Σ⁺",1189.37,1,"Baryon"},
    {"Sigma0","Σ⁰",1192.64,0,"Baryon"},
    {"Sigma-","Σ⁻",1197.45,-1,"Baryon"},
    {"Xi0","Ξ⁰",1314.86,0,"Baryon"},
    {"Xi-","Ξ⁻",1321.71,-1,"Baryon"},
    {"Omega-","Ω⁻",1672.45,-1,"Baryon"},
    {"Ds Meson","D_s⁺",1968.34,1,"Meson"},
    {"J/Psi","J/ψ",3096.9,0,"Meson"},
    {"Upsilon","Υ",9460.3,0,"Meson"},
    {"Dark Matter Candidate","WIMP",0,0,"Hypothetical"},
};
int particle_count = sizeof(particles) / sizeof(particles[0]);

void particles_init(void){printf("  [PAR] %d particles loaded.\n",particle_count);}

void particles_menu(void) {
    while (1) {
        set_color(C_CYAN);
        printf("  ======================== STANDARD MODEL PARTICLES ========================\n");
        set_color(C_RESET);
        printf("  %-25s %-8s %-10s %-6s %s\n", "Name", "Symbol", "Mass (MeV)", "Charge", "Type");
        for (int i = 0; i < particle_count; i++)
            printf("  %-25s %-8s %-10.1f %-6.1f %s\n", particles[i].name, particles[i].symbol,
                particles[i].mass_mev, particles[i].charge_e, particles[i].type);
        printf("  0. Back\n  Choice: "); int c; scanf("%d",&c); while(getchar()!='\n');
        if (c == 0) break;
        if (c >= 1 && c <= particle_count) {
            Particle *p = &particles[c-1];
            printf("\n  %s (%s)\n  Mass: %.1f MeV/c², Charge: %.1f e\n  Type: %s\n",
                p->name, p->symbol, p->mass_mev, p->charge_e, p->type);
            printf("  Press Enter..."); getchar();
        }
    }
}
