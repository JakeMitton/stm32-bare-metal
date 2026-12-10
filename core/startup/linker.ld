/* SPDX-License-Identifier: MIT */
/* Linker Script for STM32F446RE. 512KB Flash, 128KB RAM on chip. */

ENTRY(Reset_Handler)

MEMORY
{
    /* (wrx) is the attribute list, it specifies that orphan sections of the given type may be stored in that memory region. */
    /* An orphan section is one not defined in the Sections clause of the linker script. */
    FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 0x80000
    RAM (wrx)   : ORIGIN = 0x20000000, LENGTH = 0x20000
}

_estack = ORIGIN(RAM) + LENGTH(RAM);

SECTIONS
{
    .isr_vector :
    {
        KEEP(*(.isr_vector))
    } > FLASH

    .text :
    {
        *(.text)
    } > FLASH

    .rodata :
    {
        *(.rodata)
    } > FLASH

    _sidata = LOADADDR(.data);

    .data :
    {
        . = ALIGN(4);
        _sdata = .;
        *(.data)
        . = ALIGN(4);
        _edata = .;
    } > RAM AT> FLASH 
    /* variables are stored in RAM, while their initial values are kept in FLASH */
    /* RAM is set as the VMA, while FLASH is explicitly stated to be the LMA */

    .bss :
    {
        . = ALIGN(4);
        _sbss = .;
        *(.bss)
        . = ALIGN(4);
        _ebss = .;
    } > RAM
}

