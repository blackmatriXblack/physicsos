/* Physical OS Flat Binary Kernel
   Compiles with: gcc -m32 -ffreestanding -nostdlib -c
   Links with ld --oformat binary + linker script */

typedef unsigned char  uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int   uint32_t;

#define VGA_WIDTH  80
#define VGA_HEIGHT 25
#define VGA_ADDR   ((volatile uint16_t*)0xB8000)

/* ======================= TERMINAL ======================= */
static int row = 0, col = 0;
static uint8_t color = 0x07;

/* Forward declarations */
static void putchar(char c);
static void serial_putchar(char c);
static void prints(const char *s);
static void print_dec(int val);
static void clear(void);
static uint8_t inb(uint16_t port);
static void outb(uint16_t port, uint8_t val);
static char getkey(void);
static void readline(char *buf, int max);
void kernel_main(void);
/* Entry point - placed first so it's at 0x10000 */
void _start(void) {
    /* Disable interrupts - no IDT set up */
    __asm__("cli");

    /* Mask all PIC interrupts */
    outb(0x21, 0xFF);
    outb(0xA1, 0xFF);

    /* Explicitly initialize globals */
    row = 0; col = 0; color = 0x07;
    kernel_main();
    while (1) { __asm__("hlt"); }
}

static void putchar(char c) {
    serial_putchar(c);
    if (c == '\n') { col = 0; row++; return; }
    if (row >= VGA_HEIGHT) {
        for (int y = 0; y < VGA_HEIGHT-1; y++)
            for (int x = 0; x < VGA_WIDTH; x++)
                VGA_ADDR[y*VGA_WIDTH+x] = VGA_ADDR[(y+1)*VGA_WIDTH+x];
        for (int x = 0; x < VGA_WIDTH; x++)
            VGA_ADDR[(VGA_HEIGHT-1)*VGA_WIDTH+x] = (color<<8)|' ';
        row = VGA_HEIGHT-1;
    }
    VGA_ADDR[row*VGA_WIDTH+col] = (color<<8)|(unsigned char)c;
    if (++col >= VGA_WIDTH) { col = 0; row++; }
}

static void prints(const char *s) { while (*s) putchar(*s++); }

static void print_dec(int val) {
    char buf[12]; int i = 0;
    if (val < 0) { putchar('-'); val = -val; }
    if (val == 0) { putchar('0'); return; }
    while (val > 0) { buf[i++] = '0' + (val % 10); val /= 10; }
    while (i > 0) putchar(buf[--i]);
}

static void clear(void) {
    for (int y = 0; y < VGA_HEIGHT; y++)
        for (int x = 0; x < VGA_WIDTH; x++)
            VGA_ADDR[y*VGA_WIDTH+x] = (0x07<<8)|' ';
    row = 0; col = 0;
}

/* ======================= KEYBOARD ======================= */
static uint8_t inb(uint16_t port) {
    uint8_t ret;
    __asm__ volatile ("inb %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
}

static void outb(uint16_t port, uint8_t val) {
    __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

/* Serial debug output */
static void serial_putchar(char c) {
    while (!(inb(0x3F8+5) & 0x20));
    outb(0x3F8, (uint8_t)c);
}

static const uint8_t kbdmap[] = {
    0,27,'1','2','3','4','5','6','7','8','9','0','-','=',8,9,
    'q','w','e','r','t','y','u','i','o','p','[',']',10,0,
    'a','s','d','f','g','h','j','k','l',';',39,'`',0,92,
    'z','x','c','v','b','n','m',',','.','/',0,'*',0,' ',0
};

static char getkey(void) {
    while (1) {
        while (!(inb(0x64) & 1));
        uint8_t sc = inb(0x60);
        if (sc < 0x80) {
            if (sc < sizeof(kbdmap)) return kbdmap[sc];
        }
    }
}

static void readline(char *buf, int max) {
    int i = 0; char c;
    while (1) {
        c = getkey();
        if (c == '\n') { buf[i] = 0; putchar('\n'); return; }
        if (c == '\b' && i > 0) { i--; }
        else if (c >= ' ' && i < max-1) { buf[i++] = c; putchar(c); }
    }
}

/* ======================= FORMULA DATA ======================= */
/* Import all formula data from the kernel formulas.h */
/* But that file is huge. Let me include a small subset for the bootable kernel */

typedef struct {
    int id;
    const char *name;
    const char *formula;
    const char *desc;
    const char *params[6];
    const char *unit;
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

/* Compact formula data for bootable kernel */
static Formula phys_formulas[] = {
    {1,"Newton's 2nd Law","F=ma","Force=mass*acceleration",{"F (N)","m (kg)","a (m/s²)"},"N"},
    {2,"Kinetic Energy","K=½mv²","Energy of motion",{"m (kg)","v (m/s)"},"J"},
    {3,"E=mc²","E=mc²","Mass-energy equivalence",{"m (kg)"},"J"},
    {4,"Ohm's Law","V=IR","Voltage=current*resistance",{"I (A)","R (Ω)"},"V"},
    {5,"Ideal Gas Law","PV=nRT","Pressure*volume=moles*R*temp",{"n (mol)","T (K)","V (m³)"},"J"},
    {6,"Gravity","F=Gm₁m₂/r²","Newton's law",{"m₁ (kg)","m₂ (kg)","r (m)"},"N"},
    {7,"Pendulum","T=2π√(L/g)","Period of pendulum",{"L (m)"},"s"},
    {8,"Escape Velocity","v=√(2GM/R)","Escape speed",{"M (kg)","R (m)"},"m/s"},
    {9,"Planck Energy","E=hf","Photon energy",{"f (Hz)"},"J"},
    {10,"Uncertainty","ΔxΔp≥ħ/2","Heisenberg principle",{"Δp (kg·m/s)"},"m"},
};
static int phys_count = sizeof(phys_formulas) / sizeof(phys_formulas[0]);

static Physicist phys_people[] = {
    {1,"Isaac Newton","1643","1727","English","Physics","Universal gravitation and 3 laws of motion",
     "\"If I have seen further, it is by standing on the shoulders of giants.\"","Founded classical mechanics."},
    {2,"Albert Einstein","1879","1955","German-American","Theoretical Physics","Theory of relativity, E=mc²",
     "\"Imagination is more important than knowledge.\"","Revolutionized space, time, and gravity."},
    {3,"Niels Bohr","1885","1962","Danish","Quantum Physics","Bohr model of the atom",
     "\"An expert is a person who has made all the mistakes that can be made in a very narrow field.\"","Pioneered quantum theory."},
    {4,"Marie Curie","1867","1934","Polish-French","Radioactivity","Discovered radium and polonium",
     "\"Nothing in life is to be feared, it is only to be understood.\"","First woman to win Nobel Prize."},
    {5,"Stephen Hawking","1942","2018","British","Cosmology","Hawking radiation, black holes",
     "\"The greatest enemy of knowledge is not ignorance, it is the illusion of knowledge.\"","Unified QM and GR for black holes."},
};
static int phys_people_count = sizeof(phys_people) / sizeof(phys_people[0]);

/* ======================= MAIN ======================= */
void kernel_main(void) {
    clear();
    prints("Physical OS v2.0 - Bootable Kernel\n");
    prints("================================\n\n");

    char buf[128];
    int running = 1;
    while (running) {
        prints("\n> ");
        readline(buf, 128);

        /* Command handling */
        if (buf[0] == '0') { running = 0; break; }

        if (buf[0] == 'h' || buf[0] == '?') {
            prints("Commands:\n");
            prints("  1-10  Show formula detail\n");
            prints("  f     List all formulas\n");
            prints("  p     List physicists\n");
            prints("  c     Clear screen\n");
            prints("  h/?   This help\n");
            prints("  0     Halt\n");
            continue;
        }

        if (buf[0] == 'f') {
            for (int i = 0; i < phys_count; i++) {
                print_dec(i+1); prints(". ");
                prints(phys_formulas[i].name); prints(": ");
                prints(phys_formulas[i].formula); prints("\n");
            }
            continue;
        }

        if (buf[0] == 'p') {
            for (int i = 0; i < phys_people_count; i++) {
                print_dec(i+1); prints(". ");
                prints(phys_people[i].name); prints(" (");
                prints(phys_people[i].born); prints("-");
                prints(phys_people[i].died); prints(")\n");
                prints("   "); prints(phys_people[i].achievement); prints("\n");
            }
            continue;
        }

        if (buf[0] == 'c') { clear(); continue; }

        /* Number input - show formula detail */
        if (buf[0] >= '1' && buf[0] <= '9') {
            int idx = buf[0] - '1';
            if (idx < phys_count) {
                prints("\n"); prints(phys_formulas[idx].name); prints("\n");
                prints("Eq: "); prints(phys_formulas[idx].formula); prints("\n");
                prints(phys_formulas[idx].desc); prints("\n");
                prints("Unit: "); prints(phys_formulas[idx].unit); prints("\n");
            }
            continue;
        }

        prints("Unknown. Type h for help.\n");
    }

    prints("\nSystem halted.\n");
    while (1) { __asm__("hlt"); }
}
