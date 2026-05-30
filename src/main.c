#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <windows.h>
#include <time.h>

#include "../include/physics_common.h"
#include "../include/mechanics.h"
#include "../include/thermodynamics.h"
#include "../include/electromagnetism.h"
#include "../include/optics.h"
#include "../include/quantum.h"
#include "../include/relativity.h"
#include "../include/nuclear.h"
#include "../include/physicists.h"
#include "../include/constants.h"
#include "../include/unitconv.h"
#include "../include/periodic.h"
#include "../include/particles.h"
#include "../include/waves.h"
#include "../include/fluid.h"
#include "../include/astrophysics.h"
#include "../include/particlephys.h"
#include "../include/chaos.h"
#include "../include/energy.h"

/* ======================== UTILITY ======================== */
void set_color(int color) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}

void clear_screen(void) {
    system("cls");
}

static void print_banner(void) {
    printf("\n");
    set_color(C_CYAN);
    printf("  ================================================================\n");
    printf("  ||                                                            ||\n");
    set_color(C_GREEN);
    printf("  ||           PHYSICAL OS v2.0 - COMPREHENSIVE PHYSICS         ||\n");
    printf("  ||            WINDOWS CLI EDITION - 400+ FORMULAS             ||\n");
    set_color(C_CYAN);
    printf("  ||                                                            ||\n");
    printf("  ================================================================\n");
    set_color(C_YELLOW);
    printf("  ||   \"The universe is written in the language of mathematics\"  ||\n");
    printf("  ||                    — Galileo Galilei                       ||\n");
    printf("  ================================================================\n");
    set_color(C_RESET);
    printf("\n");
}

static void wait_key(void) {
    printf("\n  Press Enter...");
    getchar();
}

static void header(const char *title) {
    set_color(C_CYAN);
    printf("  ======================== %s ========================\n", title);
    set_color(C_RESET);
}

/* ======================== FORMULA DISPLAY ======================== */
static int search_in_module(Formula *f, int count, const char *tag, const char *term) {
    int found = 0;
    for (int i = 0; i < count; i++) {
        if (strstr(f[i].name, term) || strstr(f[i].desc, term) || strstr(f[i].formula, term)) {
            printf("  [%s] %s: %s\n", tag, f[i].name, f[i].formula);
            found = 1;
        }
    }
    return found;
}

static void search_formulas(const char *term) {
    int found = 0;
    printf("\n  ==================== SEARCH RESULTS ====================\n");
    found += search_in_module(mechanics_formulas, mechanics_formula_count, "Mech", term);
    found += search_in_module(thermodynamics_formulas, thermodynamics_formula_count, "Thermo", term);
    found += search_in_module(electromagnetism_formulas, electromagnetism_formula_count, "EM", term);
    found += search_in_module(optics_formulas, optics_formula_count, "Optics", term);
    found += search_in_module(relativity_formulas, relativity_formula_count, "Rel", term);
    found += search_in_module(quantum_formulas, quantum_formula_count, "QM", term);
    found += search_in_module(nuclear_formulas, nuclear_formula_count, "Nuc", term);
    found += search_in_module(waves_formulas, waves_formula_count, "Waves", term);
    found += search_in_module(fluid_formulas, fluid_formula_count, "Fluid", term);
    found += search_in_module(astro_formulas, astro_formula_count, "Astro", term);
    found += search_in_module(particle_formulas, particle_formula_count, "Part", term);
    found += search_in_module(chaos_formulas, chaos_formula_count, "Chaos", term);
    found += search_in_module(energy_formulas, energy_formula_count, "Energy", term);
    if (!found) printf("  No formulas found matching \"%s\".\n", term);
    printf("  ========================================================\n");
}

/* ======================== MODULE DISPATCH ======================== */
typedef struct {
    const char *name;
    Formula *formulas;
    int *count;
    menu_func_t menu;
    calc_func_t calc;
    info_func_t info;
} Module;

static Module modules[14];
static int module_count = 0;

static void register_module(const char *name, Formula *f, int *c, menu_func_t m, calc_func_t ca, info_func_t i) {
    modules[module_count].name = name;
    modules[module_count].formulas = f;
    modules[module_count].count = c;
    modules[module_count].menu = m;
    modules[module_count].calc = ca;
    modules[module_count].info = i;
    module_count++;
}

static void run_module(int idx) {
    if (idx < 0 || idx >= module_count) return;
    Module *mod = &modules[idx];
    while (1) {
        clear_screen();
        print_banner();
        header(mod->name);
        printf("  Total formulas: %d\n\n", *mod->count);
        int choice = mod->menu();
        clear_screen();
        print_banner();
        if (choice == 0) break;
        if (choice < 1 || choice > *mod->count) {
            printf("  Invalid choice.\n");
            wait_key();
            continue;
        }
        while (1) {
            Formula *f = &mod->formulas[choice-1];
            header(f->name);
            printf("  Formula: %s\n", f->formula);
            printf("  %s\n\n", f->desc);
            printf("  1. Calculate\n");
            printf("  2. Show Info & Details\n");
            printf("  0. Back\n");
            printf("  Choice: ");
            int sub; scanf("%d", &sub); while(getchar()!='\n');
            clear_screen(); print_banner();
            if (sub == 1) mod->calc(choice);
            else if (sub == 2) mod->info(choice);
            else break;
        }
    }
}

/* ======================== MAIN MENU ======================== */
static void print_main_menu(void) {
    set_color(C_GREEN);
    printf("  ======================= MAIN MENU =======================\n");
    set_color(C_RESET);
    printf("  ┌─────┬─────────────────────────────────────────┐\n");
    for (int i = 0; i < module_count; i++) {
        int colors[] = {C_CYAN, C_MAGENTA, C_BLUE, C_YELLOW, C_RED, C_GREEN, C_CYAN,
                        C_MAGENTA, C_YELLOW, C_RED, C_GREEN, C_BLUE, C_CYAN, C_MAGENTA};
        set_color(colors[i % 14]);
        printf("  │ %2d  │ ", i+1);
        set_color(C_RESET);
        printf("%-35s│\n", modules[i].name);
    }
    set_color(C_YELLOW);
    printf("  │  %d  │  SEARCH FORMULAS                       │\n", module_count+1);
    printf("  │  %d  │  PHYSICISTS BIOGRAPHIES (%d)            │\n", module_count+2, physicist_count);
    printf("  │  %d  │  PHYSICAL CONSTANTS                    │\n", module_count+3);
    printf("  │  %d  │  UNIT CONVERTER                        │\n", module_count+4);
    printf("  │  %d  │  PERIODIC TABLE                        │\n", module_count+5);
    printf("  │  %d  │  PARTICLE PHYSICS DATA                 │\n", module_count+6);
    printf("  │  %d  │  CALCULATOR MODE                       │\n", module_count+7);
    printf("  │  %d  │  ASCII VISUALIZATIONS                  │\n", module_count+8);
    set_color(C_RED);
    printf("  │  0  │  EXIT                                   │\n");
    set_color(C_RESET);
    printf("  └─────┴─────────────────────────────────────────┘\n");
    set_color(C_GREEN);
    printf("  =========================================================\n");
    set_color(C_RESET);
    printf("  Choice: ");
}

static void calculator_mode(void) {
    clear_screen();
    print_banner();
    header("CALCULATOR");
    printf("  Type expressions or 'exit' to quit.\n");
    printf("  Commands: calc, help, constants, history\n\n");
    char input[256];
    char history[20][256]; int hist_idx = 0;
    while (1) {
        printf("  >> ");
        if (!fgets(input, 256, stdin)) break;
        input[strcspn(input,"\n")]=0;
        if (strcmp(input,"exit")==0||strcmp(input,"quit")==0||strcmp(input,"q")==0) break;
        strcpy(history[hist_idx++%20], input);
        /* parse and compute */
        double a=0,b=0,result=0;
        char op=0;
        if (sscanf(input,"%lf %c %lf",&a,&op,&b)==3) {
            switch(op) {
                case '+': result=a+b; break;
                case '-': result=a-b; break;
                case '*': result=a*b; break;
                case '/': if(b!=0)result=a/b; else{printf("  Error: div by 0\n");continue;} break;
                default: printf("  Unknown op\n"); continue;
            }
            printf("  = %.6g\n", result);
        } else {
            printf("  Usage: a + b, a - b, a * b, a / b\n");
        }
    }
}

static void draw_sine_wave(void) {
    printf("\n  ASCII Sine Wave:\n\n");
    for (int y = -8; y <= 8; y++) {
        printf("  ");
        for (int x = 0; x < 64; x++) {
            double val = sin(x * 0.2);
            int pos = (int)(val * 8 + 0.5);
            printf("%c", pos == y ? '*' : ' ');
        }
        printf("\n");
    }
}

static void draw_mandelbrot(void) {
    printf("\n  ASCII Mandelbrot Set (-2 to 1, -1 to 1):\n\n");
    const char *chars = " .:-=+*#%@";
    for (int y = 0; y < 24; y++) {
        printf("  ");
        for (int x = 0; x < 78; x++) {
            double cx = -2.0 + x * 3.0 / 78.0;
            double cy = -1.0 + y * 2.0 / 24.0;
            double zx = 0, zy = 0;
            int iter;
            for (iter = 0; iter < 100; iter++) {
                double tmp = zx*zx - zy*zy + cx;
                zy = 2*zx*zy + cy;
                zx = tmp;
                if (zx*zx + zy*zy > 4) break;
            }
            printf("%c", chars[iter / 10 >= 9 ? 9 : iter / 10]);
        }
        printf("\n");
    }
}

static void draw_projectile(void) {
    printf("\n  ASCII Projectile Trajectory:\n\n");
    double v0=30, theta=45*M_PI/180, g=9.81;
    double t_max = 2*v0*sin(theta)/g;
    double x_max = v0*cos(theta)*t_max;
    for (int y = 18; y >= 0; y--) {
        printf("  ");
        for (int x = 0; x <= 60; x++) {
            double px = x * x_max / 60.0;
            double t = px / (v0*cos(theta));
            double py = v0*sin(theta)*t - 0.5*g*t*t;
            int py_pix = (int)(py / x_max * 60);
            if (py_pix < 0) py_pix = 0;
            if (py_pix >= 18) py_pix = 18;
            if (py_pix == y && py > 0 && t <= t_max) printf("*");
            else if (y == 0 && x % 10 == 0) printf("|");
            else printf(" ");
        }
        printf("\n");
    }
}

static void ascii_visualizations(void) {
    clear_screen(); print_banner(); header("ASCII VISUALIZATIONS");
    while (1) {
        printf("\n  1. Sine Wave\n  2. Mandelbrot Fractal\n  3. Projectile Motion\n  0. Back\n  Choice: ");
        int c; scanf("%d",&c); while(getchar()!='\n');
        if(c==0) break;
        clear_screen(); print_banner();
        if(c==1) draw_sine_wave();
        else if(c==2) draw_mandelbrot();
        else if(c==3) draw_projectile();
        wait_key();
        clear_screen(); print_banner(); header("ASCII VISUALIZATIONS");
    }
}

/* ======================== MAIN ======================== */
int main(void) {
    SetConsoleTitle("Physical OS v2.0");
    srand(time(0));

    /* Initialize all modules */
    mechanics_init(); thermodynamics_init(); electromagnetism_init();
    optics_init(); quantum_init(); relativity_init(); nuclear_init();
    physicists_init(); constants_init(); unitconv_init(); periodic_init();
    particles_init(); waves_init(); fluid_init(); astro_init();
    particlephys_init(); chaos_init(); energy_init();

    /* Register modules */
    register_module("MECHANICS", mechanics_formulas, &mechanics_formula_count,
        mechanics_menu, mechanics_run_calculation, mechanics_show_info);
    register_module("THERMODYNAMICS", thermodynamics_formulas, &thermodynamics_formula_count,
        thermodynamics_menu, thermodynamics_run_calculation, thermodynamics_show_info);
    register_module("ELECTROMAGNETISM", electromagnetism_formulas, &electromagnetism_formula_count,
        electromagnetism_menu, electromagnetism_run_calculation, electromagnetism_show_info);
    register_module("OPTICS", optics_formulas, &optics_formula_count,
        optics_menu, optics_run_calculation, optics_show_info);
    register_module("QUANTUM MECHANICS", quantum_formulas, &quantum_formula_count,
        quantum_menu, quantum_run_calculation, quantum_show_info);
    register_module("RELATIVITY", relativity_formulas, &relativity_formula_count,
        relativity_menu, relativity_run_calculation, relativity_show_info);
    register_module("NUCLEAR PHYSICS", nuclear_formulas, &nuclear_formula_count,
        nuclear_menu, nuclear_run_calculation, nuclear_show_info);
    register_module("WAVES & OSCILLATIONS", waves_formulas, &waves_formula_count,
        waves_menu, waves_run_calculation, waves_show_info);
    register_module("FLUID MECHANICS", fluid_formulas, &fluid_formula_count,
        fluid_menu, fluid_run_calculation, fluid_show_info);
    register_module("ASTROPHYSICS", astro_formulas, &astro_formula_count,
        astro_menu, astro_run_calculation, astro_show_info);
    register_module("PARTICLE PHYSICS", particle_formulas, &particle_formula_count,
        particlephys_menu, particlephys_run_calculation, particlephys_show_info);
    register_module("CHAOS & NONLINEAR", chaos_formulas, &chaos_formula_count,
        chaos_menu, chaos_run_calculation, chaos_show_info);
    register_module("ENERGY & ENVIRONMENT", energy_formulas, &energy_formula_count,
        energy_menu, energy_run_calculation, energy_show_info);

    /* Total formula count */
    int total = 0;
    for (int i = 0; i < module_count; i++) total += *modules[i].count;

    while (1) {
        clear_screen();
        print_banner();
        printf("\n  System Status: %d formulas across %d categories\n",
            total, module_count);
        printf("  %d physicist biographies\n", physicist_count);
        printf("  %d physical constants\n", constant_count);
        printf("  %d unit conversions\n\n", unit_conv_count);

        print_main_menu();
        int choice; scanf("%d", &choice); while(getchar()!='\n');

        if (choice == 0) {
            clear_screen();
            set_color(C_CYAN);
            printf("\n\n");
            printf("  ================================================================\n");
            printf("  ||                                                            ||\n");
            printf("  ||     Thank you for using Physical OS v2.0!                   ||\n");
            printf("  ||                                                            ||\n");
            printf("  ||      \"The important thing is not to stop questioning.\"      ||\n");
            printf("  ||                    — Albert Einstein                       ||\n");
            printf("  ||                                                            ||\n");
            printf("  ================================================================\n");
            set_color(C_RESET);
            printf("\n");
            break;
        }

        if (choice >= 1 && choice <= module_count) {
            run_module(choice - 1);
            continue;
        }

        int extra = module_count;
        if (choice == extra + 1) {
            clear_screen(); print_banner(); header("SEARCH FORMULAS");
            printf("  Enter search term (0 to cancel): ");
            char term[128]; fgets(term,128,stdin);
            term[strcspn(term,"\n")]=0;
            if (strcmp(term,"0")!=0) search_formulas(term);
            wait_key(); continue;
        }
        if (choice == extra + 2) {
            while (1) {
                clear_screen(); print_banner(); header("PHYSICISTS BIOGRAPHIES");
                printf("  Total: %d physicists\n\n", physicist_count);
                int p = physicists_menu();
                if (p == 0) break;
                clear_screen(); print_banner();
                physicists_show_bio(p);
                wait_key();
            }
            continue;
        }
        if (choice == extra + 3) { constants_menu(); continue; }
        if (choice == extra + 4) { unitconv_menu(); continue; }
        if (choice == extra + 5) { periodic_menu(); continue; }
        if (choice == extra + 6) { particles_menu(); continue; }
        if (choice == extra + 7) { calculator_mode(); continue; }
        if (choice == extra + 8) { ascii_visualizations(); continue; }

        printf("  Invalid choice.\n");
        wait_key();
    }
    return 0;
}
