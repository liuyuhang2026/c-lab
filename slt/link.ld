ENTRY(Reset_Handler)
MEMORY
{
    FLASH (rx)  : ORIGIN = 0x00000000, LENGTH = 256K
    RAM (rwx) : ORIGIN = 0x200000000, LENGTH = 64K
}

SECTIONS
{
        .isr_vector : {*(.isr_vector)} > FLASH
        .text       : {*(.text)      } > FLASH
        .data       :{*(.data)      } > RAM
        .bss        :{*(.bss)      } > RAM
        _estack = 0x20010000;
}