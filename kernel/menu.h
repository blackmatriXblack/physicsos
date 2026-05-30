/* Category titles and tags */
static const char *cat_names[] = {
    "MECHANICS", "THERMODYNAMICS", "ELECTROMAGNETISM", "OPTICS",
    "QUANTUM MECHANICS", "RELATIVITY", "NUCLEAR PHYSICS",
    "WAVES & FLUIDS", "ASTROPHYSICS", "PARTICLE PHYSICS",
    "CHAOS & NONLINEAR", "ENERGY & ENVIRONMENT"
};
static int cat_formula_start[] = {0, mechanics_count, mechanics_count+thermo_count,
    mechanics_count+thermo_count+em_count, mechanics_count+thermo_count+em_count+optics_count,
    mechanics_count+thermo_count+em_count+optics_count+quantum_count,
    mechanics_count+thermo_count+em_count+optics_count+quantum_count+relativity_count,
    mechanics_count+thermo_count+em_count+optics_count+quantum_count+relativity_count+nuclear_count,
    mechanics_count+thermo_count+em_count+optics_count+quantum_count+relativity_count+nuclear_count+waves_count,
    mechanics_count+thermo_count+em_count+optics_count+quantum_count+relativity_count+nuclear_count+waves_count+astro_count,
    mechanics_count+thermo_count+em_count+optics_count+quantum_count+relativity_count+nuclear_count+waves_count+astro_count+particle_count,
    mechanics_count+thermo_count+em_count+optics_count+quantum_count+relativity_count+nuclear_count+waves_count+astro_count+particle_count+chaos_count
};
static int cat_formula_count[] = {mechanics_count, thermo_count, em_count, optics_count,
    quantum_count, relativity_count, nuclear_count, waves_count, astro_count,
    particle_count, chaos_count, energy_count};
static int num_categories = sizeof(cat_names) / sizeof(cat_names[0]);

static void browse_category(int cat_idx) {
    if (cat_idx < 0 || cat_idx >= num_categories) return;
    int start = cat_formula_start[cat_idx];
    int count = cat_formula_count[cat_idx];
    int page = 0;
    int formulas_per_page = 10;

    while (1) {
        terminal_clear();
        header(cat_names[cat_idx]);
        terminal_printf("  Total formulas: %d  (Page %d/%d)\n\n", count, page+1, (count+formulas_per_page-1)/formulas_per_page);

        int start_idx = page * formulas_per_page;
        int end_idx = start_idx + formulas_per_page;
        if (end_idx > count) end_idx = count;

        for (int i = start_idx; i < end_idx; i++) {
            Formula *f = &all_formulas[i];
            uint8_t c = (i % 2 == 0) ? VGA_LIGHT_CYAN : VGA_WHITE;
            uint8_t old = terminal_setcolor(c);
            terminal_printf("  %3d. %s\n", f->id, f->name);
            terminal_setcolor(old);
            terminal_printf("       %s  [%s]\n", f->formula, f->result_unit);
        }

        terminal_draw_hline(VGA_CYAN);
        terminal_printf("  [n]ext  [p]rev  View [1-9]  [0] Back: ");
        char cmd = terminal_getchar();
        terminal_putchar('\n');

        if (cmd == '0' || cmd == 'q') return;
        if (cmd == 'n' && page < (count+formulas_per_page-1)/formulas_per_page - 1) page++;
        else if (cmd == 'p' && page > 0) page--;
        else if (cmd >= '1' && cmd <= '9') {
            int idx = all_formulas[0].id + page * formulas_per_page + (cmd - '1');
            if (idx < all_formulas[0].id + count) {
                Formula *f = &all_formulas[cat_formula_start[cat_idx] + page * formulas_per_page + (cmd - '1')];
                terminal_clear();
                header(f->name);
                terminal_printf("  Formula: %s\n", f->formula);
                terminal_printf("  Description: %s\n", f->desc);
                terminal_printf("  Result unit: %s\n", f->result_unit);
                terminal_printf("\n  Parameters:\n");
                for (int p = 0; p < 6 && f->params[p][0]; p++)
                    terminal_printf("    %s\n", f->params[p]);
                terminal_draw_hline(VGA_GREEN);
                wait_key();
            }
        }
    }
}

static void main_menu_loop(void) {
    build_master_list();
    while (1) {
        terminal_clear();
        terminal_draw_hline(VGA_LIGHT_CYAN);
        terminal_center("PHYSICAL OS v2.0 - MAIN MENU", VGA_LIGHT_GREEN);
        terminal_printf("            Total: %d formulas, %d physicists, %d constants\n\n",
            all_formula_count, physicist_count, constant_count);
        terminal_draw_hline(VGA_LIGHT_CYAN);
        terminal_printf("\n  ┌─────┬─────────────────────────────────────────┐\n");
        terminal_printf("  │  1  │  FORMULAS BY CATEGORY  (%d formulas)    │\n", all_formula_count);
        terminal_printf("  │  2  │  PHYSICISTS BIOGRAPHIES (%d)            │\n", physicist_count);
        terminal_printf("  │  3  │  PHYSICAL CONSTANTS                      │\n");
        terminal_printf("  │  4  │  PERIODIC TABLE                         │\n");
        terminal_printf("  │  5  │  PARTICLE PHYSICS DATA                  │\n");
        terminal_printf("  │  6  │  CALCULATOR (basic)                     │\n");
        terminal_printf("  │  7  │  SYSTEM INFO                            │\n");
        terminal_printf("  │  0  │  REBOOT                                 │\n");
        terminal_printf("  └─────┴─────────────────────────────────────────┘\n");
        terminal_draw_hline(VGA_LIGHT_CYAN);
        terminal_printf("\n  Enter choice: ");
        char c = terminal_getchar();
        terminal_putchar('\n');

        switch (c) {
            case '1': {
                /* Category selection */
                while (1) {
                    terminal_clear();
                    header("FORMULA CATEGORIES");
                    for (int i = 0; i < num_categories; i++)
                        terminal_printf("  %2d. %-25s (%d formulas)\n", i+1, cat_names[i], cat_formula_count[i]);
                    terminal_draw_hline(VGA_CYAN);
                    terminal_printf("  0. Back\n  Choice: ");
                    char c2 = terminal_getchar();
                    terminal_putchar('\n');
                    if (c2 == '0') break;
                    if (c2 >= '1' && c2 <= '9') {
                        int ci = c2 - '1';
                        if (ci < num_categories) browse_category(ci);
                    }
                }
                break;
            }
            case '2':
                physicists_menu();
                break;
            case '3':
                constants_menu();
                break;
            case '4': {
                terminal_clear();
                header("PERIODIC TABLE OF ELEMENTS");
                terminal_printf("  %-4s %-3s %-15s %-10s %s\n", "Z", "Sym", "Name", "Mass", "Category");
                terminal_draw_hline(VGA_CYAN);
                for (int i = 0; i < element_count; i++)
                    terminal_printf("  %-4d %-3s %-15s %-10.3f %s\n", elements[i].number, elements[i].symbol,
                        elements[i].name, elements[i].mass, elements[i].category);
                wait_key();
                break;
            }
            case '5': {
                terminal_clear();
                header("STANDARD MODEL PARTICLES");
                terminal_printf("  %-20s %-8s %-10s %-6s %s\n", "Name", "Symbol", "Mass (MeV)", "Charge", "Type");
                terminal_draw_hline(VGA_CYAN);
                for (int i = 0; i < particle_count; i++)
                    terminal_printf("  %-20s %-8s %-10.1f %-6.1f %s\n", particles[i].name,
                        particles[i].symbol, particles[i].mass_mev, particles[i].charge_e, particles[i].type);
                wait_key();
                break;
            }
            case '6':
                calculator_mode();
                break;
            case '7': {
                terminal_clear();
                header("SYSTEM INFORMATION");
                terminal_printf("  Physical OS v2.0\n");
                terminal_printf("  Bootable physics operating system\n");
                terminal_printf("  Architecture: i686 (x86)\n");
                terminal_printf("  Display: VGA text mode 80x25\n");
                terminal_printf("  Formula database: %d formulas\n", all_formula_count);
                terminal_printf("  Physicist biographies: %d\n", physicist_count);
                terminal_printf("  Physical constants: %d\n", constant_count);
                terminal_printf("  Elements: %d\n", element_count);
                terminal_printf("  Particles: %d\n", particle_count);
                terminal_printf("  Categories: %d\n", num_categories);
                terminal_printf("\n  Build: C kernel + GRUB multiboot\n");
                wait_key();
                break;
            }
            case '0': {
                terminal_printf("\n  System halt. Press enter to reboot...\n");
                terminal_getchar();
                /* Reboot via keyboard controller */
                outb(0x64, 0xFE);
                break;
            }
        }
    }
}
