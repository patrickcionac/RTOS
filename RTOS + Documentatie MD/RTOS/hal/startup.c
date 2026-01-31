#include <stdint.h>

/* Simboluri definite in linker script */
extern uint32_t _estack;
extern uint32_t _sidata;
extern uint32_t _sdata;
extern uint32_t _edata;
extern uint32_t _sbss;
extern uint32_t _ebss;

/* Prototip pentru main() */
extern int main(void);

/* Handlers din RTOS */
extern void PendSV_Handler(void);
extern void SysTick_Handler(void);

/* Default Handler pentru intreruperi neimplementate */
void Default_Handler(void) {
    while (1);
}

/* Reset Handler - Prima functie executata */
void Reset_Handler(void) {
    /* 1. Copiaza segmentul .data din Flash in RAM */
    uint32_t *pSrc = &_sidata;
    uint32_t *pDest = &_sdata;
    
    while (pDest < &_edata) {
        *pDest++ = *pSrc++;
    }

    /* 2. Initializeaza segmentul .bss cu 0 */
    pDest = &_sbss;
    while (pDest < &_ebss) {
        *pDest++ = 0;
    }

    /* 3. Apeleaza main() */
    main();

    while (1);
}

/* Tabela de Vectori (Vector Table) */
__attribute__((section(".isr_vector")))
const void (*VectorTable[])(void) = {
    (void (*)(void))&_estack,  /* 0: Initial Stack Pointer */
    Reset_Handler,             /* 1: Reset Handler */
    Default_Handler,           /* 2: NMI Handler */
    Default_Handler,           /* 3: Hard Fault Handler */
    Default_Handler,           /* 4: MemManage Handler */
    Default_Handler,           /* 5: BusFault Handler */
    Default_Handler,           /* 6: UsageFault Handler */
    0, 0, 0, 0,                /* 7-10: Reserved */
    Default_Handler,           /* 11: SVCall Handler */
    Default_Handler,           /* 12: Debug Monitor */
    0,                         /* 13: Reserved */
    PendSV_Handler,            /* 14: PendSV Handler (CONTEXT SWITCH) */
    SysTick_Handler            /* 15: SysTick Handler (TIMER TICK) */
};
