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
    
    .rodata : {
        *(.rodata*)
    } > FLASH
    
    .ARM.exidx : {
        __exidx_start = .;
        *(.ARM.exidx* .gnu.linkonce.armexidx.*)
        __exidx_end = .;
    } > FLASH

    .bss : {
        __bss_start__ = .;
        *(.bss*)
        __bss_end__ = .;
        end = .;
    } > RAM

    __stack_top__ = ORIGIN(RAM) + LENGTH(RAM);
}