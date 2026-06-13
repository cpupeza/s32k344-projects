/*
 * Linker script for NXP S32K344
 *
 * Flash: 4 MB @ 0x0040_0000
 * SRAM:  512 KB @ 0x2040_0000
 *
 * IVT (Interrupt Vector Table) must start at the flash base so the
 * Cortex-M7 boot ROM can locate the stack pointer and reset handler.
 */

MEMORY
{
    FLASH (rx)  : ORIGIN = 0x00400000, LENGTH = 4096K
    RAM   (rwx) : ORIGIN = 0x20400000, LENGTH = 512K
}

ENTRY(Reset_Handler)

SECTIONS
{
    /* Vector table — must be first in flash */
    .isr_vector :
    {
        KEEP(*(.isr_vector))
    } > FLASH

    /* Code + read-only data */
    .text :
    {
        *(.text*)
        *(.rodata*)
        . = ALIGN(4);
    } > FLASH

    /* ARM exception unwind tables */
    .ARM.extab : { *(.ARM.extab*) } > FLASH
    .ARM.exidx : { *(.ARM.exidx*) } > FLASH

    /* Initialised data: LMA in flash, VMA in RAM */
    _sidata = LOADADDR(.data);
    .data :
    {
        _sdata = .;
        *(.data*)
        . = ALIGN(4);
        _edata = .;
    } > RAM AT > FLASH

    /* Zero-initialised data */
    .bss :
    {
        _sbss = .;
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
    } > RAM

    /* C++ static constructors / destructors */
    .init_array :
    {
        KEEP(*(.init_array*))
    } > FLASH

    .fini_array :
    {
        KEEP(*(.fini_array*))
    } > FLASH

    /* Stack grows downward from top of RAM */
    _estack = ORIGIN(RAM) + LENGTH(RAM);
}
