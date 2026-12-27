#include <omap.h>
#include <camera/TCM8210MD.h>
#include <stopwatch.h>

#include "test.h"
#include "tcm8210md.h"

/* TCM8210MD (A) internal register table: VNUM = 3, CONT resets to 0x9A. */
#define VERSION_RESET			0x30
#define CONTRAST_RESET			0x9A
#define CONTRAST_VALUE			0x55

#ifdef BOARD_CAMERA_MODULE_TYPE_TCM8210MD
/* The SX1 boots with the A_CAMERA_ON pad in mode 0, which drives nothing: the LDO stays off. */
static void test_unpowered(void) {
	test_category("Unpowered module");
	uint8_t value = 0;

	module_start();
	module_i2c_enable();
	test_check("no answer with clock and reset released", !module_read(TCM8210MD_VERSION, &value));
	module_i2c_disable();
}

/* TCM8210MD (A) internal register table: VERSION holds VNUM; the other registers start from the ROM data. */
static void test_power_on(void) {
	test_category("Power on");
	uint8_t value = 0;

	module_power_on();
	module_i2c_enable();
	test_check("VERSION read", module_read(TCM8210MD_VERSION, &value));
	test_eq_u32("VERSION", VERSION_RESET, value);
	test_check("CONTRAST read", module_read(TCM8210MD_CONTRAST, &value));
	test_eq_u32("CONTRAST after power-up", CONTRAST_RESET, value);
	module_i2c_disable();
}

/* TCM8210MD (A) internal register table: SRST resets the registers; the RESET pin does the same. */
static void test_resets(void) {
	test_category("Software and pin reset");
	uint8_t value = 0;

	module_i2c_enable();
	test_check("CONTRAST written", module_write(TCM8210MD_CONTRAST, CONTRAST_VALUE));
	test_check("CONTRAST read back", module_read(TCM8210MD_CONTRAST, &value) && value == CONTRAST_VALUE);
	test_check("SRST written", module_write(TCM8210MD_POWER, TCM8210MD_POWER_SRST));
	test_check("CONTRAST read", module_read(TCM8210MD_CONTRAST, &value));
	test_eq_u32("CONTRAST after SRST", CONTRAST_RESET, value);

	test_check("CONTRAST written again", module_write(TCM8210MD_CONTRAST, CONTRAST_VALUE));
	CAMERA_GPIO = 0;
	test_check("no answer in reset", !module_read(TCM8210MD_CONTRAST, &value));
	CAMERA_GPIO = CAMERA_GPIO_CAM_RST;
	module_wait_after_reset();
	test_check("CONTRAST read", module_read(TCM8210MD_CONTRAST, &value));
	test_eq_u32("CONTRAST after RESET", CONTRAST_RESET, value);
	module_i2c_disable();
}

static void test_power_off(void) {
	test_category("Power off");
	uint8_t value = 0;

	module_power_off();
	module_i2c_enable();
	test_check("no answer with clock and reset released", !module_read(TCM8210MD_VERSION, &value));
	module_i2c_disable();
	CAMERA_GPIO = 0;
	CAMERA_CTRLCLOCK = 0;
}
#endif

int main(void) {
	test_start("Camera module test");
#ifdef BOARD_CAMERA_MODULE_TYPE_TCM8210MD
	test_unpowered();
	test_power_on();
	test_resets();
	test_power_off();
#else
	test_skip("TCM8210MD", "the board has no TCM8210MD camera module");
#endif
	return test_finish();
}
