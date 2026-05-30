#ifndef UNITCONV_H
#define UNITCONV_H

typedef struct {
    const char *category;
    const char *from_unit;
    const char *to_unit;
    double factor;
} UnitConv;

extern UnitConv unit_conversions[];
extern int unit_conv_count;

void unitconv_menu(void);
void unitconv_init(void);

#endif
