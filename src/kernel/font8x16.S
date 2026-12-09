; 8x16 font data - compiled as assembly for linker visibility
section .rodata
global font8x16
font8x16:
    incbin "kernel/font8x16.inc"