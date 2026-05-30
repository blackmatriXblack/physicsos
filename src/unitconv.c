#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/physics_common.h"
#include "../include/unitconv.h"

UnitConv unit_conversions[] = {
    {"Length","m","km",1e-3},{"Length","km","m",1e3},{"Length","miles","km",1.60934},
    {"Length","feet","m",0.3048},{"Length","inches","cm",2.54},{"Length","AU","m",1.495978707e11},
    {"Length","ly","m",9.46073e15},{"Length","pc","m",3.08568e16},{"Length","angstrom","m",1e-10},
    {"Mass","kg","g",1e3},{"Mass","g","kg",1e-3},{"Mass","kg","lbs",2.20462},
    {"Mass","kg","tons",1e-3},{"Mass","sun mass","kg",1.98847e30},{"Mass","MeV/c²","kg",1.78266e-30},
    {"Time","s","ms",1e3},{"Time","s","min",1.0/60.0},{"Time","min","s",60},
    {"Time","s","hours",1.0/3600.0},{"Time","years","s",3.15576e7},{"Time","days","s",86400},

    {"Energy","J","eV",6.242e18},{"Energy","eV","J",1.602e-19},{"Energy","J","cal",0.239006},
    {"Energy","J","kWh",2.77778e-7},{"Energy","J","MeV",6.242e12},{"Energy","J","erg",1e7},
    {"Pressure","Pa","atm",9.86923e-6},{"Pressure","Pa","bar",1e-5},{"Pressure","Pa","mmHg",7.50062e-3},
    {"Pressure","Pa","psi",1.45038e-4},{"Power","W","hp",1.34102e-3},{"Power","W","kW",1e-3},
    {"Force","N","dyn",1e5},{"Force","N","kgf",0.101972},{"Force","N","lbf",0.224809},
    {"Frequency","Hz","kHz",1e-3},{"Frequency","Hz","MHz",1e-6},{"Frequency","Hz","GHz",1e-9},
    {"Angle","rad","deg",57.2958},{"Angle","deg","rad",0.0174533},{"Angle","arcsec","rad",4.84814e-6},
    {"Volume","m³","L",1e3},{"Volume","L","m³",1e-3},{"Volume","m³","gal",264.172},
    {"Speed","m/s","km/h",3.6},{"Speed","km/h","m/s",0.277778},{"Speed","mph","m/s",0.44704},
};
int unit_conv_count = sizeof(unit_conversions) / sizeof(unit_conversions[0]);

void unitconv_init(void){printf("  [UNIT] %d conversions loaded.\n",unit_conv_count);}

void unitconv_menu(void) {
    while (1) {
        set_color(C_CYAN);
        printf("  ======================== UNIT CONVERTER ========================\n");
        set_color(C_RESET);
        /* Show categories */
        char last_cat[32]="";
        for (int i = 0; i < unit_conv_count; i++) {
            if (strcmp(unit_conversions[i].category, last_cat) != 0) {
                printf("\n  [%s]\n", unit_conversions[i].category);
                strcpy(last_cat, unit_conversions[i].category);
            }
            printf("  %2d. %-15s → %-10s (x%.6g)\n", i+1, unit_conversions[i].from_unit,
                unit_conversions[i].to_unit, unit_conversions[i].factor);
        }
        printf("\n  Select conversion (0 to use, then enter value):\n");
        printf("  0. Back\n  Choice: ");
        int c; scanf("%d",&c); while(getchar()!='\n');
        if (c == 0) break;
        if (c < 1 || c > unit_conv_count) continue;
        UnitConv *conv = &unit_conversions[c-1];
        printf("  Convert %s → %s\n", conv->from_unit, conv->to_unit);
        printf("  Enter value in %s: ", conv->from_unit);
        double val; scanf("%lf",&val); while(getchar()!='\n');
        double result = val * conv->factor;
        printf("  %.6g %s = %.6g %s\n", val, conv->from_unit, result, conv->to_unit);
        printf("  Press Enter..."); getchar();
    }
}
