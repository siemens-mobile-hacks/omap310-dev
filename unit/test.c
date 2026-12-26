#include "test.h"

#include <omap.h>
#include <console.h>
#include <stdio.h>
#include <stopwatch.h>

#if TEST_COLOR
#define COLOR_RESET "\x1B[0m"
#define COLOR_RED "\x1B[31m"
#define COLOR_GREEN "\x1B[32m"
#define COLOR_YELLOW "\x1B[33m"
#define COLOR_CYAN "\x1B[36m"
#else
#define COLOR_RESET ""
#define COLOR_RED ""
#define COLOR_GREEN ""
#define COLOR_YELLOW ""
#define COLOR_CYAN ""
#endif

/* The runner reads the output up to this byte. */
#define TEST_OUTPUT_END 0

static struct test_state {
	unsigned int assertions;
	unsigned int failures;
} state;

static volatile bool is_abort_expected;
static volatile bool is_aborted;

static bool report(const char *name, bool passed) {
	state.assertions++;
	printf("%s %u - %s%s%s\n", passed ? "ok" : "not ok", state.assertions, passed ? COLOR_GREEN : COLOR_RED, name,
		COLOR_RESET);
	if (!passed)
		state.failures++;
	return passed;
}

/* The BSL has set up the clocks, the EMIFs, TIMER1 and the console. */
void test_start(const char *name) {
	state = (struct test_state) { 0 };
	printf("TAP version 13\n");
	printf("# %s%s%s\n", COLOR_CYAN, name, COLOR_RESET);
	printf("# Hardware: board=%s\n", BOARD_NAME);
}

void test_category(const char *name) {
	printf("# %s--- %s ---%s\n", COLOR_CYAN, name, COLOR_RESET);
}

int test_finish(void) {
	char end = TEST_OUTPUT_END;

	printf("1..%u\n", state.assertions);
	printf("# result: %s%s%s (%u failed)\n", state.failures ? COLOR_RED : COLOR_GREEN, state.failures ? "FAIL" : "PASS",
		COLOR_RESET, state.failures);
	console_write(&end, sizeof(end));
	return state.failures ? 1 : 0;
}

void test_set_accessory(const char *name) {
	printf("# HOST-CMD: ACCESSORY %s\n", name);
}

void test_skip(const char *name, const char *reason) {
	state.assertions++;
	printf("ok %u - %s%s # SKIP %s%s\n", state.assertions, COLOR_YELLOW, name, reason, COLOR_RESET);
}

bool test_check(const char *name, bool condition) {
	return report(name, condition);
}

bool test_eq_u32(const char *name, uint32_t expected, uint32_t actual) {
	bool passed = report(name, actual == expected);

	if (!passed) {
		printf("# %sexpected: %08lX%s\n", COLOR_YELLOW, expected, COLOR_RESET);
		printf("# %sactual:   %08lX%s\n", COLOR_RED, actual, COLOR_RESET);
	}
	return passed;
}

bool test_wait_for_flag(const volatile uint32_t *reg, uint32_t flag, uint32_t timeout_ms) {
	stopwatch_t start = stopwatch_get();

	while ((*reg & flag) == 0 && stopwatch_elapsed_ms(start) < timeout_ms);
	return (*reg & flag) != 0;
}

/* An expected data abort skips the faulting access; any other one stops the test. */
__IRQ void data_abort_handler(void) {
	while (!is_abort_expected);
	is_aborted = true;
}

bool test_is_read_aborted(const volatile uint8_t *reg) {
	is_aborted = false;
	is_abort_expected = true;
	*reg;
	is_abort_expected = false;
	return is_aborted;
}

bool test_is_read16_aborted(const volatile uint16_t *reg) {
	is_aborted = false;
	is_abort_expected = true;
	*reg;
	is_abort_expected = false;
	return is_aborted;
}
