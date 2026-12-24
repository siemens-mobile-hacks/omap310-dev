#pragma once

typedef void (*funcp_t)(void);

int main(void);
void reset_handler(void);
void blocking_handler(void);
void undef_handler(void);
void swi_handler(void);
void prefetch_abort_handler(void);
void data_abort_handler(void);
void reserved_handler(void);
void irq_handler(void);
void fiq_handler(void);
