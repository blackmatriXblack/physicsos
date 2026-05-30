__attribute__((section(".text"))) void _start(void) {
    /* Write directly to VGA memory */
    volatile unsigned short *vga = (unsigned short*)0xB8000;
    vga[0] = 0x0748; /* H */
    vga[1] = 0x0765; /* e */
    vga[2] = 0x076C; /* l */
    vga[3] = 0x076C; /* l */
    vga[4] = 0x076F; /* o */
    while(1) {} /* Halt */
}
