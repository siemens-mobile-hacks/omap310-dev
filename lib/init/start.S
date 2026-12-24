#include <omap-memory.h>

.global _start
.arm

.equ PSR_MODE_FIQ, 0x11
.equ PSR_MODE_IRQ, 0x12
.equ PSR_MODE_SVC, 0x13
.equ PSR_MODE_ABT, 0x17
.equ PSR_MODE_UND, 0x1B
.equ PSR_MODE_SYS, 0x1F
.equ PSR_MASKED, 0xC0

#if defined(BOOT_FLASH)
@ The exception vectors are in NOR at 0x00000000; each one jumps to its slot of the RAM vector table.
.section .rom_vectors, "ax"
	b	_start
	ldr	pc, =(RAM_VECTORS + 0x04)
	ldr	pc, =(RAM_VECTORS + 0x08)
	ldr	pc, =(RAM_VECTORS + 0x0C)
	ldr	pc, =(RAM_VECTORS + 0x10)
	ldr	pc, =(RAM_VECTORS + 0x14)
	ldr	pc, =(RAM_VECTORS + 0x18)
	ldr	pc, =(RAM_VECTORS + 0x1C)
	.ltorg
#endif

.section .startup, "ax"
_start:
	msr	cpsr_c, #(PSR_MODE_FIQ | PSR_MASKED)
	ldr	sp, =_stack_fiq
	msr	cpsr_c, #(PSR_MODE_IRQ | PSR_MASKED)
	ldr	sp, =_stack_irq
	msr	cpsr_c, #(PSR_MODE_ABT | PSR_MASKED)
	ldr	sp, =_stack_abt
	msr	cpsr_c, #(PSR_MODE_UND | PSR_MASKED)
	ldr	sp, =_stack_und
	msr	cpsr_c, #(PSR_MODE_SVC | PSR_MASKED)
	ldr	sp, =_stack_svc
	msr	cpsr_c, #(PSR_MODE_SYS | PSR_MASKED)
	ldr	sp, =_stack_sys
	b	reset_handler

.global _vectors_table_start
.global _vectors_table_end

@ Copied to RAM_VECTORS by reset_handler.
_vectors_table_start:
	ldr	pc, reset_addr
	ldr	pc, undef_addr
	ldr	pc, swi_addr
	ldr	pc, prefetch_addr
	ldr	pc, abort_addr
	ldr	pc, reserved_addr
	ldr	pc, irq_addr
	ldr	pc, fiq_addr
reset_addr:
	.word	reset_handler
undef_addr:
	.word	undef_handler
swi_addr:
	.word	swi_handler
prefetch_addr:
	.word	prefetch_abort_handler
abort_addr:
	.word	data_abort_handler
reserved_addr:
	.word	reserved_handler
irq_addr:
	.word	irq_handler
fiq_addr:
	.word	fiq_handler
_vectors_table_end:
