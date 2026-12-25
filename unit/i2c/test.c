#include <omap.h>
#include <pmic/D0951BA.h>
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
/* A start condition and the address byte with its acknowledge bit; a data byte with its acknowledge bit. */
#define ADDRESS_BITS			(1 + 9)
#define BYTE_BITS				9
#define STOP_BITS				1
/* I2C specification 2.1 Table 2: the 7-bit addresses 1111 1XX are reserved, no target answers 0x7F. */
#define ABSENT_ADDRESS			0x7F
#define TIMEOUT_US				5000
#define DMA_CH					0
/* SPRU681B section 2.7.7: the FIFO holds two 16-bit words. */
#define FIFO_WORDS				2
#define TX_WORDS				(FIFO_WORDS + 1)

static uint16_t tx_words[TX_WORDS];

#ifdef BOARD_SOFIA_TYPE_D0951BA
/*
 * SX1 service manual L2.5e section 5.6: after power-on SOF_VDD_IO, SDRAM, FLASH and MEM are on; the SX1 reads POWER1
 * as 0xD2 (U-Boot over JTAG).
 */
#define SOFIA_POWER1_RESET		(D0951BA_POWER1_MEM | D0951BA_POWER1_VIBRA | D0951BA_POWER1_RAM | D0951BA_POWER1_AUX)
/* A backlight level the SX1 firmware also uses (linux-on-sx1 t-hal); BACKLIGHT reads it back (QTopia kernel). */
#define SOFIA_LEVEL				0x18

static uint16_t rx_word;
#endif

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

#ifdef BOARD_SOFIA_TYPE_D0951BA
/* Starts a master transfer of @count bytes to Sofia; @con adds TRX and STP. */
static void sofia_start(uint16_t count, uint16_t con) {
	I2C_SA = D0951BA_I2C_ADDR;
	I2C_CNT = count;
	I2C_CON = I2C_CON_I2C_EN | I2C_CON_MST | I2C_CON_STT | con;
}

/* SPRU681B Table 7: ARDY ends a register access; reading I2C_IV clears it. */
static bool sofia_wait_ardy(stopwatch_t start, uint32_t *elapsed_us) {
	if (!i2c_wait_stat(I2C_STAT_ARDY, I2C_STAT_ARDY, start, elapsed_us))
		return false;
	return (I2C_IV & I2C_IV_INTCODE) == I2C_IV_INTCODE_ARDY;
}

/* Writes the register number without a stop, so the next transfer restarts (SPRU681B Table 16). */
static bool sofia_select(uint8_t reg) {
	uint32_t elapsed_us = 0;

	MMIO8(&I2C_DATA) = reg;
	stopwatch_t start = stopwatch_get();
	sofia_start(1, I2C_CON_TRX);
	return sofia_wait_ardy(start, &elapsed_us);
}

/* SPRU681B section 2.7.7: the register number and the value go into I2C_DATA as one word. */
static bool sofia_write(uint8_t reg, uint8_t value) {
	uint32_t elapsed_us = 0;

	I2C_DATA = reg | (value << 8);
	stopwatch_t start = stopwatch_get();
	sofia_start(2, I2C_CON_TRX | I2C_CON_STP);
	return sofia_wait_ardy(start, &elapsed_us);
}

static bool sofia_read(uint8_t reg, uint16_t *data) {
	uint32_t elapsed_us = 0;

	if (!sofia_select(reg))
		return false;
	stopwatch_t start = stopwatch_get();
	sofia_start(1, I2C_CON_STP);
	if (!i2c_wait_stat(I2C_STAT_RRDY, I2C_STAT_RRDY, start, &elapsed_us))
		return false;
	*data = I2C_DATA;
	return sofia_wait_ardy(start, &elapsed_us);
}

/*
 * SPRU681B Tables 7 and 16: a transfer without STP sets ARDY once DCOUNT bytes are sent and keeps the bus; STT then
 * restarts as a receiver. SPRU681B sections 2.7.3 and 2.7.7: the single received byte reads in the low byte with SBD,
 * and with STP ARDY follows the stop once the FIFO is read.
 */
static void test_register_read(void) {
	test_category("Sofia register read");
	uint32_t elapsed_us = 0;

	i2c_enable();
	I2C_IE = I2C_IE_ARDY_IE;
	MMIO8(&I2C_DATA) = D0951BA_POWER1;
	stopwatch_t start = stopwatch_get();
	sofia_start(1, I2C_CON_TRX);
	test_check("ARDY after the register number", i2c_wait_stat(I2C_STAT_ARDY, I2C_STAT_ARDY, start, &elapsed_us));
	test_check("after the address and one byte", elapsed_us >= (ADDRESS_BITS + BYTE_BITS) * BIT_US);
	test_check("bus kept without STP", I2C_STAT & I2C_STAT_BB);
	test_eq_u32("IV reports ARDY", I2C_IV_INTCODE_ARDY, I2C_IV & I2C_IV_INTCODE);

	start = stopwatch_get();
	sofia_start(1, I2C_CON_STP);
	test_check("RRDY", i2c_wait_stat(I2C_STAT_RRDY, I2C_STAT_RRDY, start, &elapsed_us));
	test_check("after the restart, the address and one byte", elapsed_us >= (ADDRESS_BITS + BYTE_BITS) * BIT_US);
	uint16_t data = I2C_DATA;
	test_eq_u32("POWER1 after power-on", SOFIA_POWER1_RESET, data);
	test_check("SBD", I2C_STAT & I2C_STAT_SBD);
	test_check("ARDY after the stop", i2c_wait_stat(I2C_STAT_ARDY, I2C_STAT_ARDY, start, &elapsed_us));
	test_eq_u32("bus free", 0, I2C_STAT & I2C_STAT_BB);
	test_eq_u32("IV reports ARDY", I2C_IV_INTCODE_ARDY, I2C_IV & I2C_IV_INTCODE);
	test_eq_u32("ARDY code clears SBD", 0, I2C_STAT & I2C_STAT_SBD);
	i2c_disable();
}

/* SPRU681B section 2.7.8: BE = 0 sends I2C_DATA[7:0] first, BE = 1 sends I2C_DATA[15:8] first. */
static void test_register_write(void) {
	test_category("Sofia register write");
	uint16_t data = 0;

	i2c_enable();
	I2C_IE = I2C_IE_ARDY_IE;
	test_check("little-endian word written", sofia_write(D0951BA_BACKLIGHT, SOFIA_LEVEL));
	test_check("read back", sofia_read(D0951BA_BACKLIGHT, &data));
	test_eq_u32("BACKLIGHT", SOFIA_LEVEL, data);

	I2C_CON = I2C_CON_I2C_EN | I2C_CON_BE;
	I2C_DATA = D0951BA_BACKLIGHT << 8;
	stopwatch_t start = stopwatch_get();
	uint32_t elapsed_us = 0;
	sofia_start(2, I2C_CON_TRX | I2C_CON_STP | I2C_CON_BE);
	test_check("big-endian word written", sofia_wait_ardy(start, &elapsed_us));
	test_check("after the address, two bytes and the stop",
		elapsed_us >= (ADDRESS_BITS + 2 * BYTE_BITS + STOP_BITS) * BIT_US);
	I2C_CON = I2C_CON_I2C_EN;
	test_check("read back", sofia_read(D0951BA_BACKLIGHT, &data));
	test_eq_u32("BACKLIGHT cleared", 0, data);
	i2c_disable();
}

/*
 * SPRU681B section 2.7.3: with an empty FIFO and DCOUNT left the transmitter sets XUDF after the address and holds
 * the bus; writing I2C_DATA clears XUDF and the transfer goes on.
 */
static void test_transmit_underflow(void) {
	test_category("Transmit underflow");
	uint32_t elapsed_us = 0;

	i2c_enable();
	I2C_IE = I2C_IE_ARDY_IE;
	stopwatch_t start = stopwatch_get();
	sofia_start(2, I2C_CON_TRX | I2C_CON_STP);
	test_check("XUDF", i2c_wait_stat(I2C_STAT_XUDF, I2C_STAT_XUDF, start, &elapsed_us));
	test_check("after the address", elapsed_us >= ADDRESS_BITS * BIT_US);
	test_check("bus held", I2C_STAT & I2C_STAT_BB);

	I2C_DATA = D0951BA_KEYLIGHT;
	test_eq_u32("data write clears XUDF", 0, I2C_STAT & I2C_STAT_XUDF);
	test_check("transfer ends", sofia_wait_ardy(start, &elapsed_us));
	i2c_disable();
}

/*
 * SPRU681B section 2.7.8 (STP) and Table 15: a stop requested while the transmitter waits for data comes once DCOUNT
 * passes 0. Section 2.7.3: the transmitter keeps asking for the data (XRDY) meanwhile.
 */
static void test_stop_during_underflow(void) {
	test_category("Stop requested during an underflow");
	uint32_t elapsed_us = 0;
	uint16_t data = 0;

	i2c_enable();
	I2C_IE = I2C_IE_ARDY_IE;
	stopwatch_t start = stopwatch_get();
	sofia_start(2, I2C_CON_TRX);
	test_check("XUDF", i2c_wait_stat(I2C_STAT_XUDF, I2C_STAT_XUDF, start, &elapsed_us));
	I2C_CON |= I2C_CON_STP;
	test_check("bus still held", I2C_STAT & I2C_STAT_BB);
	test_check("XRDY", I2C_STAT & I2C_STAT_XRDY);

	start = stopwatch_get();
	I2C_DATA = D0951BA_KEYLIGHT | (SOFIA_LEVEL << 8);
	test_check("transfer ends", sofia_wait_ardy(start, &elapsed_us));
	test_eq_u32("bus free after the stop", 0, I2C_STAT & I2C_STAT_BB);
	test_check("read back", sofia_read(D0951BA_KEYLIGHT, &data));
	test_eq_u32("KEYLIGHT written", SOFIA_LEVEL, data);
	i2c_disable();
}

/* SPRU674 section 3.1.3: a request of the receive channel moves one word from I2C_DATA. */
static void i2c_start_rx_dma(void) {
	uint32_t from = (uint32_t) &I2C_DATA;
	uint32_t to = (uint32_t) &rx_word;

	DMA_CSDP(DMA_CH) = DMA_CSDP_DATA_TYPE_S16 | DMA_CSDP_SRC_TIPB | DMA_CSDP_DST_EMIFF;
	DMA_CSSA_L(DMA_CH) = from;
	DMA_CSSA_U(DMA_CH) = from >> 16;
	DMA_CDSA_L(DMA_CH) = to;
	DMA_CDSA_U(DMA_CH) = to >> 16;
	DMA_CEN(DMA_CH) = 1;
	DMA_CFN(DMA_CH) = 1;
	DMA_CICR(DMA_CH) = DMA_CICR_BLOCK_IE;
	DMA_CCR(DMA_CH) = DMA_CCR_SRC_AMODE_CONSTANT | DMA_CCR_DST_AMODE_POST_INC | DMA_CCR_SYNC_I2C_RX | DMA_CCR_EN;
}

/* SPRU681B sections 2.6 and 2.7.5: RDMA_EN masks the RRDY interrupt and turns RRDY into a receive DMA request. */
static void test_rx_dma_request(void) {
	test_category("DMA receive request");
	uint32_t elapsed_us = 0;

	i2c_enable();
	I2C_IE = I2C_IE_ARDY_IE | I2C_IE_RRDY_IE;
	test_check("register selected", sofia_select(D0951BA_POWER1));
	I2C_BUF = I2C_BUF_RDMA_EN;
	test_eq_u32("RDMA_EN clears RRDY_IE", 0, I2C_IE & I2C_IE_RRDY_IE);
	rx_word = ~0;
	i2c_start_rx_dma();
	stopwatch_t start = stopwatch_get();
	sofia_start(1, I2C_CON_STP);
	test_check("ARDY after the DMA read", sofia_wait_ardy(start, &elapsed_us));
	test_check("block moved", DMA_CSR(DMA_CH) & DMA_CSR_BLOCK);
	test_eq_u32("POWER1 in memory", SOFIA_POWER1_RESET, rx_word);
	DMA_CCR(DMA_CH) = 0;
	i2c_disable();
}
#endif

int main(void) {
	test_start("I2C test");
	test_reset_values();
	test_address_nack();
	test_disable_resets_status();
	test_tx_dma_request();
#ifdef BOARD_SOFIA_TYPE_D0951BA
	test_register_read();
	test_register_write();
	test_transmit_underflow();
	test_stop_during_underflow();
	test_rx_dma_request();
#else
	test_skip("Sofia transfers", "no Sofia on the board I2C bus");
#endif
	return test_finish();
}
