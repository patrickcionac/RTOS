/*
 * Semihosting support for QEMU
 * Allows printf-like output directly to QEMU console
 */

#include <stdint.h>
#include <string.h>

/* Semihosting syscall numbers */
#define SYS_WRITEC 0x03  /* Write single character */
#define SYS_WRITE0 0x04  /* Write null-terminated string */

/* ARM semihosting call 
 * Uses BKPT instruction for Cortex-M (Thumb mode)
 */
static inline int semihosting_call(int reason, void* arg) {
    register int r0 __asm("r0") = reason;
    register void* r1 __asm("r1") = arg;
    
    __asm volatile (
        "bkpt #0xAB"
        : "+r" (r0)
        : "r" (r1)
        : "memory"
    );
    
    return r0;
}

/* Write single character via semihosting */
void semihosting_putc(char c) {
    semihosting_call(SYS_WRITEC, &c);
}

/* Write null-terminated string via semihosting */
void semihosting_puts(const char *s) {
    semihosting_call(SYS_WRITE0, (void*)s);
}
