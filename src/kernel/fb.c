#include <stdint.h>
#include <stddef.h>
#include <limine.h>

struct limine_framebuffer_request fb_request = LIMINE_FRAMEBUFFER_REQUEST;

static uint32_t *fb_addr = NULL;
static uint64_t fb_width = 0, fb_height = 0, fb_pitch = 0;

static uint32_t cursor_x = 0, cursor_y = 0;
static const uint32_t FG = 0xFFFFFFFF, BG = 0xFF000000;
static const uint8_t FONT_W = 8, FONT_H = 16;

/* 8x16 font: 256 chars × 16 rows = 4096 bytes. Defined in font8x16.S */
extern const uint8_t font8x16[4096];

void fb_init(void) {
    if (!fb_request.response || fb_request.response->framebuffer_count == 0) return;
    struct limine_framebuffer *fb = fb_request.response->framebuffers[0];
    fb_addr = fb->address;
    fb_width = fb->width;
    fb_height = fb->height;
    fb_pitch = fb->pitch / 4;  /* pixels per row */
}

static void fb_draw_glyph(uint32_t x, uint32_t y, uint8_t c) {
    if (!fb_addr) return;
    const uint8_t *glyph = &font8x16[c * FONT_H];
    for (uint32_t row = 0; row < FONT_H; row++) {
        uint8_t bits = glyph[row];
        uint32_t *line = fb_addr + (y + row) * fb_pitch + x;
        for (uint32_t col = 0; col < FONT_W; col++) {
            line[col] = (bits & (0x80 >> col)) ? FG : BG;
        }
    }
}

static void fb_scroll(void) {
    if (!fb_addr) return;
    uint64_t line_bytes = fb_pitch * 4;
    uint64_t total = (fb_height - FONT_H) * fb_pitch;
    __builtin_memmove(fb_addr, fb_addr + FONT_H * fb_pitch, total * 4);
    for (uint64_t i = total; i < fb_height * fb_pitch; i++) fb_addr[i] = BG;
    cursor_y -= FONT_H;
}

void fb_putc(char c) {
    if (!fb_addr) return;
    if (c == '\n') { cursor_x = 0; cursor_y += FONT_H; }
    else if (c == '\r') { cursor_x = 0; }
    else if (c == '\t') { cursor_x = (cursor_x + 8 * FONT_W) & ~(8 * FONT_W - 1); }
    else { fb_draw_glyph(cursor_x, cursor_y, c); cursor_x += FONT_W; }

    if (cursor_x + FONT_W > fb_width) { cursor_x = 0; cursor_y += FONT_H; }
    if (cursor_y + FONT_H > fb_height) fb_scroll();
}

void fb_puts(const char *s) { while (*s) fb_putc(*s++); }