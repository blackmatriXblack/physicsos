#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* This tool creates a raw bootable disk image */
/* Bootsector loads kernel.bin from start of disk */

int main(void) {
    FILE *f = fopen("physicalos.img", "wb");
    if (!f) { perror("fopen"); return 1; }

    unsigned char boot[512] = {0};
    int offset = 0;

    /* === Bootloader in x86 machine code === */
    /* We'll write the bootsector byte by byte */
    
    /* Real mode setup - clear segment registers */
    boot[offset++] = 0x31; boot[offset++] = 0xC0; /* xor ax,ax */
    boot[offset++] = 0x8E; boot[offset++] = 0xD8; /* mov ds,ax */
    boot[offset++] = 0x8E; boot[offset++] = 0xC0; /* mov es,ax */
    boot[offset++] = 0x8E; boot[offset++] = 0xD0; /* mov ss,ax */
    boot[offset++] = 0xBC; boot[offset++] = 0x00; boot[offset++] = 0x7C; /* mov sp,0x7c00 */

    /* Load kernel - int 0x13 ah=0x02, al=sectors, ch=cyl, cl=sector, dh=head, dl=drive */
    /* Load 64 sectors (32KB) from sector 2 to 0x1000:0x0000 */
    boot[offset++] = 0xB4; boot[offset++] = 0x02; /* mov ah,2 */
    boot[offset++] = 0xB0; boot[offset++] = 0x40; /* mov al,64 */
    boot[offset++] = 0xB5; boot[offset++] = 0x00; /* mov ch,0 */
    boot[offset++] = 0xB1; boot[offset++] = 0x02; /* mov cl,2 */
    boot[offset++] = 0xB6; boot[offset++] = 0x00; /* mov dh,0 */
    boot[offset++] = 0x88; boot[offset++] = 0x16; 
    boot[offset++] = 0x7B; boot[offset++] = 0x7C; /* mov dl,[0x7c7b] (drive number) */
    boot[offset++] = 0xB8; boot[offset++] = 0x00; boot[offset++] = 0x10; /* mov ax,0x1000 */
    boot[offset++] = 0x8E; boot[offset++] = 0xC0; /* mov es,ax */
    boot[offset++] = 0x31; boot[offset++] = 0xDB; /* xor bx,bx */
    boot[offset++] = 0xCD; boot[offset++] = 0x13; /* int 0x13 */
    boot[offset++] = 0x72; boot[offset++] = 0x0A; /* jc error */

    /* Print 'K' to show kernel loaded */
    boot[offset++] = 0xB0; boot[offset++] = 0x4B; /* mov al,'K' */
    boot[offset++] = 0xB4; boot[offset++] = 0x0E; /* mov ah,0x0e */
    boot[offset++] = 0xCD; boot[offset++] = 0x10; /* int 0x10 */

    /* Switch to protected mode */
    boot[offset++] = 0x0F; boot[offset++] = 0x01; boot[offset++] = 0x16; 
    /* GDT descriptor address - we'll patch later */
    int gdt_desc_off = offset;
    boot[offset++] = 0x00; boot[offset++] = 0x00; /* LGDT descriptor */
    boot[offset++] = 0x00; boot[offset++] = 0x00;

    /* Set PE bit in CR0 */
    boot[offset++] = 0x0F; boot[offset++] = 0x20; boot[offset++] = 0xC0; /* mov eax,cr0 */
    boot[offset++] = 0x66; boot[offset++] = 0x83; boot[offset++] = 0xC8; boot[offset++] = 0x01; /* or eax,1 */
    boot[offset++] = 0x0F; boot[offset++] = 0x22; boot[offset++] = 0xC0; /* mov cr0,eax */

    /* Far jump to 32-bit code */
    boot[offset++] = 0xEA; 
    boot[offset++] = 0x00; boot[offset++] = 0x00; /* offset */
    boot[offset++] = 0x10; boot[offset++] = 0x00; /* segment 0x08 */
    boot[offset++] = 0x08; boot[offset++] = 0x00;

    /* GDT and other data after the jump */
    int data_off = offset;

    /* Store drive number */
    boot[0x7b] = 0x80; /* default drive 0x80 */

    /* Error: print 'E' and halt */
    int err_off = offset;
    boot[offset++] = 0xB0; boot[offset++] = 0x45; /* mov al,'E' */
    boot[offset++] = 0xB4; boot[offset++] = 0x0E; /* mov ah,0x0e */
    boot[offset++] = 0xCD; boot[offset++] = 0x10; /* int 0x10 */
    boot[offset++] = 0xF4; /* hlt */

    /* Build GDT here - after 16-bit code, before padding */
    /* Align to make addresses easier */
    offset = 0x100; /* Put GDT at offset 0x100 within sector */
    
    /* Null descriptor (8 bytes) */
    boot[offset++] = 0x00; boot[offset++] = 0x00; 
    boot[offset++] = 0x00; boot[offset++] = 0x00;
    boot[offset++] = 0x00; boot[offset++] = 0x00;
    boot[offset++] = 0x00; boot[offset++] = 0x00;
    
    /* Code descriptor: base=0, limit=4GB, DPL=0, 32-bit, code */
    /* Format: limit[15:0], base[15:0], base[23:16], access, flags|limit[19:16], base[31:24] */
    boot[offset++] = 0xFF; boot[offset++] = 0xFF; /* limit 0xFFFFF */
    boot[offset++] = 0x00; boot[offset++] = 0x00; boot[offset++] = 0x00; /* base=0 */
    boot[offset++] = 0x9A; /* present, DPL0, code, non-conforming, readable */
    boot[offset++] = 0xCF; /* granularity=4KB, 32-bit, limit high = 0xF */
    boot[offset++] = 0x00; /* base high */
    
    /* Data descriptor */
    boot[offset++] = 0xFF; boot[offset++] = 0xFF;
    boot[offset++] = 0x00; boot[offset++] = 0x00; boot[offset++] = 0x00;
    boot[offset++] = 0x92; /* present, DPL0, data, writable */
    boot[offset++] = 0xCF; boot[offset++] = 0x00;

    int gdt_end = offset;
    int gdt_base = 0x7C00 + 0x100; /* GDT is at offset 0x100 in this sector, loaded at 0x7C00+0x100 */
    
    /* Create GDT descriptor */
    int gdt_desc_offset = 0x1E0; /* Store it near end of sector */
    boot[gdt_desc_offset] = (gdt_end - (0x100) - 1) & 0xFF;      /* limit low */
    boot[gdt_desc_offset+1] = ((gdt_end - (0x100) - 1) >> 8) & 0xFF; /* limit high */
    boot[gdt_desc_offset+2] = gdt_base & 0xFF;                        /* base low */
    boot[gdt_desc_offset+3] = (gdt_base >> 8) & 0xFF;
    boot[gdt_desc_offset+4] = (gdt_base >> 16) & 0xFF;
    boot[gdt_desc_offset+5] = (gdt_base >> 24) & 0xFF;

    /* Patch the LGDT instruction to point to our GDT descriptor */
    boot[gdt_desc_off] = (gdt_desc_offset) & 0xFF;
    boot[gdt_desc_off+1] = 0x7C; /* 0x7C00 + offset */

    /* Set boot signature */
    boot[510] = 0x55;
    boot[511] = 0xAA;

    /* Write boot sector */
    fwrite(boot, 1, 512, f);

    /* Create padding to make sure we have enough space */
    /* Now we need a stage2/kernel at sector 2+ */
    /* For now, write a simple kernel that initializes VGA and shows a message */
    unsigned char kernel_data[32768] = {0};
    int koff = 0;

    /* 32-bit protected mode kernel entry point (at 0x10000) */
    /* Clear screen, set up VGA, print message */
    
    /* mov dword [0xB8000], 0x07200720 - clear first row */
    kernel_data[koff++] = 0xC7; kernel_data[koff++] = 0x05;
    kernel_data[koff++] = 0x00; kernel_data[koff++] = 0x80; kernel_data[koff++] = 0x0B; kernel_data[koff++] = 0x00;
    kernel_data[koff++] = 0x20; kernel_data[koff++] = 0x07; kernel_data[koff++] = 0x20; kernel_data[koff++] = 0x07;

    /* Print "Physical OS" at top of screen */
    const char *msg = "Physical OS v2.0 - Bootable Kernel";
    int pos = 0;
    kernel_data[koff++] = 0xBE; /* mov esi, offset msg */
    kernel_data[koff++] = 0x00; kernel_data[koff++] = 0x00 + 0x80; /* at kernel + 0x8000 */
    kernel_data[koff++] = 0x01; kernel_data[koff++] = 0x00;
    koff += 20; /* reserve space for more code */
    
    /* Actually, let's simplify - just write a string directly to VGA */
    koff = 0;
    for (int i = 0; msg[i]; i++) {
        kernel_data[koff++] = msg[i];
        kernel_data[koff++] = 0x07; /* light gray on black */
    }

    /* HLT at end */
    kernel_data[510] = 0xF4; /* hlt */
    kernel_data[511] = 0xEB; kernel_data[512] = 0xFD; /* jmp $ */

    /* Write kernel data (64 sectors starting from sector 2) */
    fwrite(kernel_data, 1, 32768, f);

    fclose(f);
    printf("Created physicalos.img (%lld bytes)\n", (long long)512 + 32768);
    return 0;
}
