#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/physics_common.h"
#include "../include/periodic.h"

Element elements[] = {
    {1,"H","Hydrogen",1.008,"Nonmetal"},{2,"He","Helium",4.0026,"Noble Gas"},
    {3,"Li","Lithium",6.94,"Alkali Metal"},{4,"Be","Beryllium",9.0122,"Alkaline Earth"},
    {5,"B","Boron",10.81,"Metalloid"},{6,"C","Carbon",12.011,"Nonmetal"},
    {7,"N","Nitrogen",14.007,"Nonmetal"},{8,"O","Oxygen",15.999,"Nonmetal"},
    {9,"F","Fluorine",18.998,"Halogen"},{10,"Ne","Neon",20.180,"Noble Gas"},
    {11,"Na","Sodium",22.990,"Alkali Metal"},{12,"Mg","Magnesium",24.305,"Alkaline Earth"},
    {13,"Al","Aluminum",26.982,"Post-Transition"},{14,"Si","Silicon",28.085,"Metalloid"},
    {15,"P","Phosphorus",30.974,"Nonmetal"},{16,"S","Sulfur",32.06,"Nonmetal"},
    {17,"Cl","Chlorine",35.45,"Halogen"},{18,"Ar","Argon",39.948,"Noble Gas"},
    {19,"K","Potassium",39.098,"Alkali Metal"},{20,"Ca","Calcium",40.078,"Alkaline Earth"},
    {21,"Sc","Scandium",44.956,"Transition Metal"},{22,"Ti","Titanium",47.867,"Transition Metal"},
    {23,"V","Vanadium",50.942,"Transition Metal"},{24,"Cr","Chromium",51.996,"Transition Metal"},
    {25,"Mn","Manganese",54.938,"Transition Metal"},{26,"Fe","Iron",55.845,"Transition Metal"},
    {27,"Co","Cobalt",58.933,"Transition Metal"},{28,"Ni","Nickel",58.693,"Transition Metal"},
    {29,"Cu","Copper",63.546,"Transition Metal"},{30,"Zn","Zinc",65.38,"Transition Metal"},
    {31,"Ga","Gallium",69.723,"Post-Transition"},{32,"Ge","Germanium",72.630,"Metalloid"},
    {33,"As","Arsenic",74.922,"Metalloid"},{34,"Se","Selenium",78.971,"Nonmetal"},
    {35,"Br","Bromine",79.904,"Halogen"},{36,"Kr","Krypton",83.798,"Noble Gas"},
    {37,"Rb","Rubidium",85.468,"Alkali Metal"},{38,"Sr","Strontium",87.62,"Alkaline Earth"},
    {39,"Y","Yttrium",88.906,"Transition Metal"},{40,"Zr","Zirconium",91.224,"Transition Metal"},
    {41,"Nb","Niobium",92.906,"Transition Metal"},{42,"Mo","Molybdenum",95.95,"Transition Metal"},
    {43,"Tc","Technetium",98,"Transition Metal"},{44,"Ru","Ruthenium",101.07,"Transition Metal"},
    {45,"Rh","Rhodium",102.91,"Transition Metal"},{46,"Pd","Palladium",106.42,"Transition Metal"},
    {47,"Ag","Silver",107.87,"Transition Metal"},{48,"Cd","Cadmium",112.41,"Transition Metal"},
    {49,"In","Indium",114.82,"Post-Transition"},{50,"Sn","Tin",118.71,"Post-Transition"},
    {51,"Sb","Antimony",121.76,"Metalloid"},{52,"Te","Tellurium",127.60,"Metalloid"},
    {53,"I","Iodine",126.90,"Halogen"},{54,"Xe","Xenon",131.29,"Noble Gas"},
    {55,"Cs","Cesium",132.91,"Alkali Metal"},{56,"Ba","Barium",137.33,"Alkaline Earth"},
    {57,"La","Lanthanum",138.91,"Lanthanide"},{72,"Hf","Hafnium",178.49,"Transition Metal"},
    {73,"Ta","Tantalum",180.95,"Transition Metal"},{74,"W","Tungsten",183.84,"Transition Metal"},
    {75,"Re","Rhenium",186.21,"Transition Metal"},{76,"Os","Osmium",190.23,"Transition Metal"},
    {77,"Ir","Iridium",192.22,"Transition Metal"},{78,"Pt","Platinum",195.08,"Transition Metal"},
    {79,"Au","Gold",196.97,"Transition Metal"},{80,"Hg","Mercury",200.59,"Post-Transition"},
    {81,"Tl","Thallium",204.38,"Post-Transition"},{82,"Pb","Lead",207.2,"Post-Transition"},
    {83,"Bi","Bismuth",208.98,"Post-Transition"},{84,"Po","Polonium",209,"Metalloid"},
    {85,"At","Astatine",210,"Halogen"},{86,"Rn","Radon",222,"Noble Gas"},
    {87,"Fr","Francium",223,"Alkali Metal"},{88,"Ra","Radium",226,"Alkaline Earth"},
    {89,"Ac","Actinium",227,"Actinide"},{92,"U","Uranium",238.03,"Actinide"},
    {94,"Pu","Plutonium",244,"Actinide"},
};
int element_count = sizeof(elements) / sizeof(elements[0]);

void periodic_init(void){printf("  [PER] %d elements loaded.\n",element_count);}

void periodic_menu(void) {
    while (1) {
        set_color(C_CYAN);
        printf("  ======================== PERIODIC TABLE ========================\n");
        set_color(C_RESET);
        printf("  %-4s %-3s %-15s %-10s %s\n", "Z", "Sym", "Name", "Mass", "Category");
        for (int i = 0; i < element_count; i++)
            printf("  %-4d %-3s %-15s %-10.3f %s\n", elements[i].number, elements[i].symbol,
                elements[i].name, elements[i].mass, elements[i].category);
        printf("  0. Back\n  Choice: "); int c; scanf("%d",&c); while(getchar()!='\n');
        if (c == 0) break;
        if (c >= 1 && c <= element_count) {
            Element *e = &elements[c-1];
            printf("\n  %s (%s) - Z=%d, Mass=%.3f u\n  Category: %s\n",
                e->name, e->symbol, e->number, e->mass, e->category);
            printf("  Press Enter..."); getchar();
        }
    }
}
