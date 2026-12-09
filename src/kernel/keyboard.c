#include <stdint.h>
#include <stddef.h>

#define KBD_DATA_PORT  0x60
#define KBD_STATUS_PORT 0x64

static inline uint8_t inb(uint16_t port) {
    uint8_t ret; __asm__ volatile ("inb %1, %0" : "=a"(ret) : "Nd"(port)); return ret;
}
static inline void outb(uint16_t port, uint8_t val) {
    __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

#define IRQ1  0x21
static void (*irq1_handler)(uint8_t scancode) = NULL;

void keyboard_set_handler(void (*fn)(uint8_t)) { irq1_handler = fn; }

/* Call from your IDT/IRQ1 handler */
void keyboard_irq(void) {
    uint8_t status = inb(KBD_STATUS_PORT);
    if (!(status & 1)) return;           /* no data */
    uint8_t sc = inb(KBD_DATA_PORT);
    if (irq1_handler) irq1_handler(sc);
}

/* --- Scancode Set 1 (XT) --- */
/* Only a subset shown; extend to 0x80+ for key-up, E0 prefixes, etc. */
static const char scancode_ascii[128] = {
    0, 27, '1','2','3','4','5','6','7','8','9','0','-','=', '\b',
    '\t', 'q','w','e','r','t','y','u','i','o','p','[',']','\n',
    0, 'a','s','d','f','g','h','j','k','l',';','\'','`',
    0, '\\','z','x','c','v','b','n','m',',','.','/', 0,
    '*', 0, ' ', 0, 0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0, '7','8','9','-','4','5','6','+','1','2','3','0','.'
};

/* Shifted variants (same indices) */
static const char scancode_shift[128] = {
    0, 27, '!','@','#','$','%','^','&','*','(',')','_','+', '\b',
    '\t', 'Q','W','E','R','T','Y','U','I','O','P','{','}','\n',
    0, 'A','S','D','F','G','H','J','K','L',':','"','~',
    0, '|','Z','X','C','V','B','N','M','<','>','?', 0,
    '*', 0, ' ', 0, 0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0, '7','8','9','-','4','5','6','+','1','2','3','0','.'
};

static uint8_t shift_pressed = 0;

static void default_handler(uint8_t sc) {
    if (sc & 0x80) {                    /* key release */
        if ((sc & 0x7F) == 0x2A || (sc & 0x7F) == 0x36) shift_pressed = 0;
        return;
    }
    if (sc == 0x2A || sc == 0x36) { shift_pressed = 1; return; }  /* L/R Shift */

    char c = shift_pressed ? scancode_shift[sc] : scancode_ascii[sc];
    if (c) {
        /* Push to your input buffer / ring buffer here */
        // kbd_buffer_push(c);
    }
}

void keyboard_init(void) {
    /* Flush buffer */
    while (inb(KBD_STATUS_PORT) & 1) inb(KBD_DATA_PORT);
    keyboard_set_handler(default_handler);
    /* Enable IRQ1 in PIC (your PIC init must unmask it) */
}