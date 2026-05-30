#ifndef PHYSICS_COMMON_H
#define PHYSICS_COMMON_H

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

/* Module function types */
typedef int (*menu_func_t)(void);
typedef void (*calc_func_t)(int);
typedef void (*info_func_t)(int);

/* Console colors */
#define C_RESET   7
#define C_RED     12
#define C_GREEN   10
#define C_YELLOW  14
#define C_BLUE    9
#define C_MAGENTA 13
#define C_CYAN    11
#define C_WHITE   15

void set_color(int color);
void clear_screen(void);

#endif
