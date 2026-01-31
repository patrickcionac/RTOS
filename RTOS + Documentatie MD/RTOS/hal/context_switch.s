.syntax unified
.cpu cortex-m4
.thumb

.global PendSV_Handler
.global StartFirstTask
.extern current_task
.extern next_task

.type StartFirstTask, %function
.type PendSV_Handler, %function

/* StartFirstTask: Porneste primul task */
StartFirstTask:
    /* Incarcam adresa stack-ului task-ului curent */
    ldr r0, =current_task
    ldr r1, [r0]            /* r1 = adresa TCB */
    ldr r0, [r1]            /* r0 = valoarea SP (Stack Pointer) */

    /* Restauram R4-R11 manual de pe stiva task-ului */
    ldmia r0!, {r4-r11}

    /* Setam PSP la adresa unde se afla R0-R3, R12, LR, PC, xPSR */
    /* Aceasta este adresa de unde hardware-ul va restaura frame-ul exception */
    msr psp, r0

    /* Trecem procesorul pe PSP (Bit 1 in CONTROL register) */
    mov r0, #2
    msr control, r0
    isb
    dsb

    /* Activam intreruperile */
    cpsie i

    /* Folosim exception return pentru a restaura automat R0-R3, R12, PC, xPSR */
    /* Setam LR pentru exception return */
    mov lr, #0xFFFFFFFD
    
    /* Hardware va restaura automat R0-R3, R12, PC, xPSR de pe PSP */
    /* si va sari la PC */
    bx lr

/* PendSV_Handler: Context switch handler */
PendSV_Handler:
    cpsid i
    
    /* Verificam daca avem un task curent de salvat */
    ldr r0, =current_task
    ldr r1, [r0]
    cbz r1, load_next_task

    /* Salvam contextul task-ului curent */
    mrs r2, psp
    stmdb r2!, {r4-r11}     /* Salvam R4-R11 manual */
    str r2, [r1]            /* Salvam SP in TCB */

load_next_task:
    /* Incarcam urmatorul task */
    ldr r0, =next_task
    ldr r1, [r0]
    ldr r2, =current_task
    str r1, [r2]          /* current_task = next_task */

    /* Restauram contextul noului task */
    ldr r0, [r1]          /* r0 = SP din TCB */
    ldmia r0!, {r4-r11}   /* Restauram R4-R11 */
    
    /* Setam PSP la adresa unde se afla R0-R3, R12, LR, PC, xPSR */
    /* Hardware va restaura automat aceste registre cand facem bx lr */
    msr psp, r0
    
    /* Setam LR pentru return din exception */
    mov lr, #0xFFFFFFFD
    
    /* Reactivam intreruperile */
    cpsie i
    
    /* Return din exception - hardware restaura automat R0-R3, R12, PC, xPSR */
    bx lr