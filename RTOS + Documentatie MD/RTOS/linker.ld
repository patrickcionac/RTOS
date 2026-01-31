/* Linker script pentru STM32F4 (Cortex-M4) */

/* Entry Point - prima functie apelata la reset */
ENTRY(Reset_Handler)

/* Definirea memoriei (STM32F4 Discovery standard) */
MEMORY
{
    FLASH (rx) : ORIGIN = 0x08000000, LENGTH = 1024K
    RAM (rwx)  : ORIGIN = 0x20000000, LENGTH = 128K
}

/* Definim marimea minimă a stack-ului pentru Main/ISR
 * 8KB (0x2000 bytes) conform rtos_config.h ISR_STACK_SIZE
 */
_Min_Stack_Size = 0x2000;

/* Capatul stivei (End of Stack) - la finalul RAM-ului */
_estack = ORIGIN(RAM) + LENGTH(RAM);

SECTIONS
{
    /* Vector Table la inceputul Flash-ului */
    .isr_vector :
    {
        . = ALIGN(4);
        KEEP(*(.isr_vector))
        . = ALIGN(4);
    } > FLASH

    /* Codul programului (.text) */
    .text :
    {
        . = ALIGN(4);
        *(.text)           /* .text sections (code) */
        *(.text*)          /* .text* sections (code) */
        *(.rodata)         /* .rodata sections (constants, strings, etc.) */
        *(.rodata*)        /* .rodata* sections (constants, strings, etc.) */
        . = ALIGN(4);
        _etext = .;        /* definesim sfarsitul codului */
    } > FLASH

    /* Date initializate (.data) - copiate din Flash in RAM la boot */
    _sidata = LOADADDR(.data);
    .data :
    {
        . = ALIGN(4);
        _sdata = .;        /* start of data */
        *(.data)           /* .data sections */
        *(.data*)          /* .data* sections */
        . = ALIGN(4);
        _edata = .;        /* end of data */
    } > RAM AT > FLASH

    /* Date neinitializate (.bss) - setate pe 0 la boot */
    .bss :
    {
        . = ALIGN(4);
        _sbss = .;         /* start of bss */
        *(.bss)
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;         /* end of bss */
    } > RAM
    
    /* Secțiune pentru Main/ISR Stack 
     * Rezervăm explicit spațiu pentru stack la sfârșitul RAM-ului
     */
    ._user_stack :
    {
        . = ALIGN(8);
        _sstack = .;       /* start of stack section */
        . = . + _Min_Stack_Size;
        . = ALIGN(8);
        _estack_check = .; /* checkpoint pentru verificare overflow */
    } > RAM
}