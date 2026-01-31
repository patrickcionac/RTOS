#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <stdint.h>
#include "rtos_config.h"

typedef enum {
    TASK_READY,
    TASK_RUNNING,
    TASK_BLOCKED
} task_state_t;

typedef struct rtos_tcb {
    volatile uint32_t *sp;           /* Stack Pointer */
    uint8_t priority;                /* Priority (0 = lowest, 3 = highest) */
    uint8_t original_priority;       /* Original priority (for Priority Inheritance) */
    task_state_t state;
    uint32_t delay_ticks;            /* Delay counter */
    uint32_t next_wakeup_time;       /* Next wakeup time for periodic tasks */
    void *waiting_obj;               /* Object being waited on (mutex, queue, etc.) */
    struct rtos_tcb *next;           /* Next TCB in ready queue */
} rtos_tcb_t;

extern rtos_tcb_t *current_task;
extern rtos_tcb_t *next_task;
extern rtos_tcb_t *ready_queues[RTOS_MAX_PRIORITIES];
extern uint32_t ready_prio_bitmap;

/* Global task array for iteration */
extern rtos_tcb_t tasks[RTOS_MAX_TASKS];
extern uint8_t task_count;

void rtos_schedule(void);
void rtos_add_to_ready(rtos_tcb_t *tcb);
void rtos_remove_from_ready(rtos_tcb_t *tcb);
void rtos_yield(void);

#endif /* SCHEDULER_H */
