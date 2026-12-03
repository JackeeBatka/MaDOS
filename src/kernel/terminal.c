#include "terminal.h"
#include <limine.h>

extern struct limine_framebuffer_request limine_framebuffer_request;

volatile uint32_t *fb_addr = NULL;
uint64_t fb_pitch = 0;
uint64_t fb_width = 0;
uint64_t fb_height = 0;
uint64_t fb_bpp = 0;

static inline void outb(uint16_t port, uint8_t val) {
    __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

void debugcon_putchar(char c) {
    outb(0x402, c);
}

void debugcon_puts(const char *s) {
    while (*s) debugcon_putchar(*s++);
}

void serial_putchar(char c) {
    outb(0x3F8, c);
}

void serial_puts(const char *s) {
    while (*s) serial_putchar(*s++);
}

void terminal_init(void) {
    debugcon_puts("MaDOS: terminal_init via debugcon\n");
    serial_puts("MaDOS: terminal_init via serial\n");

    if (limine_framebuffer_request.response &&
        limine_framebuffer_request.response->framebuffer_count > 0) {
        struct limine_framebuffer *fb = limine_framebuffer_request.response->framebuffers[0];
        fb_addr = (volatile uint32_t *)fb->address;
        fb_pitch = fb->pitch;
        fb_width = fb->width;
        fb_height = fb->height;
        fb_bpp = fb->bpp;

        debugcon_puts("MaDOS: framebuffer found\n");
        debugcon_puts("MaDOS: fb_addr=");
    } else {
        debugcon_puts("MaDOS: no framebuffer\n");
    }
}

void terminal_putchar(char c) {
    debugcon_putchar(c);
    serial_putchar(c);
}

void terminal_puts(const char *s) {
    debugcon_puts(s);
    serial_puts(s);
}

void terminal_puthex(uint64_t val) {
    char buf[17];
    for (int i = 15; i >= 0; i--) {
        uint8_t nibble = val & 0xF;
        buf[i] = nibble < 10 ? '0' + nibble : 'A' + (nibble - 10);
        val >>= 4;
    }
    buf[16] = 0;
    terminal_puts(buf);
}#include "terminal.h"
#include <limine.h>

volatile uint32_t *fb_addr;
uint64_t fb_pitch, fb_width, fb_height, fb_bpp;

void terminal_init(void) {
    // Initialize terminal
}

void terminal_puts(const char *str) {
    // Print a string to the terminal
}

void terminal_puthex(uint64_t num) {
    // Print a hexadecimal number to the terminal
}
