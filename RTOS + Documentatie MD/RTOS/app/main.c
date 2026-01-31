#include "kernel.h"
#include "sync.h"
#include "drivers.h"
#include "hal.h"
#include "semihosting.h"
#include <stdint.h>

/* Stive statice pentru task-uri */
uint32_t stack_t1[RTOS_STACK_SIZE];
uint32_t stack_t2[RTOS_STACK_SIZE];
uint32_t stack_t3[RTOS_STACK_SIZE];

/* Mutex pentru demonstratie Priority Inversion */
rtos_mutex_t shared_mutex;

/* IDLE Task - rulează când nu există alte task-uri ready */
uint32_t idle_stack[128]; /* Stack mic pentru IDLE */

void idle_task(void) {
    while (1) {
        /* Nu face nimic - doar consumă CPU cycles */
        /* Când alte task-uri devin ready, vor preeempta IDLE */
        __asm volatile("nop");
    }
}

/* Message Queue pentru producer/consumer */
uint8_t queue_buffer[RTOS_QUEUE_MAX_SIZE];
rtos_queue_t message_queue;

/* Helper pentru UART logging */
void uart_log(const char *msg) {
    hal_uart_send_string(msg);
    hal_uart_send_char('\r');
    hal_uart_send_char('\n');
}

/* Task 1: High Priority, Periodic 5ms 
 * Conform PDF: T1 @ 5ms (~0.8ms execution)
 * Demonstreaza Rate-Monotonic Scheduling (RMS)
 */
extern volatile uint32_t systick_debug_count;

void task_1(void) {
    uint32_t cycle_count = 0;
    
    hal_uart_send_string("[T1] Starting...\r\n");
    
    while (1) {
        cycle_count++;
        uint64_t current_time = rtos_now();
        
        /* Log dispatch doar la fiecare 10 cicluri (50ms) pentru debugging */
        if (cycle_count % 10 == 1) {
            char buffer[16];
            int idx;
            uint64_t temp;
            
            hal_uart_send_string("[T1] Dispatch @ ");
            idx = 0;
            temp = current_time;
            do {
                buffer[idx++] = '0' + (temp % 10);
                temp /= 10;
            } while (temp > 0 && idx < 15);
            for (int i = idx - 1; i >= 0; i--) {
                hal_uart_send_char(buffer[i]);
            }
            hal_uart_send_string(" ms | Cycle: ");
            idx = 0;
            temp = cycle_count;
            do {
                buffer[idx++] = '0' + (temp % 10);
                temp /= 10;
            } while (temp > 0 && idx < 15);
            for (int i = idx - 1; i >= 0; i--) {
                hal_uart_send_char(buffer[i]);
            }
            hal_uart_send_string("\r\n");
        }
        
        /* Lock mutex - poate cauza priority inversion */
        rtos_mutex_lock(&shared_mutex);
        
        /* Executie ~0.8ms (simulat prin delay busy-wait) */
        led_green_toggle();
        for (volatile int i = 0; i < 8000; i++);
        
        /* Unlock mutex */
        rtos_mutex_unlock(&shared_mutex);
        
        /* Așteaptă 5ms fix - perioadă fixă, fără deadline tracking complex */
        rtos_delay(5);
    }
}

/* Task 2: Medium Priority, Periodic 20ms 
 * Conform PDF: T2 @ 20ms (~2ms execution)
 * Demonstreaza Rate-Monotonic Scheduling (RMS)
 */
void task_2(void) {
    uint32_t cycle_count = 0;
    
    hal_uart_send_string("[T2] Started, will run at 20ms intervals\r\n");
    
    while (1) {
        cycle_count++;
        uint64_t current_time = rtos_now();
        
        /* Log dispatch doar la fiecare 5 cicluri (100ms) pentru a reduce spam-ul */
        if (cycle_count % 5 == 1) {
            char buffer[16];
            int idx;
            uint64_t temp;
            
            hal_uart_send_string("[T2] Dispatch @ ");
            idx = 0;
            temp = current_time;
            do {
                buffer[idx++] = '0' + (temp % 10);
                temp /= 10;
            } while (temp > 0 && idx < 15);
            for (int i = idx - 1; i >= 0; i--) {
                hal_uart_send_char(buffer[i]);
            }
            hal_uart_send_string(" ms | Cycle: ");
            idx = 0;
            temp = cycle_count;
            do {
                buffer[idx++] = '0' + (temp % 10);
                temp /= 10;
            } while (temp > 0 && idx < 15);
            for (int i = idx - 1; i >= 0; i--) {
                hal_uart_send_char(buffer[i]);
            }
            hal_uart_send_string("\r\n");
        }
        
        /* Lock mutex - poate cauza priority inversion */
        rtos_mutex_lock(&shared_mutex);
        
        /* Executie ~2ms (simulat prin delay busy-wait) */
        led_orange_toggle();
        for (volatile int i = 0; i < 20000; i++);
        
        /* Unlock mutex */
        rtos_mutex_unlock(&shared_mutex);
        
        /* Așteaptă 20ms fix - perioadă fixă, fără deadline tracking complex */
        rtos_delay(20);
    }
}

/* Task 3: Low Priority, Background Logger 
 * Conform PDF: T3 @ Low Priority, Background task
 * Demonstreaza preemption de catre T1 si T2
 */
void task_3(void) {
    uint8_t msg;
    char log_buffer[64];
    int idx;
    uint32_t log_count = 0;
    
    while (1) {
        log_count++;
        
        /* Log status doar la fiecare 100 de cicluri (~50 secunde) */
        if (log_count % 100 == 1) {
            hal_uart_send_string("[T3] Logger #");
            idx = 0;
            uint32_t temp_count = log_count;
            do {
                log_buffer[idx++] = '0' + (temp_count % 10);
                temp_count /= 10;
            } while (temp_count > 0 && idx < 10);
            for (int i = idx - 1; i >= 0; i--) {
                hal_uart_send_char(log_buffer[i]);
            }
            hal_uart_send_string(" @ ");
            idx = 0;
            uint64_t now = rtos_now();
            uint64_t temp = now;
            do {
                log_buffer[idx++] = '0' + (temp % 10);
                temp /= 10;
            } while (temp > 0 && idx < 20);
            for (int i = idx - 1; i >= 0; i--) {
                hal_uart_send_char(log_buffer[i]);
            }
            hal_uart_send_string(" ms\r\n");
        }
        
        /* Încearcă să consume mesaj din queue (blocking cu timeout) 
         * Dacă queue-ul e gol, task-ul va aștepta 500ms
         */
        uint8_t receive_result = rtos_queue_receive(&message_queue, &msg, 500);
        if (receive_result == 0) {
            /* Queue msg received - log DOAR când primim mesaj real (nu la timeout) */
            if (msg != 0) {  /* Ignoră mesaje cu valoare 0 */
                hal_uart_send_string("[T3] Queue msg: ");
                hal_uart_send_char('0' + msg);
                hal_uart_send_string("\r\n");
            }
        }
        
        /* Task-ul va aștepta în queue_receive - nu mai e nevoie de delay extra aici */
    }
}

/* Task demonstratie Priority Inversion (Low Priority) */
void task_priority_inversion_demo(void) {
    while (1) {
        /* Task-ul low incearca sa ia mutex-ul */
        rtos_mutex_lock(&shared_mutex);
        
        /* Simuleaza o operatie lunga */
        led_red_toggle();
        for (volatile int i = 0; i < 5000; i++);
        
        rtos_mutex_unlock(&shared_mutex);
        
        rtos_delay(50);
    }
}

int main(void) {
    /* Initializare Hardware */
    leds_init();
    hal_uart_init();
    
    /* TEST SEMIHOSTING IMEDIAT - Primul mesaj */
    semihosting_puts("\r\n\r\n*** SEMIHOSTING TEST - QEMU STARTED ***\r\n");
    semihosting_puts("If you see this, semihosting works!\r\n\r\n");
    
    /* TEST UART - Trimite mesaj imediat pentru debugging */
    hal_uart_send_string("\r\n\r\n");
    hal_uart_send_string("================================================================================\r\n");
    hal_uart_send_string("                    RTOS BOOT - STM32F4 Cortex-M4\r\n");
    hal_uart_send_string("================================================================================\r\n");
    hal_uart_send_string("Semihosting: ENABLED\r\n");
    hal_uart_send_string("Tick Rate: 1000 Hz (1ms per tick)\r\n");
    hal_uart_send_string("Max Priorities: 4 (0=Low, 3=High)\r\n");
    hal_uart_send_string("Stack Size: 4KB per task\r\n");
    hal_uart_send_string("================================================================================\r\n");
    hal_uart_send_string("\r\n");
    
    /* Log boot */
    uart_log("[BOOT] Initializing RTOS...");
    uart_log("[BOOT] Creating tasks...");
    
    /* Initializare RTOS primitives */
    rtos_mutex_init(&shared_mutex);
    rtos_queue_init(&message_queue, queue_buffer, RTOS_QUEUE_MAX_SIZE);
    
    /* IDLE Task - Prioritate 0 (cea mai mică) - MEREU READY */
    uart_log("\r\n[TASK] Creating IDLE (Lowest Priority, background)...");
    rtos_task_create(idle_task, 0, idle_stack);
    uart_log("[TASK] IDLE created successfully\r\n");
    
    /* Creeaza task-uri conform cerintelor PDF */
    uart_log("\r\n[TASK] Creating T1 (High Priority, 5ms periodic)...");
    rtos_task_create(task_1, 3, stack_t1);
    uart_log("[TASK] T1 created successfully\r\n");
    
    uart_log("[TASK] Creating T2 (Medium Priority, 20ms periodic)...");
    rtos_task_create(task_2, 2, stack_t2);
    uart_log("[TASK] T2 created successfully\r\n");
    
    uart_log("[TASK] Creating T3 (Low Priority, Background Logger)...");
    rtos_task_create(task_3, 1, stack_t3);
    uart_log("[TASK] T3 created successfully\r\n");
    
    hal_uart_send_string("================================================================================\r\n");
    hal_uart_send_string("                    STARTING SCHEDULER\r\n");
    hal_uart_send_string("================================================================================\r\n");
    hal_uart_send_string("\r\n");
    
    /* Start RTOS - nu se mai intoarce */
    rtos_start();
    
    while (1);
    return 0;
}
