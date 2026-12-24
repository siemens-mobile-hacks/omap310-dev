#pragma once

#include <omap.h>

void uart_init(uint32_t uart, uint32_t baud_rate);
void uart_putc(uint32_t uart, char character);
void uart_write(uint32_t uart, const void *data, uint32_t size);
bool uart_has_rx_data(uint32_t uart);
uint8_t uart_getc(uint32_t uart);
void uart_flush(uint32_t uart);
