#include "drivers.h"
#include <stdint.h>

/* Adrese Hardware STM32F4 */
#define RCC_AHB1ENR   (*(volatile uint32_t *)0x40023830)
#define GPIOD_MODER   (*(volatile uint32_t *)0x40020C00)
#define GPIOD_ODR     (*(volatile uint32_t *)0x40020C14)

/* Initializare LED-uri (PD12=Green, PD13=Orange, PD14=Red, PD15=Blue) */
void leds_init(void) {
    /* Pornim Clock-ul pentru Portul D (Bit 3) */
    RCC_AHB1ENR |= (1 << 3);
    
    /* Setam pinii 12-15 ca Output (01) */
    GPIOD_MODER |= (1 << 24) | (1 << 26) | (1 << 28) | (1 << 30);
}

/* LED Verde (PD12) */
void led_green_on(void) {
    GPIOD_ODR |= (1 << 12);
}

void led_green_off(void) {
    GPIOD_ODR &= ~(1 << 12);
}

void led_green_toggle(void) {
    GPIOD_ODR ^= (1 << 12);
}

/* LED Portocaliu (PD13) */
void led_orange_on(void) {
    GPIOD_ODR |= (1 << 13);
}

void led_orange_off(void) {
    GPIOD_ODR &= ~(1 << 13);
}

void led_orange_toggle(void) {
    GPIOD_ODR ^= (1 << 13);
}

/* LED Rosu (PD14) */
void led_red_on(void) {
    GPIOD_ODR |= (1 << 14);
}

void led_red_off(void) {
    GPIOD_ODR &= ~(1 << 14);
}

void led_red_toggle(void) {
    GPIOD_ODR ^= (1 << 14);
}

/* LED Albastru (PD15) */
void led_blue_on(void) {
    GPIOD_ODR |= (1 << 15);
}

void led_blue_off(void) {
    GPIOD_ODR &= ~(1 << 15);
}

void led_blue_toggle(void) {
    GPIOD_ODR ^= (1 << 15);
}
