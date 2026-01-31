#include "kernel.h"
#include "scheduler.h"
#include "rtos_config.h"
#include <stddef.h>

volatile uint64_t g_tick_count = 0;

/* Soft Timer Structure */
typedef struct {
    uint32_t period_ms;
    uint32_t next_fire_time;
    rtos_timer_callback_t callback;
    uint8_t active;
} rtos_timer_t;

static rtos_timer_t timers[RTOS_MAX_TIMERS];
static uint8_t timer_count = 0;

uint64_t rtos_now(void) {
    return g_tick_count;
}

void rtos_timer_start(uint32_t period_ms, rtos_timer_callback_t callback) {
    if (timer_count >= RTOS_MAX_TIMERS) return;
    
    rtos_timer_t *timer = &timers[timer_count++];
    timer->period_ms = period_ms;
    timer->next_fire_time = g_tick_count + period_ms;
    timer->callback = callback;
    timer->active = 1;
}

void rtos_process_timers(void) {
    for (int i = 0; i < timer_count; i++) {
        if (timers[i].active && g_tick_count >= timers[i].next_fire_time) {
            timers[i].callback();
            timers[i].next_fire_time = g_tick_count + timers[i].period_ms;
        }
    }
}

void rtos_check_delays(void) {
    g_tick_count++;
    
    for (int i = 0; i < task_count; i++) {
        if (tasks[i].state == TASK_BLOCKED && tasks[i].delay_ticks > 0) {
            tasks[i].delay_ticks--;
            
            /* Trezește task-ul când timeout-ul expiră 
             * IMPORTANT: Nu modificăm waiting_obj aici!
             * Task-ul va fi trezit și va verifica din nou în loop-ul din mutex/semaphore
             */
            if (tasks[i].delay_ticks == 0) {
                tasks[i].state = TASK_READY;
                /* NU ștergem waiting_obj - task-ul va verifica în loop */
                rtos_add_to_ready(&tasks[i]);
            }
        }
    }
}
