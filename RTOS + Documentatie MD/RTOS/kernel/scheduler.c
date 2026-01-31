#include "scheduler.h"
#include <stddef.h>

rtos_tcb_t *ready_queues[RTOS_MAX_PRIORITIES] = {NULL};
uint32_t ready_prio_bitmap = 0;

rtos_tcb_t *current_task = NULL;
rtos_tcb_t *next_task = NULL;

extern rtos_tcb_t tasks[];
extern uint8_t task_count;

#define SCB_ICSR (*(volatile uint32_t *)0xE000ED04)
#define ICSR_PENDSVSET (1 << 28)

void rtos_add_to_ready(rtos_tcb_t *tcb) {
    tcb->state = TASK_READY;
    tcb->next = NULL;
    uint8_t p = tcb->priority;
    
    if (ready_queues[p] == NULL) {
        ready_queues[p] = tcb;
        ready_prio_bitmap |= (1 << p);
    } else {
        rtos_tcb_t *curr = ready_queues[p];
        while (curr->next != NULL) curr = curr->next;
        curr->next = tcb;
    }
}

void rtos_remove_from_ready(rtos_tcb_t *tcb) {
    if (tcb == NULL) return;
    
    uint8_t p = tcb->priority;
    
    if (ready_queues[p] == tcb) {
        ready_queues[p] = tcb->next;
        if (ready_queues[p] == NULL) {
            ready_prio_bitmap &= ~(1 << p);
        }
    } else {
        rtos_tcb_t *curr = ready_queues[p];
        while (curr != NULL && curr->next != tcb) {
            curr = curr->next;
        }
        if (curr != NULL) {
            curr->next = tcb->next;
        }
    }
    tcb->next = NULL;
}

void rtos_yield(void) {
    SCB_ICSR |= ICSR_PENDSVSET;
}

/* O(1) Fixed-Priority Preemptive Scheduler 
 * Foloseste CLZ (Count Leading Zeros) pentru selectie O(1) reala
 */
void rtos_schedule(void) {
    /* Cu IDLE task, ready_prio_bitmap nu va fi niciodată 0 */
    /* IDLE (prioritate 0) este mereu READY */
    if (ready_prio_bitmap == 0) {
        /* Acest caz NU ar trebui să apară niciodată cu IDLE task */
        return;
    }
    
    /* REAL O(1): Folosim CLZ (Count Leading Zeros) din ARM Cortex-M
     * CLZ returneaza numarul de 0-uri leading din bitmap
     * Pentru un uint32_t, highest_prio = 31 - CLZ(bitmap)
     * 
     * Exemplu: bitmap = 0b00000000000000000000000000001010 (prioritati 1 si 3)
     *          CLZ = 28 (28 zerouri la inceput)
     *          highest_prio = 31 - 28 = 3
     */
    uint32_t clz_val;
    __asm volatile("clz %0, %1" : "=r"(clz_val) : "r"(ready_prio_bitmap));
    int8_t highest_prio = 31 - clz_val;
    
    /* Alegem primul task din coada de prioritate maxima */
    rtos_tcb_t *new_task = ready_queues[highest_prio];
    
    if (new_task == NULL) return;
    
    /* Round Robin: mutam task-ul la finalul cozii sale de prioritate
     * Daca exista mai multe task-uri cu aceeasi prioritate
     */
    if (new_task->next != NULL) {
        ready_queues[highest_prio] = new_task->next;
        new_task->next = NULL;
        
        rtos_tcb_t *curr = ready_queues[highest_prio];
        while (curr->next != NULL) curr = curr->next;
        curr->next = new_task;
    }
    
    /* Daca task-ul ales e diferit de cel curent, declansam context switch */
    if (new_task != current_task) {
        next_task = new_task;
        SCB_ICSR |= ICSR_PENDSVSET;
    }
}
