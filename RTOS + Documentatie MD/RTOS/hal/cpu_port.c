#include "hal.h"
#include "rtos_config.h"
#include "kernel.h"

#define SYSTICK_CTRL  (*(volatile uint32_t *)0xE000E010)
#define SYSTICK_LOAD  (*(volatile uint32_t *)0xE000E014)
#define SYSTICK_VAL   (*(volatile uint32_t *)0xE000E018)

#define CTRL_ENABLE   (1 << 0)
#define CTRL_TICKINT  (1 << 1)
#define CTRL_CLKSRC   (1 << 2)

/* System Handler Priority Register 3 (Pentru PendSV si SysTick) */
#define SCB_SHPR3     (*(volatile uint32_t *)0xE000ED20)

/* Interrupt Control and State Register */
#define SCB_ICSR      (*(volatile uint32_t *)0xE000ED04)
#define ICSR_PENDSVSET (1 << 28)

extern void rtos_schedule(void);
extern void rtos_check_delays(void);
extern void rtos_process_timers(void);

void hal_systick_init(void) {
    /* Oprim Timer-ul */
    SYSTICK_CTRL = 0;
    SYSTICK_VAL  = 0;
    SYSTICK_LOAD = (CPU_CLOCK_HZ / RTOS_TICK_RATE_HZ) - 1;
    
    /* Setam prioritatea PendSV si SysTick la MINIM (0xFF) */
    SCB_SHPR3 |= (0xFFUL << 24); /* SysTick Priority (Bits 31:24) */
    SCB_SHPR3 |= (0xFFUL << 16); /* PendSV Priority (Bits 23:16) */

    /* Pornim Timer-ul */
    SYSTICK_CTRL = CTRL_ENABLE | CTRL_TICKINT | CTRL_CLKSRC;
}

/* Debug counter pentru SysTick */
volatile uint32_t systick_debug_count = 0;

void SysTick_Handler(void) {
    systick_debug_count++; /* Debug: count SysTick calls */
    
    rtos_check_delays();
    rtos_process_timers();
    rtos_schedule();
    
    /* Trigger PendSV pentru context switch */
    SCB_ICSR |= ICSR_PENDSVSET;
}
