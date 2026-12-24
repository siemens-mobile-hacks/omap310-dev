#pragma once

/* SPRS197D Table 3-1 */
#define EMIFS_CS0_BASE		0x00000000
#define SDRAM_BASE			0x10000000
#define IMIF_BASE			0x20000000
#define IMIF_SIZE			0x30000

/* The exception vectors at 0x00000000 are in NOR and jump to this table. */
#define RAM_VECTORS			IMIF_BASE
#define RAM_VECTORS_SIZE	0x40
