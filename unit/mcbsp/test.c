#include <omap.h>
#include <stopwatch.h>

#include "test.h"

/* SPRU592E Figure 12-6: SRGR1.CLKGDV and SRGR2.CLKSM reset to 1, the other control registers to 0. */
#define SRGR1_RESET				0x0001
#define SRGR2_RESET				0x2000
/* SPRS197D Table 2-3: MCBSP3.CLKX is mode 1 of W16. */
#define W16_MCBSP3_CLKX			1

#define FRAME_CYCLES			32
#define CLKG_FREQ				1000000
#define TIMED_FRAMES			100
/* A frame sync every 8 cycles interrupts a word of 16 bits. */
#define SHORT_FRAME_CYCLES		8
#define TIMEOUT_MS				10

/* SX1 MMI diagram sheet 3: GPIO2 (OSC_EN) enables the oscillator Z3000 (SG-310, 18.359 MHz) on MCBSP1.CLKS. */
#define OSC_EN_BIT				BIT(2)
#define OSC_FREQ				18359000
#define OSC_CLKGDV				12

#define DMA_TX_CH				1
#define DMA_RX_CH				2
#define DMA_WORDS				16
#define DMA_BLOCKS				3
#define DMA_I2S_CH				8
#define I2S_BLOCK_WORDS			2048
#define I2S_BLOCK_LINE			BIT(DMA_CH2_CH8_IRQ)
#define WORD_BITS				16

#define MCBSP3_TX_LINE			BIT(10)
#define MCBSP3_RX_LINE			BIT(11)

static uint16_t tx_block[DMA_WORDS] __attribute__((aligned(16)));
static uint16_t i2s_block[I2S_BLOCK_WORDS] __attribute__((aligned(16)));
static uint16_t rx_blocks[DMA_WORDS * DMA_BLOCKS] __attribute__((aligned(16)));

/* SPRU678A section 2.5 and Table 22: DSPXOR_CK clocks McBSP3 and DSPPER_nRST holds it in reset. */
static void mcbsp_enable_clock(void) {
	DSP_CLKM_DSP_IDLECT2 |= DSP_CLKM_DSP_IDLECT2_EN_XORPCK;
}

static void mcbsp_set_reset(bool is_reset) {
	if (is_reset) {
		DSP_CLKM_DSP_RSTCT2 &= ~DSP_CLKM_DSP_RSTCT2_PER_EN;
	} else {
		DSP_CLKM_DSP_RSTCT2 |= DSP_CLKM_DSP_RSTCT2_PER_EN;
	}
}

static void test_reset_values(void) {
	test_category("Reset values");
	test_eq_u32("SPCR1", 0, MCBSP_SPCR1(MCBSP3_BASE));
	test_eq_u32("SPCR2", 0, MCBSP_SPCR2(MCBSP3_BASE));
	test_eq_u32("SRGR1", SRGR1_RESET, MCBSP_SRGR1(MCBSP3_BASE));
	test_eq_u32("SRGR2", SRGR2_RESET, MCBSP_SRGR2(MCBSP3_BASE));
	test_eq_u32("PCR0", 0, MCBSP_PCR0(MCBSP3_BASE));
}

/* SPRU678A Table 22: DSPPER_nRST keeps the DSP peripherals in reset. */
static void test_peripheral_reset(void) {
	test_category("DSPPER_nRST");
	mcbsp_set_reset(true);
	MCBSP_PCR0(MCBSP3_BASE) = MCBSP_PCR0_CLKXP;
	mcbsp_set_reset(false);
	test_eq_u32("writes in reset are lost", 0, MCBSP_PCR0(MCBSP3_BASE));

	MCBSP_PCR0(MCBSP3_BASE) = MCBSP_PCR0_CLKXP;
	mcbsp_set_reset(true);
	mcbsp_set_reset(false);
	test_eq_u32("reset clears PCR0", 0, MCBSP_PCR0(MCBSP3_BASE));
}

/*
 * SPRU592E Table 9-1: with XRST = 0 and XIOEN = 1, CLKXM selects CLKX as an output driven from CLKXP or as an input
 * read from CLKXP. The W16 pulldown, enabled at reset, holds the input low.
 */
static void test_clkx_gpio(void) {
	test_category("CLKX general-purpose I/O");
	uint32_t mux = CONFIG_FUNC_MUX_CTRL_9;
	CONFIG_FUNC_MUX_CTRL_9 = (mux & ~CONFIG_FUNC_MUX_CTRL_9_CONF_MCBSP3_CLK_R) |
		(W16_MCBSP3_CLKX << CONFIG_FUNC_MUX_CTRL_9_CONF_MCBSP3_CLK_R_SHIFT);

	MCBSP_PCR0(MCBSP3_BASE) = MCBSP_PCR0_XIOEN | MCBSP_PCR0_CLKXP;
	test_eq_u32("input reads the pulled-down pin", 0, MCBSP_PCR0(MCBSP3_BASE) & MCBSP_PCR0_CLKXP);

	MCBSP_SPCR2(MCBSP3_BASE) = MCBSP_SPCR2_XRST;
	test_eq_u32("XRST = 1 restores the polarity bit", MCBSP_PCR0_CLKXP,
		MCBSP_PCR0(MCBSP3_BASE) & MCBSP_PCR0_CLKXP);

	MCBSP_SPCR2(MCBSP3_BASE) = 0;
	MCBSP_PCR0(MCBSP3_BASE) = 0;
	CONFIG_FUNC_MUX_CTRL_9 = mux;
}

static bool mcbsp_wait_for_spcr1(uint16_t flag) {
	stopwatch_t start = stopwatch_get();

	while (!(MCBSP_SPCR1(MCBSP3_BASE) & flag)) {
		if (stopwatch_elapsed_ms(start) >= TIMEOUT_MS)
			return false;
	}
	return true;
}

static bool mcbsp_wait_for_spcr2(uint16_t flag) {
	stopwatch_t start = stopwatch_get();

	while (!(MCBSP_SPCR2(MCBSP3_BASE) & flag)) {
		if (stopwatch_elapsed_ms(start) >= TIMEOUT_MS)
			return false;
	}
	return true;
}

/*
 * SPRU592E sections 3.2.3 and 7.5: with DLB = 1 the receiver takes DX, FSX and CLKX. CLKG is DSPXOR_CK (CLKIN)
 * divided by CLKGDV + 1 and frames the port every frame_cycles periods. SPRU592E section 10.4.3: the sample rate
 * generator starts first, then the transmitter and the receiver; FRST = 1 starts the frames.
 */
static void mcbsp_open_loopback(uint16_t word_length, uint16_t justification, uint32_t frame_cycles) {
	MCBSP_SPCR1(MCBSP3_BASE) = MCBSP_SPCR1_DLB | justification;
	MCBSP_SPCR2(MCBSP3_BASE) = 0;
	MCBSP_PCR0(MCBSP3_BASE) = MCBSP_PCR0_FSXM_INTERNAL | MCBSP_PCR0_CLKXM_INTERNAL;
	MCBSP_XCR1(MCBSP3_BASE) = word_length;
	MCBSP_RCR1(MCBSP3_BASE) = word_length;
	MCBSP_XCR2(MCBSP3_BASE) = 0;
	MCBSP_RCR2(MCBSP3_BASE) = 0;
	MCBSP_SRGR1(MCBSP3_BASE) = CLKIN_FREQ / CLKG_FREQ - 1;
	MCBSP_SRGR2(MCBSP3_BASE) = MCBSP_SRGR2_CLKSM_INTERNAL | MCBSP_SRGR2_FSGM | (frame_cycles - 1);
	MCBSP_SPCR2(MCBSP3_BASE) = MCBSP_SPCR2_GRST;
	MCBSP_SPCR1(MCBSP3_BASE) |= MCBSP_SPCR1_RRST;
	MCBSP_SPCR2(MCBSP3_BASE) |= MCBSP_SPCR2_XRST;
}

static void mcbsp_start_frames(void) {
	MCBSP_SPCR2(MCBSP3_BASE) |= MCBSP_SPCR2_FRST;
}

static void mcbsp_close(void) {
	MCBSP_SPCR2(MCBSP3_BASE) = 0;
	MCBSP_SPCR1(MCBSP3_BASE) = 0;
	MCBSP_PCR0(MCBSP3_BASE) = 0;
}

/* SPRU592E section 4.5 and Table 12-2 */
static void test_transmitter_flags(void) {
	const uint16_t flags = MCBSP_SPCR2_XRDY | MCBSP_SPCR2_XEMPTY;

	test_category("Transmitter flags");
	mcbsp_open_loopback(MCBSP_XCR1_XWDLEN1_BITS_16, MCBSP_SPCR1_RJUST_RIGHT_ZERO, FRAME_CYCLES);
	test_eq_u32("ready and empty after XRST = 1", MCBSP_SPCR2_XRDY, MCBSP_SPCR2(MCBSP3_BASE) & flags);

	MCBSP_DXR1(MCBSP3_BASE) = 0x1234;
	test_check("XRDY after the copy to XSR", mcbsp_wait_for_spcr2(MCBSP_SPCR2_XRDY));
	MCBSP_DXR1(MCBSP3_BASE) = 0x5678;
	test_eq_u32("both XSR and DXR loaded", MCBSP_SPCR2_XEMPTY, MCBSP_SPCR2(MCBSP3_BASE) & flags);

	mcbsp_start_frames();
	test_check("first word received", mcbsp_wait_for_spcr1(MCBSP_SPCR1_RRDY));
	test_eq_u32("first word", 0x1234, MCBSP_DRR1(MCBSP3_BASE));
	test_check("second word received", mcbsp_wait_for_spcr1(MCBSP_SPCR1_RRDY));
	test_eq_u32("second word", 0x5678, MCBSP_DRR1(MCBSP3_BASE));
	test_eq_u32("empty after the last word", MCBSP_SPCR2_XRDY, MCBSP_SPCR2(MCBSP3_BASE) & flags);
	test_check("a frame without new data", mcbsp_wait_for_spcr1(MCBSP_SPCR1_RRDY));
	test_eq_u32("repeats the last word", 0x5678, MCBSP_DRR1(MCBSP3_BASE));
	mcbsp_close();
}

/* SPRU592E does not describe this case; the sound driver of the SX1 relies on it. Not measured on hardware. */
static void test_word_written_in_reset(void) {
	test_category("Word written in reset");
	mcbsp_close();
	MCBSP_DXR1(MCBSP3_BASE) = 0x1234;
	mcbsp_open_loopback(MCBSP_XCR1_XWDLEN1_BITS_16, MCBSP_SPCR1_RJUST_RIGHT_ZERO, FRAME_CYCLES);
	test_check("XRDY after XRST = 1", mcbsp_wait_for_spcr2(MCBSP_SPCR2_XRDY));
	MCBSP_DXR1(MCBSP3_BASE) = 0x5678;

	mcbsp_start_frames();
	test_check("first word received", mcbsp_wait_for_spcr1(MCBSP_SPCR1_RRDY));
	test_eq_u32("the word written in reset", 0x1234, MCBSP_DRR1(MCBSP3_BASE));
	test_check("second word received", mcbsp_wait_for_spcr1(MCBSP_SPCR1_RRDY));
	test_eq_u32("the word written after it", 0x5678, MCBSP_DRR1(MCBSP3_BASE));
	mcbsp_close();
}

/* SPRU592E Tables 7-16 and 7-17 */
static void test_justification(void) {
	static const struct {
		const char *name;
		uint16_t word_length;
		uint16_t rjust;
		uint32_t sent;
		uint32_t received;
	} CASES[] = {
		{ "12 bits, right, zero fill", MCBSP_XCR1_XWDLEN1_BITS_12, MCBSP_SPCR1_RJUST_RIGHT_ZERO, 0xABC, 0x0ABC },
		{ "12 bits, right, sign extend", MCBSP_XCR1_XWDLEN1_BITS_12, MCBSP_SPCR1_RJUST_RIGHT_SIGN, 0xABC, 0xFFFFFABC },
		{ "12 bits, left, zero fill", MCBSP_XCR1_XWDLEN1_BITS_12, MCBSP_SPCR1_RJUST_LEFT_ZERO, 0xABC, 0xABC0 },
		{ "20 bits, right, zero fill", MCBSP_XCR1_XWDLEN1_BITS_20, MCBSP_SPCR1_RJUST_RIGHT_ZERO, 0xABCDE, 0xABCDE },
		{ "20 bits, right, sign extend", MCBSP_XCR1_XWDLEN1_BITS_20, MCBSP_SPCR1_RJUST_RIGHT_SIGN, 0xABCDE, 0xFFFABCDE },
		{ "20 bits, left, zero fill", MCBSP_XCR1_XWDLEN1_BITS_20, MCBSP_SPCR1_RJUST_LEFT_ZERO, 0xABCDE, 0xABCDE000 },
	};

	test_category("Justification");
	for (size_t i = 0; i < sizeof(CASES) / sizeof(CASES[0]); i++) {
		mcbsp_open_loopback(CASES[i].word_length, CASES[i].rjust, FRAME_CYCLES);
		MCBSP_DXR2(MCBSP3_BASE) = CASES[i].sent >> 16;
		MCBSP_DXR1(MCBSP3_BASE) = CASES[i].sent;
		mcbsp_start_frames();
		mcbsp_wait_for_spcr1(MCBSP_SPCR1_RRDY);
		uint32_t high = MCBSP_DRR2(MCBSP3_BASE);
		test_eq_u32(CASES[i].name, CASES[i].received, (high << 16) | MCBSP_DRR1(MCBSP3_BASE));
		mcbsp_close();
	}
}

/* SPRU592E sections 3.2.3 and 3.3.2: the frame period is (CLKGDV + 1) x (FPER + 1) periods of the input clock. */
static void test_frame_rate(void) {
	test_category("Frame rate");
	mcbsp_open_loopback(MCBSP_XCR1_XWDLEN1_BITS_16, MCBSP_SPCR1_RJUST_RIGHT_ZERO, FRAME_CYCLES);
	mcbsp_start_frames();
	mcbsp_wait_for_spcr1(MCBSP_SPCR1_RRDY);
	(void) MCBSP_DRR1(MCBSP3_BASE);
	stopwatch_t start = stopwatch_get();
	for (int i = 0; i < TIMED_FRAMES; i++) {
		mcbsp_wait_for_spcr1(MCBSP_SPCR1_RRDY);
		(void) MCBSP_DRR1(MCBSP3_BASE);
	}
	uint32_t elapsed_us = stopwatch_elapsed_us(start);
	uint32_t expected_us = TIMED_FRAMES * FRAME_CYCLES * (1000000 / CLKG_FREQ);
	test_check("100 frames within 1 %", elapsed_us * 100 >= expected_us * 99 && elapsed_us * 100 <= expected_us * 101);
	mcbsp_close();
}

/* SPRU592E section 4.2: DRR, RBR and RSR hold three words, then a new word replaces the one in RSR. */
static void test_receiver_overrun(void) {
	test_category("Receiver overrun");
	mcbsp_open_loopback(MCBSP_XCR1_XWDLEN1_BITS_16, MCBSP_SPCR1_RJUST_RIGHT_ZERO, FRAME_CYCLES);
	mcbsp_start_frames();
	for (uint16_t word = 1; word <= 4; word++) {
		mcbsp_wait_for_spcr2(MCBSP_SPCR2_XRDY);
		MCBSP_DXR1(MCBSP3_BASE) = word;
	}
	test_check("RFULL", mcbsp_wait_for_spcr1(MCBSP_SPCR1_RFULL));
	(void) MCBSP_DRR1(MCBSP3_BASE);
	test_eq_u32("reading DRR1 clears RFULL", 0, MCBSP_SPCR1(MCBSP3_BASE) & MCBSP_SPCR1_RFULL);
	test_check("the next word is ready", mcbsp_wait_for_spcr1(MCBSP_SPCR1_RRDY));
	mcbsp_close();
}

/* SPRU592E section 4.6 and Table 12-2: a frame sync inside a word is an error unless XFIG = 1. */
static void test_frame_sync_error(void) {
	test_category("Unexpected frame sync");
	mcbsp_open_loopback(MCBSP_XCR1_XWDLEN1_BITS_16, MCBSP_SPCR1_RJUST_RIGHT_ZERO, SHORT_FRAME_CYCLES);
	mcbsp_start_frames();
	test_check("XSYNCERR", mcbsp_wait_for_spcr2(MCBSP_SPCR2_XSYNCERR));
	MCBSP_SPCR2(MCBSP3_BASE) &= ~MCBSP_SPCR2_XRST;
	test_eq_u32("XRST = 0 clears it", 0, MCBSP_SPCR2(MCBSP3_BASE) & MCBSP_SPCR2_XSYNCERR);
	mcbsp_close();

	mcbsp_open_loopback(MCBSP_XCR1_XWDLEN1_BITS_16, MCBSP_SPCR1_RJUST_RIGHT_ZERO, SHORT_FRAME_CYCLES);
	MCBSP_XCR2(MCBSP3_BASE) = MCBSP_XCR2_XFIG;
	MCBSP_RCR2(MCBSP3_BASE) = MCBSP_RCR2_RFIG;
	MCBSP_DXR1(MCBSP3_BASE) = 0xA5C3;
	mcbsp_start_frames();
	test_check("word received with XFIG = 1", mcbsp_wait_for_spcr1(MCBSP_SPCR1_RRDY));
	test_eq_u32("word", 0xA5C3, MCBSP_DRR1(MCBSP3_BASE));
	test_eq_u32("no XSYNCERR", 0, MCBSP_SPCR2(MCBSP3_BASE) & MCBSP_SPCR2_XSYNCERR);
	mcbsp_close();
}

/* SPRU592E Tables 12-1 and 12-2: XINTM and RINTM select the events of the transmit and receive interrupts. */
static void test_interrupts(void) {
	const uint32_t lines = MCBSP3_TX_LINE | MCBSP3_RX_LINE;

	test_category("Interrupts");
	mcbsp_open_loopback(MCBSP_XCR1_XWDLEN1_BITS_16, MCBSP_SPCR1_RJUST_RIGHT_ZERO, FRAME_CYCLES);
	MCBSP_SPCR2(MCBSP3_BASE) |= MCBSP_SPCR2_XINTM_XSYNCERR;
	IH_ITR(IH2) = ~lines;
	mcbsp_start_frames();
	test_check("RRDY requests the receive interrupt", test_wait_for_flag(&IH_ITR(IH2), MCBSP3_RX_LINE, TIMEOUT_MS));
	test_eq_u32("no transmit interrupt without XSYNCERR", 0, IH_ITR(IH2) & MCBSP3_TX_LINE);

	MCBSP_SPCR2(MCBSP3_BASE) &= ~MCBSP_SPCR2_XINTM;
	IH_ITR(IH2) = ~lines;
	MCBSP_DXR1(MCBSP3_BASE) = 0x1234;
	test_check("XRDY requests the transmit interrupt", test_wait_for_flag(&IH_ITR(IH2), MCBSP3_TX_LINE, TIMEOUT_MS));
	mcbsp_close();
	IH_ITR(IH2) = ~lines;
}

/*
 * SPRU674 Table 9 and section 3.1.5: each McBSP request moves one element, and a channel with AUTO_INIT and REPEAT
 * starts its block again without a gap.
 */
static void test_dma_blocks(void) {
	uint32_t tx_block_addr = (uint32_t) tx_block;
	uint32_t rx_blocks_addr = (uint32_t) rx_blocks;
	uint32_t dxr1_addr = (uint32_t) &MCBSP_DXR1(MCBSP3_BASE);
	uint32_t drr1_addr = (uint32_t) &MCBSP_DRR1(MCBSP3_BASE);

	test_category("DMA blocks");
	for (int i = 0; i < DMA_WORDS; i++)
		tx_block[i] = 0x1111 * i + 1;
	mcbsp_open_loopback(MCBSP_XCR1_XWDLEN1_BITS_16, MCBSP_SPCR1_RJUST_RIGHT_ZERO, FRAME_CYCLES);
	MCBSP_SPCR2(MCBSP3_BASE) &= ~MCBSP_SPCR2_XRST;

	DMA_CSDP(DMA_TX_CH) = DMA_CSDP_DATA_TYPE_S16 | DMA_CSDP_SRC_EMIFF | DMA_CSDP_DST_TIPB_MPUI;
	DMA_CSSA_L(DMA_TX_CH) = tx_block_addr;
	DMA_CSSA_U(DMA_TX_CH) = tx_block_addr >> 16;
	DMA_CDSA_L(DMA_TX_CH) = dxr1_addr;
	DMA_CDSA_U(DMA_TX_CH) = dxr1_addr >> 16;
	DMA_CEN(DMA_TX_CH) = DMA_WORDS;
	DMA_CFN(DMA_TX_CH) = 1;
	DMA_CICR(DMA_TX_CH) = DMA_CICR_DROP_IE;
	DMA_CCR(DMA_TX_CH) = DMA_CCR_SYNC_MCBSP3_TX | DMA_CCR_SRC_AMODE_POST_INC | DMA_CCR_AUTO_INIT | DMA_CCR_REPEAT |
		DMA_CCR_EN;

	DMA_CSDP(DMA_RX_CH) = DMA_CSDP_DATA_TYPE_S16 | DMA_CSDP_SRC_TIPB_MPUI | DMA_CSDP_DST_EMIFF;
	DMA_CSSA_L(DMA_RX_CH) = drr1_addr;
	DMA_CSSA_U(DMA_RX_CH) = drr1_addr >> 16;
	DMA_CDSA_L(DMA_RX_CH) = rx_blocks_addr;
	DMA_CDSA_U(DMA_RX_CH) = rx_blocks_addr >> 16;
	DMA_CEN(DMA_RX_CH) = DMA_WORDS;
	DMA_CFN(DMA_RX_CH) = DMA_BLOCKS;
	DMA_CICR(DMA_RX_CH) = DMA_CICR_DROP_IE | DMA_CICR_BLOCK_IE;
	DMA_CCR(DMA_RX_CH) = DMA_CCR_SYNC_MCBSP3_RX | DMA_CCR_DST_AMODE_POST_INC | DMA_CCR_EN;

	MCBSP_SPCR2(MCBSP3_BASE) |= MCBSP_SPCR2_XRST;
	mcbsp_start_frames();
	stopwatch_t start = stopwatch_get();
	while ((DMA_CCR(DMA_RX_CH) & DMA_CCR_EN) && stopwatch_elapsed_ms(start) < TIMEOUT_MS);
	test_eq_u32("receive block without dropped requests", DMA_CSR_BLOCK,
		DMA_CSR(DMA_RX_CH) & (DMA_CSR_BLOCK | DMA_CSR_DROP));
	test_eq_u32("no dropped transmit requests", 0, DMA_CSR(DMA_TX_CH) & DMA_CSR_DROP);
	DMA_CCR(DMA_TX_CH) = 0;
	mcbsp_close();

	bool is_repeated = true;
	for (int i = 0; i < DMA_WORDS * DMA_BLOCKS; i++) {
		if (rx_blocks[i] != tx_block[i % DMA_WORDS])
			is_repeated = false;
	}
	test_check("the block repeats without a gap", is_repeated);
}

/* SPRU592E Table 3-2: SCLKME = 0 and CLKSM = 0 select the CLKS pin as the input clock of the generator. */
static void test_external_clock(void) {
	test_category("External CLKS");
	GPIO_DATA_OUTPUT_REG &= ~OSC_EN_BIT;
	GPIO_DIRECTION_CONTROL_REG &= ~OSC_EN_BIT;
	MCBSP_SPCR1(MCBSP1_BASE) = MCBSP_SPCR1_DLB;
	MCBSP_SPCR2(MCBSP1_BASE) = 0;
	MCBSP_PCR0(MCBSP1_BASE) = MCBSP_PCR0_FSXM_INTERNAL | MCBSP_PCR0_CLKXM_INTERNAL;
	MCBSP_XCR1(MCBSP1_BASE) = MCBSP_XCR1_XWDLEN1_BITS_16;
	MCBSP_RCR1(MCBSP1_BASE) = MCBSP_RCR1_RWDLEN1_BITS_16;
	MCBSP_XCR2(MCBSP1_BASE) = 0;
	MCBSP_RCR2(MCBSP1_BASE) = 0;
	MCBSP_SRGR1(MCBSP1_BASE) = OSC_CLKGDV;
	MCBSP_SRGR2(MCBSP1_BASE) = MCBSP_SRGR2_CLKSM_CLKS | MCBSP_SRGR2_FSGM | (FRAME_CYCLES - 1);
	MCBSP_SPCR2(MCBSP1_BASE) = MCBSP_SPCR2_GRST;
	MCBSP_SPCR1(MCBSP1_BASE) |= MCBSP_SPCR1_RRST;
	MCBSP_SPCR2(MCBSP1_BASE) |= MCBSP_SPCR2_XRST | MCBSP_SPCR2_FRST;

	stopwatch_t start = stopwatch_get();
	while (stopwatch_elapsed_ms(start) < 1);
	test_eq_u32("no frames without the clock", 0, MCBSP_SPCR1(MCBSP1_BASE) & MCBSP_SPCR1_RRDY);

	GPIO_DATA_OUTPUT_REG |= OSC_EN_BIT;
	int frames = 0;
	start = stopwatch_get();
	while (frames <= TIMED_FRAMES && stopwatch_elapsed_ms(start) < TIMEOUT_MS) {
		if (!(MCBSP_SPCR1(MCBSP1_BASE) & MCBSP_SPCR1_RRDY))
			continue;
		(void) MCBSP_DRR1(MCBSP1_BASE);
		if (frames == 0)
			start = stopwatch_get();
		frames++;
	}
	uint32_t elapsed_us = stopwatch_elapsed_us(start);
	uint32_t expected_us = TIMED_FRAMES * FRAME_CYCLES * (OSC_CLKGDV + 1) * 1000 / (OSC_FREQ / 1000);
	test_eq_u32("frames with the clock", TIMED_FRAMES + 1, frames);
	test_check("frame rate within 1 %", elapsed_us * 100 >= expected_us * 99 && elapsed_us * 100 <= expected_us * 101);

	MCBSP_SPCR2(MCBSP1_BASE) = 0;
	MCBSP_SPCR1(MCBSP1_BASE) = 0;
	MCBSP_PCR0(MCBSP1_BASE) = 0;
	GPIO_DATA_OUTPUT_REG &= ~OSC_EN_BIT;
}

/* The interrupt handler wakes the CPU from the wait even while CPSR masks interrupts. */
static uint16_t wait_for_i2s_block(void) {
	__asm__ volatile("mcr p15, 0, %0, c7, c0, 4" : : "r" (0));
	uint16_t status = DMA_CSR(DMA_I2S_CH);

	IH_ITR(IH1) = ~I2S_BLOCK_LINE;
	IH_CONTROL_REG(IH1) = IH_CONTROL_REG_NEW_IRQ_AGR;
	return status;
}

/*
 * SPRU592E sections 3.2.3 and 3.3.2: two words of 16 bits fill a frame of 32 CLKG cycles, so a block of words ends at a
 * known time. The CPU sleeps in the meantime and touches no register that could show the progress.
 */
static void test_i2s_block_time(void) {
	uint32_t source = (uint32_t) i2s_block;
	uint32_t destination = (uint32_t) &MCBSP_DXR1(MCBSP1_BASE);
	uint32_t expected_us = I2S_BLOCK_WORDS * WORD_BITS * (OSC_CLKGDV + 1) * 1000 / (OSC_FREQ / 1000);

	test_category("I2S block time");
	GPIO_DATA_OUTPUT_REG |= OSC_EN_BIT;
	GPIO_DIRECTION_CONTROL_REG &= ~OSC_EN_BIT;
	MCBSP_PCR0(MCBSP1_BASE) = MCBSP_PCR0_FSXM_INTERNAL | MCBSP_PCR0_CLKXM_INTERNAL;
	MCBSP_XCR1(MCBSP1_BASE) = MCBSP_XCR1_XWDLEN1_BITS_16 | (1 << MCBSP_XCR1_XFRLEN1_SHIFT);
	MCBSP_XCR2(MCBSP1_BASE) = 0;
	MCBSP_SRGR1(MCBSP1_BASE) = OSC_CLKGDV;
	MCBSP_SRGR2(MCBSP1_BASE) = MCBSP_SRGR2_CLKSM_CLKS | MCBSP_SRGR2_FSGM | (2 * WORD_BITS - 1);

	DMA_CSDP(DMA_I2S_CH) = DMA_CSDP_DATA_TYPE_S16 | DMA_CSDP_SRC_EMIFF | DMA_CSDP_DST_TIPB_MPUI;
	DMA_CSSA_L(DMA_I2S_CH) = source;
	DMA_CSSA_U(DMA_I2S_CH) = source >> 16;
	DMA_CDSA_L(DMA_I2S_CH) = destination;
	DMA_CDSA_U(DMA_I2S_CH) = destination >> 16;
	DMA_CEN(DMA_I2S_CH) = I2S_BLOCK_WORDS;
	DMA_CFN(DMA_I2S_CH) = 1;
	DMA_CICR(DMA_I2S_CH) = DMA_CICR_BLOCK_IE | DMA_CICR_DROP_IE;
	DMA_CCR(DMA_I2S_CH) = DMA_CCR_SYNC_MCBSP1_TX | DMA_CCR_SRC_AMODE_POST_INC | DMA_CCR_AUTO_INIT | DMA_CCR_REPEAT |
		DMA_CCR_EN;
	IH_ITR(IH1) = ~I2S_BLOCK_LINE;
	IH_MIR(IH1) &= ~I2S_BLOCK_LINE;

	MCBSP_SPCR2(MCBSP1_BASE) = MCBSP_SPCR2_XINTM_XSYNCERR | MCBSP_SPCR2_GRST;
	MCBSP_SPCR2(MCBSP1_BASE) |= MCBSP_SPCR2_XRST;
	MCBSP_SPCR2(MCBSP1_BASE) |= MCBSP_SPCR2_FRST;
	wait_for_i2s_block();
	stopwatch_t start = stopwatch_get();
	uint16_t status = wait_for_i2s_block();
	uint32_t elapsed_us = stopwatch_elapsed_us(start);

	IH_MIR(IH1) |= I2S_BLOCK_LINE;
	DMA_CCR(DMA_I2S_CH) = 0;
	MCBSP_SPCR2(MCBSP1_BASE) = 0;
	MCBSP_PCR0(MCBSP1_BASE) = 0;
	GPIO_DATA_OUTPUT_REG &= ~OSC_EN_BIT;
	test_eq_u32("block end without dropped requests", DMA_CSR_BLOCK, status & (DMA_CSR_BLOCK | DMA_CSR_DROP));
	test_check("block time within 1 %", elapsed_us * 100 >= expected_us * 99 && elapsed_us * 100 <= expected_us * 101);
}

int main(void) {
	test_start("McBSP test");
	mcbsp_enable_clock();
	mcbsp_set_reset(false);
	test_reset_values();
	test_peripheral_reset();
	test_clkx_gpio();
	test_transmitter_flags();
	test_word_written_in_reset();
	test_justification();
	test_frame_rate();
	test_receiver_overrun();
	test_frame_sync_error();
	test_interrupts();
	test_dma_blocks();
	test_external_clock();
	test_i2s_block_time();
	return test_finish();
}
