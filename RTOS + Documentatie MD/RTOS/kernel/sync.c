#include "sync.h"
#include "kernel.h"
#include "scheduler.h"
#include <stddef.h>

/* Mutex Implementation with Priority Inheritance */
void rtos_mutex_init(rtos_mutex_t *mutex) {
    mutex->locked = 0;
    mutex->owner = NULL;
}

void rtos_mutex_lock(rtos_mutex_t *mutex) {
    while (1) {
        __asm volatile("cpsid i");
        
        if (mutex->locked == 0) {
            /* Mutex liber -> Il luam noi */
            mutex->locked = 1;
            mutex->owner = current_task;
            __asm volatile("cpsie i");
            return;
        } else {
            /* Mutex ocupat -> Priority Inheritance 
             * CERINTA CRITICA PDF: Task Low detine mutex -> High cere mutex -> Low primeste prioritate High
             */
            rtos_tcb_t *owner = mutex->owner;
            if (owner != NULL && current_task->priority > owner->priority) {
                /* Ridicam prioritatea owner-ului la prioritatea task-ului care blocheaza
                 * Aceasta este implementarea Priority Inheritance conform cerințelor PDF
                 */
                rtos_remove_from_ready(owner);
                owner->priority = current_task->priority;
                rtos_add_to_ready(owner);
                
                /* Declanșăm re-scheduling pentru a da owner-ului șansa să ruleze imediat
                 * Acest lucru asigură că owner-ul va elibera mutex-ul cât mai repede
                 */
                rtos_schedule();
            }
            
            /* Ne blocam pe acest mutex */
            current_task->state = TASK_BLOCKED;
            current_task->waiting_obj = (void*)mutex;
            
            rtos_remove_from_ready(current_task);
            
            __asm volatile("cpsie i");
            rtos_yield();
        }
    }
}

void rtos_mutex_unlock(rtos_mutex_t *mutex) {
    __asm volatile("cpsid i");
    
    rtos_tcb_t *owner = mutex->owner;
    
    if (owner != NULL) {
        /* Restauram prioritatea originala a owner-ului 
         * Dupa ce mutex-ul a fost eliberat, task-ul revine la prioritatea sa normala
         */
        if (owner->priority != owner->original_priority) {
            rtos_remove_from_ready(owner);
            owner->priority = owner->original_priority;
            rtos_add_to_ready(owner);
        }
    }
    
    mutex->locked = 0;
    mutex->owner = NULL;
    
    /* Cautam task-ul cu prioritatea cea mai mare care asteapta acest mutex
     * Conform PDF: trebuie să trezim task-ul în ordinea priorității
     */
    rtos_tcb_t *highest_waiting = NULL;
    uint8_t highest_prio = 0;
    
    for (int i = 0; i < task_count; i++) {
        if (tasks[i].state == TASK_BLOCKED && tasks[i].waiting_obj == mutex) {
            if (highest_waiting == NULL || tasks[i].priority > highest_prio) {
                highest_waiting = &tasks[i];
                highest_prio = tasks[i].priority;
            }
        }
    }
    
    /* Trezim task-ul cu prioritatea cea mai mare */
    if (highest_waiting != NULL) {
        highest_waiting->state = TASK_READY;
        highest_waiting->waiting_obj = NULL;
        rtos_add_to_ready(highest_waiting);
    }
    
    __asm volatile("cpsie i");
    rtos_yield();
}

/* Semaphore Implementation */
void rtos_semaphore_init(rtos_semaphore_t *sem, uint8_t initial_count) {
    sem->count = initial_count;
}

void rtos_semaphore_wait(rtos_semaphore_t *sem, uint32_t timeout_ms) {
    uint32_t start_time = (uint32_t)rtos_now();
    
    while (1) {
        __asm volatile("cpsid i");
        
        if (sem->count > 0) {
            sem->count--;
            __asm volatile("cpsie i");
            return;
        }
        
        /* Verifică timeout */
        if (timeout_ms > 0) {
            uint32_t elapsed = (uint32_t)rtos_now() - start_time;
            if (elapsed >= timeout_ms) {
                __asm volatile("cpsie i");
                return;  /* Timeout - returnează fără semafor */
            }
        }
        
        /* Blocam task-ul */
        current_task->state = TASK_BLOCKED;
        current_task->waiting_obj = (void*)sem;
        current_task->delay_ticks = timeout_ms > 0 ? (timeout_ms - ((uint32_t)rtos_now() - start_time)) : 0;
        
        rtos_remove_from_ready(current_task);
        
        __asm volatile("cpsie i");
        rtos_yield();
        
        /* După ce task-ul este trezit, verifică din nou semaforul în loop */
    }
}

void rtos_semaphore_signal(rtos_semaphore_t *sem) {
    __asm volatile("cpsid i");
    
    sem->count++;
    
    /* Trezim un task blocat */
    for (int i = 0; i < task_count; i++) {
        if (tasks[i].state == TASK_BLOCKED && tasks[i].waiting_obj == sem) {
            tasks[i].state = TASK_READY;
            tasks[i].waiting_obj = NULL;
            rtos_add_to_ready(&tasks[i]);
            break;
        }
    }
    
    __asm volatile("cpsie i");
    rtos_yield();
}

/* Message Queue Implementation */
void rtos_queue_init(rtos_queue_t *queue, uint8_t *buffer, uint16_t size) {
    queue->buffer = buffer;
    queue->size = size;
    queue->head = 0;
    queue->tail = 0;
    queue->count = 0;
    rtos_semaphore_init(&queue->sem_empty, size);
    rtos_semaphore_init(&queue->sem_full, 0);
}

int8_t rtos_queue_send(rtos_queue_t *queue, uint8_t data, uint32_t timeout_ms) {
    rtos_semaphore_wait(&queue->sem_empty, timeout_ms);
    
    __asm volatile("cpsid i");
    
    queue->buffer[queue->head] = data;
    queue->head = (queue->head + 1) % queue->size;
    queue->count++;
    
    __asm volatile("cpsie i");
    
    rtos_semaphore_signal(&queue->sem_full);
    return 0;
}

int8_t rtos_queue_receive(rtos_queue_t *queue, uint8_t *data, uint32_t timeout_ms) {
    rtos_semaphore_wait(&queue->sem_full, timeout_ms);
    
    __asm volatile("cpsid i");
    
    *data = queue->buffer[queue->tail];
    queue->tail = (queue->tail + 1) % queue->size;
    queue->count--;
    
    __asm volatile("cpsie i");
    
    rtos_semaphore_signal(&queue->sem_empty);
    return 0;
}
