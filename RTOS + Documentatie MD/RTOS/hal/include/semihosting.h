#ifndef SEMIHOSTING_H
#define SEMIHOSTING_H

/* Semihosting output functions for QEMU */
void semihosting_putc(char c);
void semihosting_puts(const char *s);

#endif /* SEMIHOSTING_H */
