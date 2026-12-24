/* Sections shared by the boot modes; the including script defines the regions TEXT and RAM. */

SECTIONS {
	.preinit_array : {
		. = ALIGN(4);
		__preinit_array_start = .;
		KEEP(*(.preinit_array))
		__preinit_array_end = .;
	} >TEXT
	.init_array : {
		. = ALIGN(4);
		__init_array_start = .;
		KEEP(*(SORT(.init_array.*)))
		KEEP(*(.init_array))
		__init_array_end = .;
	} >TEXT
	.ARM.exidx : {
		*(.ARM.exidx*)
	} >TEXT

	.data : {
		. = ALIGN(4);
		_data = .;
		*(.data*)
		. = ALIGN(4);
		_edata = .;
	} >RAM AT>TEXT
	_data_loadaddr = LOADADDR(.data);

	.bss (NOLOAD) : {
		*(.bss*)
		*(COMMON)
		. = ALIGN(4);
		_ebss = .;
	} >RAM

	/DISCARD/ : { *(.eh_frame) }
}
