#include <stdint.h>
#include <stddef.h>
#include <limine.h>
#include "terminal.h"
#include "terminal.c"

LIMINE_BASE_REVISION(0);

__attribute__((section(".limine_requests"), used))
struct limine_framebuffer_request limine_framebuffer_request = {
    .id = LIMINE_FRAMEBUFFER_REQUEST,
    .revision = 0,
    .response = NULL
};

__attribute__((section(".limine_requests"), used))
struct limine_terminal_request limine_terminal_request = {
    .id = LIMINE_TERMINAL_REQUEST,
    .revision = 0,
    .response = NULL,
    .callback = NULL
};

LIMINE_REQUESTS_START_MARKER;
LIMINE_REQUESTS_END_MARKER;

extern volatile uint32_t *fb_addr;
extern uint64_t fb_pitch, fb_width, fb_height, fb_bpp;

void kmain(void) {
    terminal_init();
    terminal_puts("MaDOS kernel starting...\n");
    terminal_puts("Hello from kmain!\n");

    if (fb_addr) {
        terminal_puts("Framebuffer: ");
        terminal_puthex((uint64_t)fb_addr);
        terminal_puts(" ");
        terminal_puthex(fb_width);
        terminal_puts("x");
        terminal_puthex(fb_height);
        terminal_puts(" bpp=");
        terminal_puthex(fb_bpp);
        terminal_puts("\n");
    }

    terminal_puts("Kernel initialized. Halted.\n");

    while (1) __asm__("hlt");
}
