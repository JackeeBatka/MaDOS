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

void putchar_serial(char c, uint8_t color) {
    while ((inb(0x3F8 + 5) & 0x20) == 0);
    outb(0x3F8, 0x1B); // ESC
    outb(0x3F8, '[');
    outb(0x3F8, '3');
    outb(0x3F8, color + '0');
    outb(0x3F8, 'm');
    outb(0x3F8, c);
    outb(0x3F8, 0x1B); // ESC
    outb(0x3F8, '[');
    outb(0x3F8, '0');
    outb(0x3F8, 'm'); // Reset to default color
}

void puts_serial(const char *s, uint8_t color) {
    while (*s) putchar_serial(*s++, color);
}

void terminal_callback (struct limine_terminal *terminal, uint64_t number, uint64_t arg0, uint64_t arg1, uint64_t arg2){
    (void)terminal; (void)number; (void)arg0; (void)arg1; (void)arg2;
    //handle callback
}

/* Limine base revision request */
LIMINE_BASE_REVISION(0);

/* Limine framebuffer request */
__attribute__((section(".limine_requests"), used))
struct limine_framebuffer_request limine_framebuffer_request = {
    .id = LIMINE_FRAMEBUFFER_REQUEST,
    .revision = 0,
    .response = NULL
};

/* Limine terminal request */
__attribute__((section(".limine_requests"), used))
struct limine_terminal_request limine_terminal_request = {
    .id = LIMINE_TERMINAL_REQUEST,
    .revision = 0,
    .response = NULL,
    .callback = terminal_callback
};



/* Limine request delimiters */
LIMINE_REQUESTS_START_MARKER;
LIMINE_REQUESTS_END_MARKER;

void kmain(void) {
    puts_serial("kmain start\n", 37);

    puts_serial("Hello from kmain!\n", 37); // White

    /* Check if framebuffer is available */
    if (limine_framebuffer_request.response != NULL &&
        limine_framebuffer_request.response->framebuffer_count > 0) {
        puts_serial("Framebuffer available!\n", 37); // White
    } else {
        puts_serial("Framebuffer not available!\n", 31); // Red
    }

    /* Check if terminal is available */
    if (limine_terminal_request.response != NULL &&
        limine_terminal_request.response->terminal_count > 0) {
        puts_serial("Terminal available!\n", 37); // White

        /* Use terminal write function if available */
        struct limine_terminal *term = limine_terminal_request.response->terminals[0];
        if (term != NULL && limine_terminal_request.response->write != NULL) {
            limine_terminal_request.response->write(term, "Hello from terminal!\n", 37); // White
        } else {
            puts_serial("Terminal write function not available!\n", 33); // Yellow
        }
    } else {
        puts_serial("Terminal not available!\n", 31);
    }

    while (1) __asm__("hlt");
}
