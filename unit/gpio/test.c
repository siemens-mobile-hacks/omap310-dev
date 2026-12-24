#include <omap.h>

#include "test.h"

/* GPIO14 drives IPC_ACTIVE to the modem on the SX1, so nothing outside drives the pin. */
#define PIN						14
#define PIN_BIT					(1U << PIN)
#define GPIO_LINE				(1U << GPIO_IRQ)
#define TIMEOUT_MS				10
/* SPRU679A Tables 2-8 */
#define REGISTER_RESET			0xFFFF

static void gpio_clear_requests(void) {
	GPIO_INTERRUPT_STATUS_REG = REGISTER_RESET;
	IH_ITR(IH1) = ~GPIO_LINE;
}

/*
 * The pin drives high, then turns into an input that its pulldown pulls low: CONF_PDEN_GPIO_14_R keeps its reset
 * value 0, which enables the pulldown (SPRU671 Table 96). SPRU679A Table 5: a 0 in INTERRUPT_CONTROL_REG requests
 * an interrupt on a high-to-low transition.
 */
static bool gpio_drop_pin(void) {
	GPIO_DATA_OUTPUT_REG |= PIN_BIT;
	GPIO_DIRECTION_CONTROL_REG &= ~PIN_BIT;
	gpio_clear_requests();
	GPIO_DIRECTION_CONTROL_REG |= PIN_BIT;
	return test_wait_for_flag(&GPIO_INTERRUPT_STATUS_REG, PIN_BIT, TIMEOUT_MS);
}

static void test_reset_values(void) {
	test_category("Reset values");
	test_eq_u32("DATA_OUTPUT_REG", REGISTER_RESET, GPIO_DATA_OUTPUT_REG);
	test_eq_u32("DIRECTION_CONTROL_REG", REGISTER_RESET, GPIO_DIRECTION_CONTROL_REG);
	test_eq_u32("INTERRUPT_CONTROL_REG", REGISTER_RESET, GPIO_INTERRUPT_CONTROL_REG);
	test_eq_u32("INTERRUPT_MASK_REG", REGISTER_RESET, GPIO_INTERRUPT_MASK_REG);
	/* A pin that is high when the GPIO clock starts makes a rising edge, so only the bit of PIN is known. */
	test_eq_u32("INTERRUPT_STATUS_REG", 0, GPIO_INTERRUPT_STATUS_REG & PIN_BIT);
	test_eq_u32("PIN_CONTROL_REG", REGISTER_RESET, GPIO_PIN_CONTROL_REG);
}

static void test_interrupt(void) {
	test_category("Interrupt on a falling edge");
	GPIO_INTERRUPT_CONTROL_REG &= ~PIN_BIT;
	GPIO_INTERRUPT_MASK_REG &= ~PIN_BIT;
	test_check("INTERRUPT_STATUS_REG", gpio_drop_pin());
	test_check("request in IH1", IH_ITR(IH1) & GPIO_LINE);

	GPIO_INTERRUPT_STATUS_REG = PIN_BIT;
	test_eq_u32("writing 1 clears the status", 0, GPIO_INTERRUPT_STATUS_REG & PIN_BIT);
	GPIO_INTERRUPT_MASK_REG |= PIN_BIT;
}

/* SPRU671 Table 87: multiplexer value 001 gives the pin to KB.R[6], so the GPIO no longer sees it. */
static void test_multiplexing(void) {
	test_category("Pin multiplexing");
	uint32_t mux = CONFIG_FUNC_MUX_CTRL_6;
	CONFIG_FUNC_MUX_CTRL_6 = (mux & ~CONFIG_FUNC_MUX_CTRL_6_CONF_GPIO_14_R) |
		(1 << CONFIG_FUNC_MUX_CTRL_6_CONF_GPIO_14_R_SHIFT);
	test_check("no edge while the pin carries KB.R[6]", !gpio_drop_pin());

	/* SPRU671 section 14.2: in compatibility mode the multiplexer field has no effect. */
	CONFIG_COMP_MODE_CTRL_0 = 0;
	test_check("edge in compatibility mode", gpio_drop_pin());
	CONFIG_COMP_MODE_CTRL_0 = CONFIG_COMP_MODE_CTRL_0_CONF_COMPATIBILITY_R_NATIVE_MODE;
	CONFIG_FUNC_MUX_CTRL_6 = mux;
}

/* SPRU679A section 1: a GPIO signals an interrupt only to the processor that PIN_CONTROL_REG assigns it to. */
static void test_pin_control(void) {
	test_category("Pin control");
	gpio_clear_requests();
	GPIO_PIN_CONTROL_REG &= ~PIN_BIT;
	test_check("no edge on a DSP pin", !gpio_drop_pin());
	GPIO_PIN_CONTROL_REG |= PIN_BIT;
}

#ifdef BOARD_GPIO_INPUTS_DTR_BOOTHOLD
/* DTR_BOOTHOLD is GPIO4 on the board; it rises to its fixed level once the GPIO stops driving it low. */
static void test_rising_edge(void) {
	test_category("Interrupt on a rising edge");
	uint32_t pin = 1U << 4;
	GPIO_INTERRUPT_CONTROL_REG |= pin;
	GPIO_DATA_OUTPUT_REG &= ~pin;
	GPIO_DIRECTION_CONTROL_REG &= ~pin;
	GPIO_INTERRUPT_STATUS_REG = pin;
	GPIO_DIRECTION_CONTROL_REG |= pin;
	test_check("INTERRUPT_STATUS_REG", test_wait_for_flag(&GPIO_INTERRUPT_STATUS_REG, pin, TIMEOUT_MS));
	test_eq_u32("input reads DTR_BOOTHOLD", pin, GPIO_DATA_INPUT_REG & pin);
}
#endif

int main(void) {
	test_start("GPIO test");
	test_reset_values();
	test_interrupt();
	test_multiplexing();
	test_pin_control();
#ifdef BOARD_GPIO_INPUTS_DTR_BOOTHOLD
	test_rising_edge();
#else
	test_skip("Interrupt on a rising edge", "no fixed board input on a GPIO");
#endif
	return test_finish();
}
