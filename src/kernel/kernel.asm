; 64-bit ELF kernel with Limine boot protocol
bits 64
section .text
global _start
extern kmain

_start:
    cli
    mov rsp, stack_top

    ; Early serial output
    mov al, 'L'
    out 0x3f8, al
    mov al, 'i'
    out 0x3f8, al
    mov al, 'm'
    out 0x3f8, al
    mov al, 'i'
    out 0x3f8, al
    mov al, 'n'
    out 0x3f8, al
    mov al, 'e'
    out 0x3f8, al
    mov al, 0x0D
    out 0x3f8, al
    mov al, 0x0A
    out 0x3f8, al

    call kmain
    hlt
    jmp $

section .bss
    align 16
    stack_bottom:
        resb 16384
    stack_top:

; Limine request sections (markers for the bootloader)
section .limine_requests_start
section .limine_requests_end
section .limine_requests