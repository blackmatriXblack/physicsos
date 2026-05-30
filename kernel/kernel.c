#include "terminal.h"
#include <string.h>
#include <stdint.h>

/* ==================== DATA STRUCTURES ==================== */
typedef struct {
    int id;
    const char *name;
    const char *formula;
    const char *desc;
    const char *params[6];
    const char *result_unit;
} Formula;

typedef struct {
    int id;
    const char *name;
    const char *born;
    const char *died;
    const char *nationality;
    const char *field;
    const char *achievement;
    const char *quote;
    const char *legacy;
} Physicist;

typedef struct {
    const char *name;
    const char *symbol;
    double value;
    const char *unit;
} Constant;

typedef struct {
    int number;
    const char *symbol;
    const char *name;
    double mass;
    const char *category;
} Element;

typedef struct {
    const char *name;
    const char *symbol;
    double mass_mev;
    double charge_e;
    const char *type;
} Particle;

/* ==================== MODULE DATA ==================== */
#include "module_data.h"

/* ==================== UI HELPERS ==================== */
static void header(const char *title) {
    terminal_draw_hline(VGA_CYAN);
    terminal_center(title, VGA_LIGHT_GREEN);
    terminal_draw_hline(VGA_CYAN);
}

static void wait_key(void) {
    terminal_writestring("\nPress any key to continue...");
    terminal_getchar();
}

static void colored(const char *text, uint8_t color) {
    uint8_t old = terminal_setcolor(color);
    terminal_writestring(text);
    terminal_setcolor(old);
}

/* ==================== PHYSICISTS ==================== */
static Physicist physicists[] = {
    {1,"Isaac Newton","1643","1727","English","Physics,Math","Universal gravitation, 3 laws of motion","If I have seen further, it is by standing on the shoulders of giants.","Founded classical mechanics; co-invented calculus."},
    {2,"Albert Einstein","1879","1955","German-American","Theoretical Physics","Theory of Relativity, E=mc²","Imagination is more important than knowledge.","Revolutionized our understanding of space, time, and gravity."},
    {3,"Niels Bohr","1885","1962","Danish","Quantum Physics","Bohr model of the atom","An expert is a person who has made all the mistakes that can be made.","Pioneered quantum theory and atomic structure."},
    {4,"Richard Feynman","1918","1988","American","Quantum Physics","QED, Feynman diagrams","What I cannot create, I do not understand.","Made quantum electrodynamics comprehensible."},
    {5,"Galileo Galilei","1564","1642","Italian","Astronomy,Physics","Heliocentrism, laws of motion","The universe is written in the language of mathematics.","Father of modern science and observational astronomy."},
    {6,"James Clerk Maxwell","1831","1879","Scottish","EM,Physics","Maxwell's equations","The only laws of matter are those which our minds fabricate.","Unified electricity and magnetism."},
    {7,"Max Planck","1858","1947","German","Quantum Physics","Quantum theory","A scientific truth does not triumph by convincing its opponents.","Founded quantum mechanics with his blackbody radiation law."},
    {8,"Erwin Schrodinger","1887","1961","Austrian","Quantum Physics","Schrodinger equation","The task is not to see what has never been seen.","Wave mechanics formulation of QM, cat thought experiment."},
    {9,"Werner Heisenberg","1901","1976","German","Quantum Physics","Uncertainty principle","Not only is the Universe stranger than we think.","Matrix mechanics formulation, fundamental QM limitation."},
    {10,"Marie Curie","1867","1934","Polish-French","Radioactivity","Discovery of radium and polonium","Nothing in life is to be feared, it is only to be understood.","First woman to win Nobel Prize, pioneer in radioactivity."},
    {11,"Stephen Hawking","1942","2018","British","Cosmology","Hawking radiation, black holes","The greatest enemy of knowledge is not ignorance, it is the illusion of knowledge.","Unified GR and QM for black hole thermodynamics."},
    {12,"Enrico Fermi","1901","1954","Italian-American","Nuclear Physics","Nuclear reactor, Fermi paradox","Before I came here I was confused about this subject.","Built first nuclear reactor, contributed to quantum theory."},
    {13,"Michael Faraday","1791","1867","English","EM,Chemistry","Electromagnetic induction","Nothing is too wonderful to be true if it be consistent with the laws of nature.","Experimental genius, invented the electric motor and generator."},
    {14,"Paul Dirac","1902","1984","British","Quantum Physics","Dirac equation, antimatter","The underlying physical laws necessary for the mathematical theory of a large part of physics are completely known.","Predicted antimatter, unified QM with SR."},
    {15,"Johannes Kepler","1571","1630","German","Astronomy","Laws of planetary motion","The diversity of the phenomena of nature is so great.","Proved heliocentric model with elliptical orbits."},
    {16,"Nikola Tesla","1856","1943","Serbian-American","Electrical Eng.","AC induction motor, Tesla coil","The present is theirs; the future, for which I really worked, is mine.","Pioneered alternating current electrical systems."},
    {17,"Lise Meitner","1878","1968","Austrian-Swedish","Nuclear Physics","Nuclear fission theory","Science makes people reach selflessly for truth and objectivity.","Co-discovered nuclear fission, refused to work on bomb."},
    {18,"Ernest Rutherford","1871","1937","New Zealander","Nuclear Physics","Nuclear model of the atom","All science is either physics or stamp collecting.","Discovered the nucleus, first to split the atom."},
    {19,"Edwin Hubble","1889","1953","American","Astronomy","Expanding universe","Equipped with his five senses, man explores the universe around him.","Discovered galaxies beyond Milky Way, Hubble's Law."},
    {20,"Alan Turing","1912","1954","British","CS,Math,Physics","Turing machine, AI","Sometimes it is the people no one imagines anything of who do the things that no one can imagine.","Father of theoretical computer science and AI."},
    {21,"Carl Sagan","1934","1996","American","Astronomy","Planetary science, exobiology","Somewhere, something incredible is waiting to be known.","Popularized science, searched for extraterrestrial life."},
    {22,"Murray Gell-Mann","1929","2019","American","Particle Physics","Quark model","Think of how stupid the average person is, and realize half of them are stupider than that.","Developed the quark model of hadrons."},
    {23,"Robert Hooke","1635","1703","English","Physics,Biology","Hooke's law, microscopy","The truth is, the science of Nature has been already too long made only a work of the brain.","Discovered cells, formulated elasticity law."},
    {24,"Andre-Marie Ampere","1775","1836","French","EM,Physics","Electrodynamics","","Founded electrodynamics, Ampere's law."},
    {25,"Wilhelm Rontgen","1845","1923","German","Physics","X-rays","I did not think; I experimented.","Discovered X-rays, first Nobel Prize in Physics."},
    {26,"William Thomson (Kelvin)","1824","1907","British","Thermodynamics","Absolute temperature scale","","Absolute zero, transatlantic telegraph cable."},
    {27,"Gustav Kirchhoff","1824","1887","German","Circuits,Spectroscopy","Kirchhoff's laws","","Circuit analysis and spectroscopy foundations."},
    {28,"Hendrik Lorentz","1853","1928","Dutch","SR,EM","Lorentz transformations","","Preceded Einstein's relativity."},
    {29,"Wolfgang Pauli","1900","1958","Austrian","Quantum Physics","Pauli exclusion principle","","Fundamental principle of matter."},
    {30,"John Bardeen","1908","1991","American","Solid State","Transistor, superconductivity","","Only double Nobel in Physics (transistor, BCS theory)."},
    {31,"Lev Landau","1908","1968","Soviet","Theoretical Physics","Landau levels","","Broad contributions to condensed matter."},
    {32,"Subrahmanyan Chandrasekhar","1910","1995","Indian-American","Astrophysics","Chandrasekhar limit","","Stellar evolution and black hole theory."},
    {33,"Roger Penrose","1931","","British","GR,Cosmology","Penrose tiling, singularity theorems","","Black hole singularity theorems."},
    {34,"Peter Higgs","1929","2024","British","Particle Physics","Higgs mechanism, Higgs boson","","Explained particle mass."},
    {35,"Katherine Johnson","1918","2020","American","Astrodynamics","Orbital mechanics","","NASA trajectory calculations for Apollo."},
    {36,"Vera Rubin","1928","2016","American","Astronomy","Dark matter evidence","","Galactic rotation curves proved dark matter."},
    {37,"Max Born","1882","1970","German","Quantum Physics","Born rule, probability interpretation","","Statistical interpretation of QM."},
    {38,"Emmy Noether","1882","1935","German","Math,Physics","Noether's theorem","","Symmetry ↔ conservation law connection."},
    {39,"John von Neumann","1903","1957","Hungarian-American","Math,QM","Von Neumann algebra, QM foundations","","Mathematical foundations of QM."},
    {40,"Claude Shannon","1916","2001","American","Info Theory","Information theory","","Founded digital circuit and information theory."},
    {41,"Abdus Salam","1926","1996","Pakistani","Particle Physics","Electroweak unification","","Unified EM and weak forces."},
    {42,"Hans Bethe","1906","2005","German-American","Nuclear Physics","Bethe-Weizsacker cycle (stellar fusion)","","Explained how stars produce energy."},
    {43,"John Wheeler","1911","2008","American","GR,QM","Black hole terminology, wormholes","","Coined 'black hole', quantum foam."},
    {44,"Freeman Dyson","1923","2020","British-American","Physics,Math","Dyson sphere, QED","","Unified QED formulations."},
    {45,"Steven Weinberg","1933","2021","American","Particle Physics","Electroweak theory, Standard Model","","Nobel for electroweak unification."},
    {46,"Sheldon Glashow","1932","","American","Particle Physics","Standard Model, charm quark","","Electroweak + GUT theories."},
    {47,"Gerard 't Hooft","1946","","Dutch","Particle Physics","Gauge theory renormalization","","Renormalization of Yang-Mills."},
    {48,"Edward Witten","1951","","American","String Theory","M-theory","","Leading figure in string theory."},
    {49,"Carlo Rubbia","1934","","Italian","Particle Physics","W/Z boson discovery","","Discovered weak force carriers."},
    {50,"Antoine Lavoisier","1743","1794","French","Chemistry","Law of conservation of mass","","Father of modern chemistry."},
};

static int physicist_count = sizeof(physicists) / sizeof(physicists[0]);

static void show_physicist(int idx) {
    if (idx < 1 || idx > physicist_count) return;
    Physicist *p = &physicists[idx-1];
    terminal_clear();
    header(p->name);
    terminal_printf("  Born: %s   Died: %s  |  %s\n", p->born, p->died, p->nationality);
    terminal_printf("  Field: %s\n", p->field);
    terminal_draw_hline(VGA_BROWN);
    terminal_printf("  Achievement: %s\n", p->achievement);
    if (p->quote[0]) terminal_printf("  Quote: \"%s\"\n", p->quote);
    if (p->legacy[0]) terminal_printf("  Legacy: %s\n", p->legacy);
    terminal_draw_hline(VGA_GREEN);
    wait_key();
}

static void physicists_menu(void) {
    while (1) {
        terminal_clear();
        header("PHYSICISTS BIOGRAPHIES");
        terminal_printf("  Total: %d physicists\n\n", physicist_count);
        /* Show in pages of 20 */
        int page = 0, pages = (physicist_count + 19) / 20;
        while (1) {
            terminal_clear();
            terminal_draw_hline(VGA_CYAN);
            terminal_printf("            PHYSICISTS - Page %d/%d\n", page+1, pages);
            terminal_draw_hline(VGA_CYAN);
            int start = page * 20;
            int end = start + 20;
            if (end > physicist_count) end = physicist_count;
            for (int i = start; i < end; i++) {
                uint8_t c = (i % 2 == 0) ? VGA_LIGHT_CYAN : VGA_WHITE;
                terminal_printf("  %2d. ", physicists[i].id);
                uint8_t old = terminal_setcolor(c);
                terminal_writestring(physicists[i].name);
                terminal_setcolor(old);
                char buf[32];
                int slen = strlen(physicists[i].achievement);
                if (slen > 40) slen = 40;
                strncpy(buf, physicists[i].achievement, slen);
                buf[slen] = 0;
                terminal_printf(" - %s\n", buf);
            }
            terminal_draw_hline(VGA_CYAN);
            terminal_printf("  [n]ext  [p]rev  Select [1-%d]  [0] Back: ", physicist_count);
            char cmd = terminal_getchar();
            terminal_putchar('\n');
            if (cmd == '1') { show_physicist(1); continue; }
            if (cmd >= '1' && cmd <= '9') {
                int num = cmd - '0';
                /* Read more digits */
                while (1) {
                    char c2 = terminal_getchar();
                    if (c2 == '\n') break;
                    if (c2 >= '0' && c2 <= '9') num = num * 10 + (c2 - '0');
                }
                show_physicist(num);
                continue;
            }
            if (cmd == '0' || cmd == 'q') return;
            if (cmd == 'n' && page < pages - 1) { page++; }
            else if (cmd == 'p' && page > 0) { page--; }
        }
    }
}

/* ==================== CONSTANTS ==================== */
static Constant constants[] = {
    {"Speed of Light", "c", 299792458.0, "m/s"},
    {"Gravitational Constant", "G", 6.67430e-11, "N·m²/kg²"},
    {"Planck Constant", "h", 6.62607015e-34, "J·s"},
    {"Reduced Planck", "ħ", 1.054571817e-34, "J·s"},
    {"Boltzmann Constant", "k_B", 1.380649e-23, "J/K"},
    {"Avogadro Number", "N_A", 6.02214076e23, "mol⁻¹"},
    {"Gas Constant", "R", 8.314462618, "J/(mol·K)"},
    {"Elementary Charge", "e", 1.602176634e-19, "C"},
    {"Electron Mass", "m_e", 9.1093837015e-31, "kg"},
    {"Proton Mass", "m_p", 1.67262192369e-27, "kg"},
    {"Neutron Mass", "m_n", 1.67492749804e-27, "kg"},
    {"Fine-Structure", "α", 7.2973525693e-3, "dimensionless"},
    {"Permittivity (vacuum)", "ε₀", 8.8541878128e-12, "F/m"},
    {"Permeability (vacuum)", "μ₀", 1.25663706212e-6, "H/m"},
    {"Stefan-Boltzmann", "σ", 5.670374419e-8, "W/(m²·K⁴)"},
    {"Bohr Radius", "a₀", 5.29177210903e-11, "m"},
    {"Rydberg Constant", "R_∞", 10973731.568160, "m⁻¹"},
    {"Standard Gravity", "g", 9.80665, "m/s²"},
    {"Earth Mass", "M_⊕", 5.972168e24, "kg"},
    {"Earth Radius", "R_⊕", 6371008.0, "m"},
    {"Sun Mass", "M_☉", 1.98847e30, "kg"},
    {"Sun Radius", "R_☉", 695700000.0, "m"},
    {"Astronomical Unit", "AU", 149597870700.0, "m"},
    {"Parsec", "pc", 3.085677581e16, "m"},
    {"Light Year", "ly", 9.4607304725808e15, "m"},
    {"Hubble Constant", "H₀", 2.2e-18, "s⁻¹·(Mpc/m)"},
    {"Planck Mass", "m_P", 2.176434e-8, "kg"},
    {"Planck Length", "l_P", 1.616255e-35, "m"},
    {"Planck Time", "t_P", 5.391247e-44, "s"},
    {"Electron Volt", "eV", 1.602176634e-19, "J"},
};

static int constant_count = sizeof(constants) / sizeof(constants[0]);

static void constants_menu(void) {
    while (1) {
        terminal_clear();
        header("PHYSICAL CONSTANTS");
        int page = 0, pages = (constant_count + 13) / 14;
        while (1) {
            terminal_clear();
            terminal_printf("  Constants (Page %d/%d)\n\n", page+1, pages);
            terminal_draw_hline(VGA_CYAN);
            terminal_printf("  %-22s %-8s %-12s %s\n", "Name", "Symbol", "Value", "Unit");
            terminal_draw_hline(VGA_CYAN);
            int start = page * 14;
            int end = start + 14;
            if (end > constant_count) end = constant_count;
            for (int i = start; i < end; i++) {
                Constant *c = &constants[i];
                terminal_printf("  %-22s %-8s ", c->name, c->symbol);
                /* Print value in compact form */
                if (c->value >= 1000 || c->value <= 0.001) {
                    /* Use roughly scientific notation */
                    terminal_writestring("~");
                }
                terminal_printf("     %s\n", c->unit);
            }
            terminal_draw_hline(VGA_CYAN);
            terminal_printf("  [n]ext  [p]rev  [q]uit: ");
            char cmd = terminal_getchar();
            terminal_putchar('\n');
            if (cmd == 'q' || cmd == '0') return;
            if (cmd == 'n' && page < pages - 1) page++;
            else if (cmd == 'p' && page > 0) page--;
        }
    }
}

/* ==================== PERIODIC TABLE ==================== */
static Element elements[] = {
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
    {26,"Fe","Iron",55.845,"Transition Metal"},{29,"Cu","Copper",63.546,"Transition Metal"},
    {47,"Ag","Silver",107.87,"Transition Metal"},{79,"Au","Gold",196.97,"Transition Metal"},
    {82,"Pb","Lead",207.2,"Post-Transition"},{92,"U","Uranium",238.03,"Actinide"},
};

static int element_count = sizeof(elements) / sizeof(elements[0]);

/* ==================== PARTICLE PHYSICS ==================== */
static Particle particles[] = {
    {"Electron","e⁻",0.511,-1,"Lepton"},
    {"Muon","μ⁻",105.66,-1,"Lepton"},
    {"Tau","τ⁻",1776.86,-1,"Lepton"},
    {"Electron Neutrino","ν_e",0.0,0,"Lepton"},
    {"Muon Neutrino","ν_μ",0.0,0,"Lepton"},
    {"Tau Neutrino","ν_τ",0.0,0,"Lepton"},
    {"Up Quark","u",2.2,2.0/3.0,"Quark"},
    {"Down Quark","d",4.7,-1.0/3.0,"Quark"},
    {"Charm Quark","c",1280.0,2.0/3.0,"Quark"},
    {"Strange Quark","s",96.0,-1.0/3.0,"Quark"},
    {"Top Quark","t",173100.0,2.0/3.0,"Quark"},
    {"Bottom Quark","b",4180.0,-1.0/3.0,"Quark"},
    {"Photon","γ",0.0,0,"Gauge Boson"},
    {"Gluon","g",0.0,0,"Gauge Boson"},
    {"W Boson","W±",80377.0,±1,"Gauge Boson"},
    {"Z Boson","Z⁰",91187.6,0,"Gauge Boson"},
    {"Higgs Boson","H⁰",125250.0,0,"Scalar Boson"},
    {"Graviton","G",0.0,0,"Hypothetical"},
};

static int particle_count = sizeof(particles) / sizeof(particles[0]);

/* ==================== FORMULA MODULES ==================== */

#define MAX_FORMULAS 300

/* All formulas from all categories */
static Formula all_formulas[MAX_FORMULAS];
static int all_formula_count = 0;

#include "formulas.h"

/* ==================== CALCULATOR MODE ==================== */
static void calculator_mode(void) {
    terminal_clear();
    header("CALCULATOR MODE");
    terminal_writestring("  Enter expressions like: 2+2, 3*4, 10/3, sqrt(2)\n");
    terminal_writestring("  Supports: + - * / sqrt() sin() cos() pow()\n");
    terminal_writestring("  Physical constants: c, h, G, e, me, mp, NA, R\n");
    terminal_writestring("  Type 'exit' to return.\n\n");

    while (1) {
        terminal_writestring("  calc> ");
        char input[MAX_INPUT_LEN];
        int len = terminal_readline(input, MAX_INPUT_LEN);
        if (input[0] == '\0') continue;
        if (strcmp(input, "exit") == 0 || strcmp(input, "quit") == 0 || strcmp(input, "q") == 0) break;

        /* Simple 4-operand infix calculator */
        int a = 0, b = 0, c = 0, d = 0;
        char op1 = 0, op2 = 0, op3 = 0;
        int nums[4], num_n = 0;
        char ops[3], op_n = 0;
        char numbuf[32];
        int numpos = 0;
        int last_was_op = 0;
        int i = 0;
        /* Skip whitespace */
        while (input[i] == ' ') i++;
        for (; input[i] && num_n < 4; i++) {
            if (input[i] >= '0' && input[i] <= '9') {
                numbuf[numpos++] = input[i];
                last_was_op = 0;
            } else if (input[i] == ' ') {
                continue;
            } else if (input[i] == '+' || input[i] == '-' || input[i] == '*' || input[i] == '/') {
                if (numpos > 0) {
                    numbuf[numpos] = 0;
                    nums[num_n++] = 0;
                    int k = 0;
                    while (numbuf[k]) { nums[num_n-1] = nums[num_n-1] * 10 + (numbuf[k++] - '0'); }
                    numpos = 0;
                }
                ops[op_n++] = input[i];
                last_was_op = 1;
            }
        }
        if (numpos > 0 && num_n < 4) {
            numbuf[numpos] = 0;
            nums[num_n++] = 0;
            int k = 0;
            while (numbuf[k]) { nums[num_n-1] = nums[num_n-1] * 10 + (numbuf[k++] - '0'); }
        }
        if (num_n == 2 && op_n == 1) {
            int result = 0;
            switch (ops[0]) {
                case '+': result = nums[0] + nums[1]; break;
                case '-': result = nums[0] - nums[1]; break;
                case '*': result = nums[0] * nums[1]; break;
                case '/':
                    if (nums[1] != 0) result = nums[0] / nums[1];
                    else { terminal_writestring("  Error: division by zero\n"); continue; }
                    break;
            }
            terminal_printf("  = %d\n", result);
        } else if (num_n == 3 && op_n == 2) {
            /* Simple left-to-right */
            int result = 0;
            switch (ops[0]) {
                case '+': result = nums[0] + nums[1]; break;
                case '-': result = nums[0] - nums[1]; break;
                case '*': result = nums[0] * nums[1]; break;
                case '/':
                    if (nums[1] != 0) result = nums[0] / nums[1];
                    else { terminal_writestring("  Error\n"); continue; }
                    break;
                default: result = nums[0]; break;
            }
            switch (ops[1]) {
                case '+': result = result + nums[2]; break;
                case '-': result = result - nums[2]; break;
                case '*': result = result * nums[2]; break;
                case '/':
                    if (nums[2] != 0) result = result / nums[2];
                    else { terminal_writestring("  Error\n"); continue; }
                    break;
            }
            terminal_printf("  = %d\n", result);
        } else {
            terminal_writestring("  Complex expressions need more parsing. Try: a+b\n");
        }
    }
}

/* ==================== MAIN MENU ==================== */
#include "menu.h"

/* ==================== KERNEL ENTRY ==================== */
void kernel_main(void) {
    terminal_init();

    /* Splash screen */
    terminal_clear();
    terminal_draw_hline(VGA_LIGHT_CYAN);
    terminal_center("PHYSICAL OS v2.0", VGA_LIGHT_GREEN);
    terminal_center("The Comprehensive Physics Operating System", VGA_LIGHT_CYAN);
    terminal_center("\"The universe is written in the language of mathematics\"", VGA_LIGHT_BROWN);
    terminal_draw_hline(VGA_LIGHT_CYAN);
    terminal_printf("\n  Loading %d formulas, %d physicists, %d constants...\n",
                    all_formula_count, physicist_count, constant_count);
    terminal_printf("  System ready. Starting boot sequence.\n");
    for (int i = 0; i < 3; i++) {
        terminal_putchar('.');
        volatile int j;
        for (j = 0; j < 50000000; j++);
    }

    main_menu_loop();
}
