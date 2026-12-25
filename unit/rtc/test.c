#include <omap.h>
#include <stopwatch.h>

#include "test.h"

#define RTC_TIMER_LINE			(1U << (RTC_TIMER_IRQ - IRQ_L2(0)))
#define RTC_ALARM_LINE			(1U << (RTC_ALARM_IRQ - IRQ_L2(0)))
#define RTC_EVENTS				(RTC_STATUS_REG_1S_EVENT | RTC_STATUS_REG_1M_EVENT | RTC_STATUS_REG_1H_EVENT | \
	RTC_STATUS_REG_1D_EVENT)

/* SPRU687 Figure 3: the time and calendar registers update when the 32-kHz counter wraps after 32767. */
#define US_PER_TICK				31
#define NEAR_UPDATE_COUNTER		0x7F00
#define NEAR_UPDATE_TIMEOUT_MS	20
#define QUARTER_COUNTER			0x6000
#define QUARTER_MS				250
#define SECOND_MS				1000
#define TIMING_TOLERANCE_MS		2

/* Time and calendar values in BCD, as the registers hold them (SPRU687 Table 1). */
struct rtc_time {
	uint8_t year;
	uint8_t month;
	uint8_t day;
	uint8_t hour;
	uint8_t minute;
	uint8_t second;
};

static void rtc_write_time(const struct rtc_time *time, uint8_t week) {
	RTC_YEARS_REG = time->year;
	RTC_MONTHS_REG = time->month;
	RTC_DAYS_REG = time->day;
	RTC_HOURS_REG = time->hour;
	RTC_MINUTES_REG = time->minute;
	RTC_SECONDS_REG = time->second;
	RTC_WEEK_REG = week;
}

static bool rtc_is_time(const struct rtc_time *time) {
	return RTC_YEARS_REG == time->year && RTC_MONTHS_REG == time->month && RTC_DAYS_REG == time->day &&
		RTC_HOURS_REG == time->hour && RTC_MINUTES_REG == time->minute && RTC_SECONDS_REG == time->second;
}

/* SPRU687 section 1.2.4: clearing STOP_RTC freezes the RTC; RUN shows when it has stopped. */
static void rtc_freeze(void) {
	RTC_CTRL_REG = 0;
	stopwatch_t start = stopwatch_get();
	while ((RTC_STATUS_REG & RTC_STATUS_REG_RUN) && stopwatch_elapsed_ms(start) < 1);
}

/* SPRU687 Table 17: the three-write SET_32_COUNTER sequence starts the frozen RTC from COMP_REG[14:0]. */
static void rtc_start_from(uint32_t counter) {
	RTC_COMP_LSB_REG = counter & 0xFF;
	RTC_COMP_MSB_REG = counter >> 8;
	RTC_CTRL_REG = RTC_CTRL_REG_SET_32_COUNTER;
	RTC_CTRL_REG = RTC_CTRL_REG_SET_32_COUNTER | RTC_CTRL_REG_STOP_RTC_RUNNING;
	RTC_CTRL_REG = RTC_CTRL_REG_STOP_RTC_RUNNING;
}

static bool rtc_wait_update(uint32_t timeout_ms, uint32_t *elapsed_ms) {
	uint32_t second = RTC_SECONDS_REG;
	stopwatch_t start = stopwatch_get();

	while (RTC_SECONDS_REG == second && stopwatch_elapsed_ms(start) < timeout_ms);
	*elapsed_ms = stopwatch_elapsed_ms(start);
	return RTC_SECONDS_REG != second;
}

static bool rtc_run_one_update(const struct rtc_time *time, uint8_t week) {
	uint32_t elapsed_ms;

	rtc_freeze();
	rtc_write_time(time, week);
	rtc_start_from(NEAR_UPDATE_COUNTER);
	return rtc_wait_update(NEAR_UPDATE_TIMEOUT_MS, &elapsed_ms);
}

/* SPRU687 Tables 4-19: the RTC resets frozen at day 01, month 01, year 00 with POWER_UP set. */
static void test_reset(void) {
	test_category("Reset");
	static const struct rtc_time reset_time = { 0x00, 0x01, 0x01, 0x00, 0x00, 0x00 };

	test_check("time and calendar", rtc_is_time(&reset_time));
	test_eq_u32("frozen", 0, RTC_CTRL_REG & RTC_CTRL_REG_STOP_RTC);
	test_eq_u32("status", RTC_STATUS_REG_POWER_UP, RTC_STATUS_REG);
	RTC_STATUS_REG = RTC_STATUS_REG_POWER_UP;
	test_eq_u32("writing 1 clears POWER_UP", 0, RTC_STATUS_REG & RTC_STATUS_REG_POWER_UP);
}

/*
 * SPRU687 section 1.2.4 and Table 17: the counter starts from COMP_REG[14:0], so the first update follows after the
 * rest of the second; the next one after a full second. 2003-12-31 is a Wednesday (3).
 */
static void test_counting(void) {
	test_category("Counting");
	static const struct rtc_time new_year_eve = { 0x03, 0x12, 0x31, 0x23, 0x59, 0x59 };
	static const struct rtc_time new_year = { 0x04, 0x01, 0x01, 0x00, 0x00, 0x00 };
	uint32_t elapsed_ms;

	rtc_freeze();
	rtc_write_time(&new_year_eve, 3);
	rtc_start_from(QUARTER_COUNTER);
	bool is_running = RTC_STATUS_REG & RTC_STATUS_REG_RUN;
	bool is_updated = rtc_wait_update(QUARTER_MS * 2, &elapsed_ms);
	stopwatch_t first_update = stopwatch_get();
	test_check("RUN", is_running);
	test_check("first update", is_updated);
	test_check("after the rest of the second", elapsed_ms >= QUARTER_MS - TIMING_TOLERANCE_MS &&
		elapsed_ms <= QUARTER_MS + TIMING_TOLERANCE_MS);
	test_check("carries into the next year", rtc_is_time(&new_year));
	test_eq_u32("day of the week", 4, RTC_WEEK_REG);

	test_check("next update", rtc_wait_update(SECOND_MS * 2, &elapsed_ms));
	elapsed_ms = stopwatch_elapsed_ms(first_update);
	test_check("after a second", elapsed_ms >= SECOND_MS - TIMING_TOLERANCE_MS &&
		elapsed_ms <= SECOND_MS + TIMING_TOLERANCE_MS);
	test_eq_u32("seconds", 0x01, RTC_SECONDS_REG);

	rtc_freeze();
	test_eq_u32("STOP_RTC = 0 stops RUN", 0, RTC_STATUS_REG & RTC_STATUS_REG_RUN);
	test_check("frozen time does not advance", !rtc_wait_update(SECOND_MS + QUARTER_MS, &elapsed_ms));
}

/* SPRU687 Table 1: month lengths and leap years (a year divisible by 4). */
static void test_calendar(void) {
	test_category("Calendar");
	static const struct {
		const char *name;
		struct rtc_time from;
		uint8_t from_week;
		struct rtc_time to;
		uint8_t to_week;
	} cases[] = {
		{ "leap February", { 0x04, 0x02, 0x28, 0x23, 0x59, 0x59 }, 6, { 0x04, 0x02, 0x29, 0x00, 0x00, 0x00 }, 0 },
		{ "end of leap February", { 0x04, 0x02, 0x29, 0x23, 0x59, 0x59 }, 0, { 0x04, 0x03, 0x01, 0x00, 0x00, 0x00 }, 1 },
		{ "common February", { 0x03, 0x02, 0x28, 0x23, 0x59, 0x59 }, 5, { 0x03, 0x03, 0x01, 0x00, 0x00, 0x00 }, 6 },
		{ "30-day month", { 0x04, 0x04, 0x30, 0x23, 0x59, 0x59 }, 5, { 0x04, 0x05, 0x01, 0x00, 0x00, 0x00 }, 6 },
		{ "31-day month", { 0x04, 0x05, 0x30, 0x23, 0x59, 0x59 }, 0, { 0x04, 0x05, 0x31, 0x00, 0x00, 0x00 }, 1 },
		{ "year 99", { 0x99, 0x12, 0x31, 0x23, 0x59, 0x59 }, 5, { 0x00, 0x01, 0x01, 0x00, 0x00, 0x00 }, 6 },
		{ "hour", { 0x04, 0x05, 0x31, 0x09, 0x59, 0x59 }, 1, { 0x04, 0x05, 0x31, 0x10, 0x00, 0x00 }, 1 },
	};

	for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
		bool is_updated = rtc_run_one_update(&cases[i].from, cases[i].from_week);
		bool is_expected = rtc_is_time(&cases[i].to) && RTC_WEEK_REG == cases[i].to_week;
		test_check(cases[i].name, is_updated && is_expected);
	}
	rtc_freeze();
}

/* SPRU687 Figures 3 and 5: BUSY is high just before the update and falls with it. */
static void test_busy(void) {
	test_category("BUSY");
	static const struct rtc_time time = { 0x04, 0x06, 0x15, 0x12, 0x30, 0x10 };

	rtc_freeze();
	rtc_write_time(&time, 2);
	test_eq_u32("low while frozen", 0, RTC_STATUS_REG & RTC_STATUS_REG_BUSY);
	rtc_start_from(NEAR_UPDATE_COUNTER);
	test_check("rises before the update", test_wait_for_flag(&RTC_STATUS_REG, RTC_STATUS_REG_BUSY,
		NEAR_UPDATE_TIMEOUT_MS));
	test_eq_u32("no update while rising", 0x10, RTC_SECONDS_REG);

	stopwatch_t start = stopwatch_get();
	while ((RTC_STATUS_REG & RTC_STATUS_REG_BUSY) && stopwatch_elapsed_ms(start) < 1);
	uint32_t busy_us = stopwatch_elapsed_us(start);
	test_check("falls within one 32-kHz period", busy_us <= US_PER_TICK + 5);
	test_eq_u32("update done when BUSY falls", 0x11, RTC_SECONDS_REG);
	rtc_freeze();
}

/* SPRU687 section 1.2.7 and Table 2: the periodic interrupt and the events it reports. */
static void test_periodic_interrupt(void) {
	test_category("Periodic interrupt");
	static const struct rtc_time time = { 0x04, 0x06, 0x15, 0x12, 0x30, 0x59 };
	uint32_t elapsed_ms;

	rtc_freeze();
	rtc_write_time(&time, 2);
	RTC_INTERRUPTS_REG = RTC_INTERRUPTS_REG_IT_TIMER | RTC_INTERRUPTS_REG_EVERY_MINUTE;
	IH_ITR(IH2) = ~RTC_TIMER_LINE;
	rtc_start_from(NEAR_UPDATE_COUNTER);

	test_check("minute update", rtc_wait_update(NEAR_UPDATE_TIMEOUT_MS, &elapsed_ms));
	test_check("interrupt in IH2", IH_ITR(IH2) & RTC_TIMER_LINE);
	test_eq_u32("second and minute events", RTC_STATUS_REG_1S_EVENT | RTC_STATUS_REG_1M_EVENT,
		RTC_STATUS_REG & RTC_EVENTS);

	IH_ITR(IH2) = ~RTC_TIMER_LINE;
	test_check("second update", rtc_wait_update(SECOND_MS * 2, &elapsed_ms));
	test_eq_u32("no interrupt within the minute", 0, IH_ITR(IH2) & RTC_TIMER_LINE);
	test_eq_u32("events kept within the minute", RTC_STATUS_REG_1S_EVENT | RTC_STATUS_REG_1M_EVENT,
		RTC_STATUS_REG & RTC_EVENTS);

	rtc_freeze();
	RTC_INTERRUPTS_REG = 0;
	IH_ITR(IH2) = ~RTC_TIMER_LINE;
}

/* SPRU687 section 1.2.8: the alarm fires when the time equals the alarm registers and holds until STATUS.ALARM. */
static void test_alarm(void) {
	test_category("Alarm");
	static const struct rtc_time time = { 0x04, 0x06, 0x15, 0x12, 0x30, 0x44 };
	static const struct rtc_time alarm = { 0x04, 0x06, 0x15, 0x12, 0x30, 0x46 };
	uint32_t elapsed_ms;

	rtc_freeze();
	rtc_write_time(&time, 2);
	RTC_ALARM_YEARS_REG = alarm.year;
	RTC_ALARM_MONTHS_REG = alarm.month;
	RTC_ALARM_DAYS_REG = alarm.day;
	RTC_ALARM_HOURS_REG = alarm.hour;
	RTC_ALARM_MINUTES_REG = alarm.minute;
	RTC_ALARM_SECOND_REG = alarm.second;
	RTC_INTERRUPTS_REG = RTC_INTERRUPTS_REG_IT_ALARM;
	IH_ILR(IH2, RTC_ALARM_IRQ - IRQ_L2(0)) = IH_ILR_SENS_EDGE_LOW_LEVEL;
	IH_ITR(IH2) = ~RTC_ALARM_LINE;
	rtc_start_from(NEAR_UPDATE_COUNTER);

	test_check("update before the alarm", rtc_wait_update(NEAR_UPDATE_TIMEOUT_MS, &elapsed_ms));
	test_eq_u32("no alarm", 0, RTC_STATUS_REG & RTC_STATUS_REG_ALARM);
	test_check("update to the alarm time", rtc_wait_update(SECOND_MS * 2, &elapsed_ms));
	test_check("ALARM", RTC_STATUS_REG & RTC_STATUS_REG_ALARM);
	IH_ITR(IH2) = ~RTC_ALARM_LINE;
	test_check("line held", IH_ITR(IH2) & RTC_ALARM_LINE);

	RTC_STATUS_REG = RTC_STATUS_REG_ALARM;
	IH_ITR(IH2) = ~RTC_ALARM_LINE;
	test_eq_u32("writing 1 clears ALARM", 0, RTC_STATUS_REG & RTC_STATUS_REG_ALARM);
	test_eq_u32("line released", 0, IH_ITR(IH2) & RTC_ALARM_LINE);

	rtc_freeze();
	RTC_INTERRUPTS_REG = 0;
	IH_ILR(IH2, RTC_ALARM_IRQ - IRQ_L2(0)) = 0;
}

/* SPRU687 section 1.2.5: ROUND_30S rounds to the closest minute at the next second and then clears. */
static void test_round(void) {
	test_category("ROUND_30S");
	static const struct {
		const char *name;
		struct rtc_time from;
		struct rtc_time to;
	} cases[] = {
		{ "45 s rounds up", { 0x04, 0x06, 0x15, 0x10, 0x59, 0x45 }, { 0x04, 0x06, 0x15, 0x11, 0x00, 0x00 } },
		{ "29 s rounds down", { 0x04, 0x06, 0x15, 0x10, 0x59, 0x29 }, { 0x04, 0x06, 0x15, 0x10, 0x59, 0x00 } },
	};

	for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
		uint32_t elapsed_ms;

		rtc_freeze();
		rtc_write_time(&cases[i].from, 2);
		rtc_start_from(NEAR_UPDATE_COUNTER);
		RTC_CTRL_REG = RTC_CTRL_REG_STOP_RTC_RUNNING | RTC_CTRL_REG_ROUND_30S;
		test_check("ROUND_30S reads 1 before the update", RTC_CTRL_REG & RTC_CTRL_REG_ROUND_30S);
		bool is_updated = rtc_wait_update(NEAR_UPDATE_TIMEOUT_MS, &elapsed_ms);
		test_check(cases[i].name, is_updated && rtc_is_time(&cases[i].to));
		test_eq_u32("ROUND_30S cleared", 0, RTC_CTRL_REG & RTC_CTRL_REG_ROUND_30S);
	}
	rtc_freeze();
}

int main(void) {
	test_start("RTC test");
	test_reset();
	test_counting();
	test_calendar();
	test_busy();
	test_periodic_interrupt();
	test_alarm();
	test_round();
	return test_finish();
}
