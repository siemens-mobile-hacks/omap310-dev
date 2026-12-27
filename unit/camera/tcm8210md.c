#include <omap.h>
#include <camera/TCM8210MD.h>
#include <stopwatch.h>

#include "tcm8210md.h"

/* SPRU681B sections 2.4, 2.7.12 and 2.7.13: PSC = 0 and SCLL = SCLH = 54 give 100 kHz from the 12-MHz MPUXOR_CK. */
#define SCL_TIME				54
#define TIMEOUT_US				5000
/* TCM8210MD (A) power on sequence: commands are taken 2000 EXTCLK cycles (167 us at 12 MHz) after RESET. */
#define RESET_DELAY_US			1000
/* SPRS197D Table 2-3 and the SX1 MAIN diagram sheet 3: UWIRE.CS3 (mode 1) drives A_CAMERA_ON, KB.C[6] (mode 2) too. */
#define CAMERA_ON_UWIRE_CS3		1
#define CAMERA_ON_KB_C6			2
#define KB_C6					BIT(6)

void module_i2c_enable(void) {
	I2C_PSC = 0;
	I2C_SCLL = SCL_TIME;
	I2C_SCLH = SCL_TIME;
	I2C_CON = I2C_CON_I2C_EN;
	I2C_IE = I2C_IE_ARDY_IE | I2C_IE_NACK_IE;
}

void module_i2c_disable(void) {
	I2C_CON = 0;
	I2C_IE = 0;
}

/* Waits until one of @flags in I2C_STAT is set, or with @is_set false until all are clear. */
static bool module_wait_i2c_stat(uint16_t flags, bool is_set) {
	stopwatch_t start = stopwatch_get();

	while (((I2C_STAT & flags) != 0) != is_set) {
		if (stopwatch_elapsed_us(start) >= TIMEOUT_US)
			return false;
	}
	return true;
}

/*
 * SPRU681B Table 7 and section 2.7.3: ARDY ends an access the target acknowledged, NACK the others; I2C_IV reports
 * the enabled one and clears it. After NACK the bus stays busy until STP frees it.
 */
static bool module_wait_ardy(void) {
	if (!module_wait_i2c_stat(I2C_STAT_ARDY | I2C_STAT_NACK, true))
		return false;
	bool is_acked = (I2C_IV & I2C_IV_INTCODE) == I2C_IV_INTCODE_ARDY;
	if (!is_acked) {
		I2C_CON |= I2C_CON_STP;
		module_wait_i2c_stat(I2C_STAT_BB, false);
	}
	return is_acked;
}

static void module_start_transfer(uint16_t count, uint16_t con) {
	I2C_SA = TCM8210MD_I2C_ADDR;
	I2C_CNT = count;
	I2C_CON = I2C_CON_I2C_EN | I2C_CON_MST | I2C_CON_STT | con;
}

/* TCM8210MD (A) control I/F: a write sends the sub address and the data. */
bool module_write(uint8_t reg, uint8_t value) {
	I2C_DATA = reg | (value << 8);
	module_start_transfer(2, I2C_CON_TRX | I2C_CON_STP);
	return module_wait_ardy();
}

/* TCM8210MD (A) control I/F: a read sends the sub address, then restarts as a receiver. */
bool module_read(uint8_t reg, uint8_t *value) {
	MMIO8(&I2C_DATA) = reg;
	module_start_transfer(1, I2C_CON_TRX);
	if (!module_wait_ardy())
		return false;
	module_start_transfer(1, I2C_CON_STP);
	if (!module_wait_i2c_stat(I2C_STAT_RRDY, true))
		return false;
	*value = I2C_DATA;
	return module_wait_ardy();
}

static void module_set_power_mux(uint32_t mode) {
	CONFIG_FUNC_MUX_CTRL_8 = (CONFIG_FUNC_MUX_CTRL_8 & ~CONFIG_FUNC_MUX_CTRL_8_CONF_WIRE_NSCS3_R) |
		(mode << CONFIG_FUNC_MUX_CTRL_8_CONF_WIRE_NSCS3_R_SHIFT);
}

void module_wait_after_reset(void) {
	stopwatch_t start = stopwatch_get();

	while (stopwatch_elapsed_us(start) < RESET_DELAY_US);
}

/* SPRU684 Tables 4 and 8: CAM.EXCLK runs at 12 MHz, CAM.RSTZ goes high once the clock runs. */
void module_start(void) {
	CAMERA_CTRLCLOCK = CAMERA_CTRLCLOCK_MCLK_EN | CAMERA_CTRLCLOCK_CAMEXCLK_EN;
	CAMERA_GPIO = CAMERA_GPIO_CAM_RST;
	module_wait_after_reset();
}

/* The SX1 Symbian camera driver: UWIRE.CS3, inactive high after reset (SPRU686 Table 6), switches the LDO on. */
void module_power_on(void) {
	module_set_power_mux(CAMERA_ON_UWIRE_CS3);
	module_wait_after_reset();
}

/* The SX1 Symbian camera driver: KB.C[6] with its column low switches the LDO off. */
void module_power_off(void) {
	MPUIO_KBC_REG &= ~KB_C6;
	module_set_power_mux(CAMERA_ON_KB_C6);
}
