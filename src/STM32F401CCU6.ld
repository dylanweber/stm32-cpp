OUTPUT_FORMAT("elf32-littlearm", "elf32-littlearm", "elf32-littlearm")
OUTPUT_ARCH(arm)
ENTRY(Reset_Handler)

MEMORY
{
    FLASH (rx) : ORIGIN = 0x08000000, LENGTH = 256K
    RAM (rwx): ORIGIN = 0x20000000, LENGTH = 64K
}

SECTIONS
{
    .text : {
        . = ALIGN(4); 
        KEEP(*(.vectors))
        *(.text*)
    } > FLASH
    
    .init : {
        KEEP (*(SORT_NONE(.init)))
    } > FLASH

    .fini : {
        KEEP (*(SORT_NONE(.fini)))
    } > FLASH

    .rodata : {
        *(.rodata*)
    } > FLASH

    __data_flash__ = LOADADDR(.data);

    .preinit_array : {
        PROVIDE_HIDDEN (__preinit_array_start = .);
        KEEP (*(.preinit_array))
        PROVIDE_HIDDEN (__preinit_array_end = .);
    } > FLASH

    .init_array : {
        PROVIDE_HIDDEN (__init_array_start = .);
        KEEP (*(SORT_BY_INIT_PRIORITY(.init_array.*) SORT_BY_INIT_PRIORITY(.ctors.*)))
        KEEP (*(.init_array EXCLUDE_FILE (*crtbegin.o *crtbegin?.o *crtend.o *crtend?.o ) .ctors))
        PROVIDE_HIDDEN (__init_array_end = .);
    } > FLASH

    .fini_array : {
        PROVIDE_HIDDEN (__fini_array_start = .);
        KEEP (*(SORT_BY_INIT_PRIORITY(.fini_array.*) SORT_BY_INIT_PRIORITY(.dtors.*)))
        KEEP (*(.fini_array EXCLUDE_FILE (*crtbegin.o *crtbegin?.o *crtend.o *crtend?.o ) .dtors))
        PROVIDE_HIDDEN (__fini_array_end = .);
    } > FLASH

    .ctors : {
        KEEP (*crtbegin.o(.ctors))
        KEEP (*crtbegin?.o(.ctors))
        KEEP (*(EXCLUDE_FILE (*crtend.o *crtend?.o ) .ctors))
        KEEP (*(SORT(.ctors.*)))
        KEEP (*(.ctors))
    } > FLASH

    .dtors : {
        KEEP (*crtbegin.o(.dtors))
        KEEP (*crtbegin?.o(.dtors))
        KEEP (*(EXCLUDE_FILE (*crtend.o *crtend?.o ) .dtors))
        KEEP (*(SORT(.dtors.*)))
        KEEP (*(.dtors))
    } > FLASH
    
    .ARM.extab : {
        KEEP (*(.ARM.extab* .gnu.linkonce.armextab.*))
    } > FLASH

    .ARM.exidx : {
        __exidx_start = .;
        KEEP (*(.ARM.exidx* .gnu.linkonce.armexidx.*))
        __exidx_end = .;
    } > FLASH

    .data : {
        . = ALIGN(4);
        __data_start__ = .;
        *(.data*);
        __data_end__ = .;
    } > RAM AT > FLASH

    .bss : {
        __bss_start__ = .;
        *(.bss*)
        __bss_end__ = .;
        end = .;
    } > RAM

    __stack_top__ = ORIGIN(RAM) + LENGTH(RAM);
}