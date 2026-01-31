#include "hal.h"
#include "semihosting.h"
#include <stdint.h>

/* Use semihosting for QEMU (UART2 doesn't work well on netduinoplus2) */
#define USE_SEMIHOSTING 1

/* UART2 pentru STM32F4 (PA2=TX, PA3=RX) */
#define RCC_APB1ENR   (*(volatile uint32_t *)0x40023840)
#define RCC_AHB1ENR   (*(volatile uint32_t *)0x40023830)
#define GPIOA_MODER   (*(volatile uint32_t *)0x40020000)
#define GPIOA_AFRL    (*(volatile uint32_t *)0x40020020)
#define USART2_SR     (*(volatile uint32_t *)0x40004400)
#define USART2_DR     (*(volatile uint32_t *)0x40004404)
#define USART2_BRR    (*(volatile uint32_t *)0x40004408)
#define USART2_CR1    (*(volatile uint32_t *)0x4000440C)

#define USART_SR_TXE  (1 << 7)
#define USART_CR1_UE  (1 << 13)
#define USART_CR1_TE  (1 << 3)

void hal_uart_init(void) {
    /* Enable clocks */
    RCC_AHB1ENR |= (1 << 0);  /* GPIOA */
    RCC_APB1ENR |= (1 << 17); /* USART2 */
    
    /* Configure PA2 as AF7 (USART2_TX) */
    GPIOA_MODER |= (2 << 4);  /* Alternate function mode */
    GPIOA_AFRL |= (7 << 8);   /* AF7 for PA2 */
    
    /* Configure UART: 115200 baud @ 16MHz */
    USART2_BRR = 0x008B;      /* 16MHz / 115200 = 139 */
    USART2_CR1 = USART_CR1_UE | USART_CR1_TE;
}

void hal_uart_send_char(char c) {
#if USE_SEMIHOSTING
    /* Use semihosting for QEMU output */
    semihosting_putc(c);
#else
    /* Use real UART (for hardware) */
    while (!(USART2_SR & USART_SR_TXE));
    USART2_DR = (uint32_t)c;
#endif
}

void hal_uart_send_string(const char *str) {
#if USE_SEMIHOSTING
    /* Use semihosting for QEMU output */
    semihosting_puts(str);
#else
    /* Use real UART (for hardware) */
    while (*str) {
        hal_uart_send_char(*str++);
    }
#endif
}
