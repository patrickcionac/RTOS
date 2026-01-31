#ifndef SYNC_H
#define SYNC_H

#include "scheduler.h"
#include "rtos_config.h"

/* Mutex with Priority Inheritance */
typedef struct {
    uint8_t locked;
    rtos_tcb_t *owner;
} rtos_mutex_t;

/* Binary Semaphore */
typedef struct {
    uint8_t count;
} rtos_semaphore_t;

/* Message Queue */
typedef struct {
    uint8_t *buffer;
    uint16_t size;
    uint16_t head;
    uint16_t tail;
    uint16_t count;
    rtos_semaphore_t sem_empty;
    rtos_semaphore_t sem_full;
} rtos_queue_t;

/* Mutex API */
void rtos_mutex_init(rtos_mutex_t *mutex);
void rtos_mutex_lock(rtos_mutex_t *mutex);
void rtos_mutex_unlock(rtos_mutex_t *mutex);

/* Semaphore API */
void rtos_semaphore_init(rtos_semaphore_t *sem, uint8_t initial_count);
void rtos_semaphore_wait(rtos_semaphore_t *sem, uint32_t timeout_ms);
void rtos_semaphore_signal(rtos_semaphore_t *sem);

/* Queue API */
void rtos_queue_init(rtos_queue_t *queue, uint8_t *buffer, uint16_t size);
int8_t rtos_queue_send(rtos_queue_t *queue, uint8_t data, uint32_t timeout_ms);
int8_t rtos_queue_receive(rtos_queue_t *queue, uint8_t *data, uint32_t timeout_ms);

#endif /* SYNC_H */
