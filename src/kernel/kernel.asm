; 64-bit ELF kernel with Limine boot protocol
bits 64
section .text
global _start
extern kmain

_start:
    cli
    mov rsp, stack_top

    ; Early serial output
    mov rsi, early_serial_message
    call puts_serial

    call kmain
    hlt

puts_serial:
    ; rsi: pointer to string
    ; dx: port number (0x3F8 for COM1)
    mov dx, 0x3F8
    .loop:
        lodsb
        test al, al
        jz .done
        call outb_serial
        jmp .loop
    .done:
        ret

outb_serial:
    ; al: byte to send
    ; dx: port number
    out dx, al
    ret

section .data
early_serial_message:
    db 'Limine bootloader', 0x0D, 0x0A, 0

section .bss
    align 4096
    stack_bottom:
        resb 4096
    stack_top:

; Limine request sections (markers for the bootloader)
section .limine_requests_start
section .limine_requests
section .limine_requests_end
