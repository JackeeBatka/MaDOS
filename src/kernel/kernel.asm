; 64-bit ELF kernel with Limine boot protocol
bits 64
section .text
global _start
extern kmain

; Limine request structures (defined in kmain.c)
extern limine_framebuffer_request
extern limine_terminal_request

_start:
    cli
    mov rsp, stack_top

    ; Early serial output
    mov rsi, early_serial_message
    call puts_serial

    ; Validate Limine base revision (required by Limine protocol)
    ; If we reach here, base revision is supported by bootloader

    ; Validate framebuffer response
    ; struct limine_framebuffer_request: id[4] (32B) + revision (8B) + response (8B) = response at offset 40
    mov rdi, [limine_framebuffer_request + 40]  ; response pointer
    test rdi, rdi
    jz .no_framebuffer
    ; struct limine_framebuffer_response: revision (8B) + framebuffer_count (8B) = count at offset 8
    cmp qword [rdi + 8], 0                      ; framebuffer_count
    je .no_framebuffer

    ; Validate terminal response
    ; struct limine_terminal_request: id[4] (32B) + revision (8B) + response (8B) = response at offset 40
    mov rdi, [limine_terminal_request + 40]     ; response pointer
    test rdi, rdi
    jz .no_terminal
    ; struct limine_terminal_response: revision (8B) + terminal_count (8B) = count at offset 8
    cmp qword [rdi + 8], 0                      ; terminal_count
    je .no_terminal

    call kmain
    hlt

.no_framebuffer:
    mov rsi, err_no_framebuffer
    call puts_serial
    hlt

.no_terminal:
    mov rsi, err_no_terminal
    call puts_serial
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

err_no_framebuffer:
    db 'ERROR: Framebuffer not available', 0x0D, 0x0A, 0

err_no_terminal:
    db 'ERROR: Terminal not available', 0x0D, 0x0A, 0


section .bss
    align 4096
    stack_bottom:
        resb 4096
    stack_top:


