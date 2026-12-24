/* Runs from NOR at the reset vector; data, bss and stacks are in the internal SRAM after the RAM vector table. */
ENTRY(_start)

MEMORY {
	flash (rx) : ORIGIN = 0x00000000, LENGTH = 32M
	imif (rwx) : ORIGIN = 0x20000040, LENGTH = 192K - 0x40
}

REGION_ALIAS("TEXT", flash);
REGION_ALIAS("RAM", imif);

SECTIONS {
	.text ORIGIN(flash) : {
		KEEP(*(.rom_vectors))
		*(.startup)
		*(.text*)
		. = ALIGN(4);
		*(.rodata*)
		. = ALIGN(4);
	} >flash
}

INCLUDE common.ld

_stack_irq = ORIGIN(imif) + LENGTH(imif);
_stack_fiq = _stack_irq - 0x400;
_stack_abt = _stack_fiq - 0x400;
_stack_und = _stack_abt - 0x400;
_stack_svc = _stack_und - 0x400;
_stack_sys = _stack_svc - 0x400;
