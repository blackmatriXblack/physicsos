SECTIONS {
    . = 0x10000;
    .text : { *(.text) }
    .data : { *(.data) }
    .rdata : { *(.rdata) *(.rdata$zzz) }
    _bss_start = .;
    .bss : { *(.bss) }
    _bss_end = .;
}
