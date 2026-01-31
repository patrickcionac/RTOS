#ifndef RTOS_CONFIG_H
#define RTOS_CONFIG_H

/* ==========================================================
 * RTOS Configuration - Static Allocation & Timing
 * Conform cerintelor PDF
 * ========================================================== */

/* Frecventa CPU (16MHz default pe HSI la pornire) */
#define CPU_CLOCK_HZ            16000000U

/* Tick Rate: 1000 Hz => 1 tick la fiecare 1 ms */
#define RTOS_TICK_RATE_HZ       1000U

/* Numar maxim de prioritati (0 = Low, 3 = High) */
#define RTOS_MAX_PRIORITIES     4

/* Numar maxim de task-uri suportate (Static allocation) */
#define RTOS_MAX_TASKS          8

/* Dimensiunea stivei per task (in cuvinte de 4 bytes) 
 * 1024 words = 4096 bytes (4KB)
 * Marită pentru a preveni StackOverflowException în Renode
 * Task-urile fac logging intensiv și operații complexe
 */
#define RTOS_STACK_SIZE         1024

/* Dimensiunea stivei pentru Main/ISR (folosita la boot si interrupt) 
 * 2048 words = 8192 bytes (8KB)
 * Mărită pentru a suporta întreruperi nested și operații ISR complexe
 */
#define ISR_STACK_SIZE          2048

/* Message Queue Configuration */
#define RTOS_QUEUE_MAX_SIZE     8

/* Soft Timer Configuration */
#define RTOS_MAX_TIMERS         4

#endif /* RTOS_CONFIG_H */
