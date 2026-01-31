#ifndef KERNEL_H
#define KERNEL_H

#include <stdint.h>
#include "rtos_config.h"
#include "scheduler.h"

typedef void (*rtos_task_t)(void);
typedef void (*rtos_timer_callback_t)(void);

/* Task Management */
int8_t rtos_task_create(rtos_task_t function, uint8_t priority, uint32_t *stack_buffer);
void rtos_start(void);
void rtos_delay(uint32_t ms);

/* Time Services */
uint64_t rtos_now(void);
void rtos_timer_start(uint32_t period_ms, rtos_timer_callback_t callback);

#endif /* KERNEL_H */
