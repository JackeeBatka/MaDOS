#ifndef TERMINAL_H
#define TERMINAL_H

#include <stdint.h>
#include <stddef.h>

struct terminal {
    int dummy;
};

void terminal_init(void);
void terminal_putchar(char c);
void terminal_puts(const char *s);
void terminal_puthex(uint64_t val);

#endif#ifndef TERMINAL_H
#define TERMINAL_H

void terminal_init(void);
void terminal_puts(const char *str);
void terminal_puthex(uint64_t num);

#endif // TERMINAL_H
