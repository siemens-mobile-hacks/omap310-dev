/* Loaded by the BSL to the start of SDRAM; the stacks are at the end of SDRAM. */
ENTRY(start)

MEMORY {
	sdram (rwx) : ORIGIN = 0x10000000, LENGTH = 16M
}

REGION_ALIAS("TEXT", sdram);
REGION_ALIAS("RAM", sdram);

SECTIONS {
	.text ORIGIN(sdram) : {
		KEEP(*(.boot.header))
		*(.startup)
		*(.text*)
		. = ALIGN(4);
		*(.rodata*)
		. = ALIGN(4);
	} >sdram
}

INCLUDE common.ld

_stack_irq = ORIGIN(sdram) + LENGTH(sdram);
_stack_fiq = _stack_irq - 0x1000;
_stack_abt = _stack_fiq - 0x1000;
_stack_und = _stack_abt - 0x400;
_stack_svc = _stack_und - 0x400;
_stack_sys = _stack_svc - 0x400;
PROVIDE(boot_entry = _start);
