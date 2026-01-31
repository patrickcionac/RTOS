#include "kernel.h"
#include "scheduler.h"
#include "hal.h"
#include <stddef.h>

extern void StartFirstTask(void);

rtos_tcb_t tasks[RTOS_MAX_TASKS];
uint8_t task_count = 0;

#define SCB_ICSR (*(volatile uint32_t *)0xE000ED04)
#define ICSR_PENDSVSET (1 << 28)

static uint32_t* rtos_init_stack(uint32_t *stack_top, rtos_task_t function) {
    stack_top--; *stack_top = 0x01000000;    /* xPSR */
    stack_top--; *stack_top = (uint32_t)function; /* PC */
    stack_top--; *stack_top = 0xFFFFFFFF;    /* LR */
    stack_top -= 5; /* R0-R3, R12 */
    stack_top -= 8; /* R4-R11 */
    return stack_top;
}

int8_t rtos_task_create(rtos_task_t function, uint8_t priority, uint32_t *stack_buffer) {
    if (task_count >= RTOS_MAX_TASKS) return -1;
    if (priority >= RTOS_MAX_PRIORITIES) return -2;

    rtos_tcb_t *tcb = &tasks[task_count++];
    uint32_t *stack_top = stack_buffer + RTOS_STACK_SIZE; 
    
    tcb->sp = rtos_init_stack(stack_top, function);
    tcb->priority = priority;
    tcb->original_priority = priority;
    tcb->state = TASK_READY;
    tcb->next = NULL;
    tcb->waiting_obj = NULL;
    tcb->delay_ticks = 0;
    tcb->next_wakeup_time = 0;

    rtos_add_to_ready(tcb);
    return 0;
}

void rtos_start(void) {
    /* Initializam SysTick */
    hal_systick_init();

    /* Selectam primul task */
    rtos_schedule(); 
    
    if (next_task != NULL) {
        current_task = next_task;
        /* Pornim primul task */
        StartFirstTask();
    }

    while(1);
}

void rtos_delay(uint32_t ms) {
    if (ms == 0) return;
    
    __asm volatile("cpsid i");
    
    current_task->delay_ticks = ms;
    current_task->state = TASK_BLOCKED;
    
    rtos_remove_from_ready(current_task);
    rtos_schedule();
    
    /* Trigger PendSV ÎNAINTE de a re-enable interrupts */
    SCB_ICSR |= ICSR_PENDSVSET;
    
    __asm volatile("cpsie i");
    
    /* FORȚĂM PendSV să se execute prin DSB/ISB */
    __asm volatile("dsb");
    __asm volatile("isb");
    
    /* PendSV ar trebui să fie executat ACUM */
    /* Dacă ajungem aici după context switch, task-ul a fost trezit */
}
