#include "reset_handler.h"

#include <omap.h>

extern uint32_t _data_loadaddr, _data, _edata, _ebss;
extern uint32_t _vectors_table_start, _vectors_table_end;
extern funcp_t __preinit_array_start, __preinit_array_end;
extern funcp_t __init_array_start, __init_array_end;

void __attribute__((weak)) reset_handler(void) {
	volatile uint32_t *src = &_data_loadaddr;
	volatile uint32_t *dest = &_data;
	for (; dest < &_edata; src++, dest++)
		*dest = *src;

	dest = &_edata;
	while (dest < &_ebss)
		*dest++ = 0;

	for (src = &_vectors_table_start, dest = (volatile uint32_t *) RAM_VECTORS; src < &_vectors_table_end; src++, dest++)
		*dest = *src;

	for (volatile funcp_t *fp = &__preinit_array_start; fp < &__preinit_array_end; fp++)
		(*fp)();
	for (volatile funcp_t *fp = &__init_array_start; fp < &__init_array_end; fp++)
		(*fp)();

	main();
	blocking_handler();
}

__IRQ void blocking_handler(void) {
	while (1);
}

__IRQ void undef_handler(void) __attribute__((weak, alias("blocking_handler")));
__IRQ void swi_handler(void) __attribute__((weak, alias("blocking_handler")));
__IRQ void prefetch_abort_handler(void) __attribute__((weak, alias("blocking_handler")));
__IRQ void data_abort_handler(void) __attribute__((weak, alias("blocking_handler")));
__IRQ void reserved_handler(void) __attribute__((weak, alias("blocking_handler")));
__IRQ void irq_handler(void) __attribute__((weak, alias("blocking_handler")));
__IRQ void fiq_handler(void) __attribute__((weak, alias("blocking_handler")));
