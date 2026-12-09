#include <stdint.h>
#include <stddef.h>
#include <limine.h>

/* Serial port I/O */
static inline uint8_t inb(uint16_t port) {
    uint8_t ret;
    __asm__ volatile ("inb %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
}

static inline void outb(uint16_t port, uint8_t val) {
    __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

void putchar_serial(char c) {
    while ((inb(0x3F8 + 5) & 0x20) == 0);
    outb(0x3F8, c);
}

void puts_serial(const char *s) {
    while (*s) putchar_serial(*s++);
}

/* Limine base revision request (required) */
LIMINE_BASE_REVISION(0);

/* Limine framebuffer request */
__attribute__((section(".limine_requests")))
struct limine_framebuffer_request limine_framebuffer_request = LIMINE_FRAMEBUFFER_REQUEST;

/* Limine terminal request */
__attribute__((section(".limine_requests")))
struct limine_terminal_request limine_terminal_request = LIMINE_TERMINAL_REQUEST;

/* Limine request delimiters */
__attribute__((section(".limine_requests_start")))
LIMINE_REQUESTS_START_MARKER;

__attribute__((section(".limine_requests_end")))
LIMINE_REQUESTS_END_MARKER;

void kmain(void) {
    puts_serial("kmain start\n");

    puts_serial("Hello from kmain!\n");

    /* Check if framebuffer is available */
    if (limine_framebuffer_request.response != NULL &&
        limine_framebuffer_request.response->framebuffer_count > 0) {
        puts_serial("Framebuffer available!\n");
    } else {
        puts_serial("Framebuffer not available!\n");
    }

    /* Check if terminal is available */
    if (limine_terminal_request.response != NULL &&
        limine_terminal_request.response->terminal_count > 0) {
        puts_serial("Terminal available!\n");

        /* Use terminal write function if available */
        struct limine_terminal *term = limine_terminal_request.response->terminals[0];
        if (term != NULL && limine_terminal_request.response->write != NULL) {
            limine_terminal_request.response->write(term, "Hello from terminal!\n", 21);
        } else {
            puts_serial("Terminal write function not available!\n");
        }
    } else {
        puts_serial("Terminal not available!\n");
    }

    while (1) __asm__("hlt");
}
