ENTRY(_start)

SECTIONS
{
    . = 0x100000;  /* Physical address 1MB - compatible with Linux boot protocol */

    .text : ALIGN(4K) {
        *(.text .text.*)
    }

    .rodata : ALIGN(4K) {
        *(.rodata .rodata.*)
    }

    .data : ALIGN(4K) {
        *(.data .data.*)
    }

    .bss : ALIGN(4K) {
        *(.bss .bss.*)
        *(COMMON)
    }

    /* Limine request sekce */
    .limine_requests_start : {
        *(.limine_requests_start)
    }
    .limine_requests : {
        *(.limine_requests)
    }
    .limine_requests_end : {
        *(.limine_requests_end)
    }
}