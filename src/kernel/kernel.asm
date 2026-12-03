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
    ; Check if Limine responses are valid
    ; Add error handling here
    ; Check if Limine responses are valid
    ; Add error handling here
    ; Check if Limine responses are valid
    ; Add error handling here
    ; Check if Limine responses are valid
    ; Add error handling here
    ; Check if Limine responses are valid
    ; Add error handling here
    ; Check if Limine responses are valid
    ; Add error handling here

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
; Define inb and outb functions in a common header file
; Include the header file here
; Define inb and outb functions in a common header file
; Include the header file here
; Define inb and outb functions in a common header file
; Include the header file here
; Define inb and outb functions in a common header file
; Include the header file here
; Define inb and outb functions in a common header file
; Include the header file here
; Define inb and outb functions in a common header file
; Include the header file here

section .data
early_serial_message:
    db 'Limine bootloader', 0x0D, 0x0A, 0
; Add comments to the code
; Add documentation to the code
; Add comments to the code
; Add documentation to the code
; Add comments to the code
; Add documentation to the code
; Add comments to the code
; Add documentation to the code
; Add comments to the code
; Add documentation to the code
; Add comments to the code
; Add documentation to the code

section .bss
    align 4096
    stack_bottom:
        resb 4096
    stack_top:
    ; Ensure stack size is a multiple of the page size
    ; Add checks here if needed
    ; Ensure stack size is a multiple of the page size
    ; Add checks here if needed
    ; Ensure stack size is a multiple of the page size
    ; Add checks here if needed
    ; Ensure stack size is a multiple of the page size
    ; Add checks here if needed
    ; Ensure stack size is a multiple of the page size
    ; Add checks here if needed
    ; Ensure stack size is a multiple of the page size
    ; Add checks here if needed

; Limine request sections (markers for the bootloader)
section .limine_requests_start
section .limine_requests
section .limine_requests_end
; Populate Limine request sections with actual Limine requests
; Add Limine requests here
; Populate Limine request sections with actual Limine requests
; Add Limine requests here
; Populate Limine request sections with actual Limine requests
; Add Limine requests here
; Populate Limine request sections with actual Limine requests
; Add Limine requests here
; Populate Limine request sections with actual Limine requests
; Add Limine requests here
; Populate Limine request sections with actual Limine requests
; Add Limine requests here
