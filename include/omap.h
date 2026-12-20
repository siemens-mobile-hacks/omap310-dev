#pragma once

#include <stdint.h> // IWYU pragma: export
#include <stdbool.h> // IWYU pragma: export
#include <stddef.h> // IWYU pragma: export
#include <bitops.h> // IWYU pragma: export

#define MMIO8(addr)			(*(volatile uint8_t *)(addr))
#define MMIO16(addr)		(*(volatile uint16_t *)(addr))
#define MMIO32(addr)		(*(volatile uint32_t *)(addr))

#define IRQ_L1(line)		(line)
#define IRQ_L2(line)		(32 + (line))

#include <gen/cpu.h> // IWYU pragma: export
