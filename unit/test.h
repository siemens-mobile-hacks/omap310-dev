#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

void test_start(const char *name);
void test_category(const char *name);
int test_finish(void);
void test_skip(const char *name, const char *reason);
void test_set_accessory(const char *name);
bool test_check(const char *name, bool condition);
bool test_eq_u32(const char *name, uint32_t expected, uint32_t actual);
bool test_wait_for_flag(const volatile uint32_t *reg, uint32_t flag, uint32_t timeout_ms);
bool test_is_read_aborted(const volatile uint8_t *reg);
bool test_is_read16_aborted(const volatile uint16_t *reg);
