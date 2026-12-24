#include <omap.h>
#include <stopwatch.h>

#include "test.h"

#define I2C_LINE				(1U << (I2C_IRQ - IRQ_L2(0)))
/* SPRS197D Table 3-24: I2C_REV reads 0x0011. */
#define REVISION				0x11
/* SPRU681B section 2.7.10: I2C_SA resets to all ones. */
#define SA_RESET				I2C_SA_SA
/*
 * SPRU681B sections 2.4, 2.7.12 and 2.7.13: with PSC = 0 ICLK is the 12-MHz MPUXOR_CK, and SCL stays low for
 * SCLL + 6 and high for SCLH + 6 ICLK periods: 54 + 6 + 54 + 6 = 120 periods, 10 us per bit (100 kHz).
 * SPRZ016F I2C_3: a master uses PSC = 0.
 */
#define SCL_TIME				54
#define BIT_US					10
/* A start condition and the address byte with its acknowledge bit. */
#define ADDRESS_BITS			(1 + 9)
#define STOP_BITS				1
/* I2C specification 2.1 Table 2: the 7-bit addresses 1111 1XX are reserved, no target answers 0x7F. */
#define ABSENT_ADDRESS			0x7F
#define TIMEOUT_US				5000
#define DMA_CH					0
/* SPRU681B section 2.7.7: the FIFO holds two 16-bit words. */
#define FIFO_WORDS				2
#define TX_WORDS				(FIFO_WORDS + 1)

static uint16_t tx_words[TX_WORDS];

static void i2c_enable(void) {
	I2C_PSC = 0;
	I2C_SCLL = SCL_TIME;
	I2C_SCLH = SCL_TIME;
	I2C_CON = I2C_CON_I2C_EN;
}

static void i2c_disable(void) {
	I2C_CON = 0;
	I2C_IE = 0;
	I2C_BUF = 0;
}

/* Waits until @flag in I2C_STAT reads @value; @elapsed_us is the time since @start. */
static bool i2c_wait_stat(uint16_t flag, uint16_t value, stopwatch_t start, uint32_t *elapsed_us) {
	while ((I2C_STAT & flag) != value) {
		if (stopwatch_elapsed_us(start) >= TIMEOUT_US)
			return false;
	}
	*elapsed_us = stopwatch_elapsed_us(start);
	return true;
}

static void test_reset_values(void) {
	test_category("Reset values");
	test_eq_u32("REV", REVISION, I2C_REV & I2C_REV_REV);
	test_eq_u32("SA", SA_RESET, I2C_SA);
	test_eq_u32("CON", 0, I2C_CON);
	test_eq_u32("STAT", 0, I2C_STAT);
	test_eq_u32("IE", 0, I2C_IE);
}

/*
 * SPRU681B sections 2.7.3 and 2.7.4: an address nobody acknowledges sets NACK after the start condition and the
 * address byte. I2C_IV reports and clears it; the bus stays busy until STP releases it (section 2.7.3, NACK).
 */
static void test_address_nack(void) {
	test_category("Address not acknowledged");
	uint32_t elapsed_us = 0;

	i2c_enable();
	I2C_IE = I2C_IE_NACK_IE | I2C_IE_ARDY_IE;
	I2C_SA = ABSENT_ADDRESS;
	I2C_CNT = 1;
	IH_ITR(IH2) = ~I2C_LINE;
	stopwatch_t start = stopwatch_get();
	I2C_CON = I2C_CON_I2C_EN | I2C_CON_MST | I2C_CON_TRX | I2C_CON_STT | I2C_CON_STP;
	test_check("bus busy", I2C_STAT & I2C_STAT_BB);
	test_check("NACK", i2c_wait_stat(I2C_STAT_NACK, I2C_STAT_NACK, start, &elapsed_us));
	test_check("after the start condition and the address byte", elapsed_us >= ADDRESS_BITS * BIT_US);
	test_check("interrupt in IH2", test_wait_for_flag(&IH_ITR(IH2), I2C_LINE, 1));

	test_eq_u32("IV reports NACK", I2C_IV_INTCODE_NACK, I2C_IV & I2C_IV_INTCODE);
	test_eq_u32("IV read clears NACK", 0, I2C_STAT & I2C_STAT_NACK);
	test_eq_u32("no other interrupt", I2C_IV_INTCODE_NONE, I2C_IV & I2C_IV_INTCODE);
	test_check("bus still busy", I2C_STAT & I2C_STAT_BB);

	start = stopwatch_get();
	I2C_CON |= I2C_CON_STP;
	test_check("STP frees the bus", i2c_wait_stat(I2C_STAT_BB, 0, start, &elapsed_us));
	test_check("after the stop condition", elapsed_us >= STOP_BITS * BIT_US);
	test_eq_u32("stop ends master mode", 0, I2C_CON & (I2C_CON_MST | I2C_CON_STT | I2C_CON_STP));
	test_eq_u32("no ARDY", 0, I2C_STAT & I2C_STAT_ARDY);
	test_eq_u32("DCOUNT reads the initial value after the stop", 1, I2C_CNT);
	i2c_disable();
	IH_ITR(IH2) = ~I2C_LINE;
}

/* SPRU681B section 2.7.8: I2C_EN = 0 resets the controller and returns every status bit to its default. */
static void test_disable_resets_status(void) {
	test_category("I2C_EN reset");
	uint32_t elapsed_us = 0;

	i2c_enable();
	I2C_SA = ABSENT_ADDRESS;
	I2C_CNT = 1;
	stopwatch_t start = stopwatch_get();
	I2C_CON = I2C_CON_I2C_EN | I2C_CON_MST | I2C_CON_TRX | I2C_CON_STT | I2C_CON_STP;
	test_check("NACK", i2c_wait_stat(I2C_STAT_NACK, I2C_STAT_NACK, start, &elapsed_us));
	I2C_CON = 0;
	test_eq_u32("status cleared", 0, I2C_STAT);
	i2c_disable();
}

/* SPRU674 section 3.1.3: without FS every DMA request moves one element into I2C_DATA. */
static void i2c_start_tx_dma(void) {
	uint32_t from = (uint32_t) tx_words;
	uint32_t to = (uint32_t) &I2C_DATA;

	DMA_CSDP(DMA_CH) = DMA_CSDP_DATA_TYPE_S16 | DMA_CSDP_SRC_EMIFF | DMA_CSDP_DST_TIPB;
	DMA_CSSA_L(DMA_CH) = from;
	DMA_CSSA_U(DMA_CH) = from >> 16;
	DMA_CDSA_L(DMA_CH) = to;
	DMA_CDSA_U(DMA_CH) = to >> 16;
	DMA_CEN(DMA_CH) = TX_WORDS;
	DMA_CFN(DMA_CH) = 1;
	DMA_CICR(DMA_CH) = DMA_CICR_FRAME_IE | DMA_CICR_BLOCK_IE;
	DMA_CCR(DMA_CH) = DMA_CCR_SRC_AMODE_POST_INC | DMA_CCR_DST_AMODE_CONSTANT | DMA_CCR_SYNC_I2C_TX | DMA_CCR_EN;
}

/*
 * SPRU681B sections 2.6, 2.7.3 and 2.7.5: XDMA_EN masks the XRDY interrupt and turns XRDY into a DMA request for every
 * word the master transmitter needs. Before the start the FIFO takes two words, so a third waits.
 */
static void test_tx_dma_request(void) {
	test_category("DMA transmit request");

	i2c_enable();
	I2C_IE = I2C_IE_XRDY_IE;
	I2C_BUF = I2C_BUF_XDMA_EN;
	test_eq_u32("XDMA_EN clears XRDY_IE", 0, I2C_IE & I2C_IE_XRDY_IE);
	I2C_SA = ABSENT_ADDRESS;
	I2C_CNT = TX_WORDS * 2;
	i2c_start_tx_dma();
	I2C_CON = I2C_CON_I2C_EN | I2C_CON_MST | I2C_CON_TRX;

	stopwatch_t start = stopwatch_get();
	while (stopwatch_elapsed_us(start) < BIT_US);
	test_eq_u32("FIFO full", 0, I2C_STAT & I2C_STAT_XRDY);
	test_eq_u32("third word waits", 0, DMA_CSR(DMA_CH) & (DMA_CSR_FRAME | DMA_CSR_BLOCK));
	test_eq_u32("channel still enabled", DMA_CCR_EN, DMA_CCR(DMA_CH) & DMA_CCR_EN);

	DMA_CCR(DMA_CH) = 0;
	i2c_disable();
}

int main(void) {
	test_start("I2C test");
	test_reset_values();
	test_address_nack();
	test_disable_resets_status();
	test_tx_dma_request();
	return test_finish();
}
