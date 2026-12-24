#include <gen/board.h>
#include <omap-memory.h>

.global start
.arm
.section .boot.header, "ax"

#if defined(BOOT_SDRAM)
start:
	b	boot_entry

@ The header that the host loader reads; the same layout as the PMB887x BSP header.
.Lpreloader_header:
#if defined(OMAP310)
	.ascii	"OMAP310"
#else
#error Unsupported CPU
#endif
	.byte	0						@ Platform: Siemens
	.int	SDRAM_BASE
.Lpreloader_board_name:
	.ascii	BOARD_NAME
	.fill	20 - (. - .Lpreloader_board_name), 1, 0
.Lpreloader_header_end:
	.if	.Lpreloader_header_end - .Lpreloader_header != 32
	.error	"invalid preloader header size"
	.endif
#endif
