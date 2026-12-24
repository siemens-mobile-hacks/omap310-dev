#pragma once

#include <stdint.h> // IWYU pragma: export
#include <stdbool.h> // IWYU pragma: export
#include <stddef.h> // IWYU pragma: export
#include <bitops.h> // IWYU pragma: export
#include <omap-memory.h> // IWYU pragma: export

#define MAX(a, b)			((a) > (b) ? (a) : (b))

#define MMIO8(addr)			(*(volatile uint8_t *)(addr))
#define MMIO16(addr)		(*(volatile uint16_t *)(addr))
#define MMIO32(addr)		(*(volatile uint32_t *)(addr))

#define IRQ_L1(line)		(line)
#define IRQ_L2(line)		(32 + (line))

/* SPRU678A section 3.8: the OSC1 oscillator gives CLKIN. */
#define CLKIN_FREQ			12000000

#define __IRQ __attribute__((interrupt))

#include <gen/board.h> // IWYU pragma: export
#include <gen/cpu.h> // IWYU pragma: export
