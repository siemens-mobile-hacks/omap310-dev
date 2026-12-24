#include <omap.h>
#include <stopwatch.h>

#include "test.h"

#define MMC_LINE				(1U << (MMC_IRQ - IRQ_L2(0)))
/* SPRU680 section 1.7.11: AF_Level resets to 0x1F. */
#define BUF_RESET				MMC_BUF_AF_Level
/* SPRU680 section 1.7.3: 48 MHz / 240 gives a 200-kHz card clock, 5 us per clock. */
#define CLK_DIV					240
#define CLOCK_US				5
/* MMCA System Specification 3.31 section 4.12: a command takes 48 clocks; SPRU680 section 1.7.1: Init adds 80. */
#define COMMAND_CLOCKS			48
#define INIT_CLOCKS				80
#define CTO_CLOCKS				64
#define TIMEOUT_US				5000
#define DMA_CH					0
#define DMA_FRAME_WORDS			16
#define DMA_FRAMES				2
#define WRITE_BLOCK_BYTES		512

/* MMCA System Specification 3.31 Tables 6 and 9: the command indices the tests send. */
enum MmcCommandIndex {
	CMD_SEND_OP_COND = 1,
	CMD_WRITE_BLOCK = 24,
};

static uint16_t tx_words[DMA_FRAME_WORDS * DMA_FRAMES];

static void mmc_power_up(void) {
	CONFIG_MOD_CONF_CTRL_0 |= CONFIG_MOD_CONF_CTRL_0_CONF_MOD_MMC_SD_CLK_REQ_R;
	MMC_CON = MMC_CON_Power_up | (CLK_DIV << MMC_CON_Clk_div_SHIFT);
	MMC_STAT = MMC_STAT;
}

static void mmc_power_down(void) {
	MMC_CON = 0;
	CONFIG_MOD_CONF_CTRL_0 &= ~CONFIG_MOD_CONF_CTRL_0_CONF_MOD_MMC_SD_CLK_REQ_R;
}

/* Sends @cmd and waits for @flag in MMC_STAT; @elapsed_us is the time from the write to the flag. */
static bool mmc_send(uint32_t cmd, uint32_t flag, uint32_t *elapsed_us) {
	stopwatch_t start = stopwatch_get();

	MMC_CMD = cmd;
	while (!(MMC_STAT & flag)) {
		if (stopwatch_elapsed_us(start) >= TIMEOUT_US)
			return false;
	}
	*elapsed_us = stopwatch_elapsed_us(start);
	return true;
}

static void test_reset_values(void) {
	test_category("Reset values");
	test_eq_u32("CON", 0, MMC_CON);
	test_eq_u32("STAT", 0, MMC_STAT);
	test_eq_u32("IE", 0, MMC_IE);
	test_eq_u32("BUF", BUF_RESET, MMC_BUF);
}

/* SPRU678A Table 38 and SPRU680 section 1.3: the controller requests the 48-MHz DPLL through MOD_CONF_CTRL_0. */
static void test_clock_request(void) {
	test_category("48-MHz clock request");
	test_eq_u32("no request", 0, ULPD_STATUS_REQ_REG & ULPD_STATUS_REQ_REG_MMC_DPLL_REQ);
	CONFIG_MOD_CONF_CTRL_0 |= CONFIG_MOD_CONF_CTRL_0_CONF_MOD_MMC_SD_CLK_REQ_R;
	test_eq_u32("request seen by the ULPD", ULPD_STATUS_REQ_REG_MMC_DPLL_REQ,
		ULPD_STATUS_REQ_REG & ULPD_STATUS_REQ_REG_MMC_DPLL_REQ);
	CONFIG_MOD_CONF_CTRL_0 &= ~CONFIG_MOD_CONF_CTRL_0_CONF_MOD_MMC_SD_CLK_REQ_R;
	test_eq_u32("request released", 0, ULPD_STATUS_REQ_REG & ULPD_STATUS_REQ_REG_MMC_DPLL_REQ);
}

/* SPRU680 sections 1.7.1 and 1.7.4: a command without response ends with End_of_Cmd once its 48 bits are sent. */
static void test_command_without_response(void) {
	test_category("Command without response");
	uint32_t elapsed_us = 0;

	mmc_power_up();
	bool is_ended = mmc_send(MMC_CMD_Type_BC | MMC_CMD_Response_NONE, MMC_STAT_End_of_Cmd, &elapsed_us);
	test_check("End_of_Cmd", is_ended);
	test_check("after 48 clocks", elapsed_us >= COMMAND_CLOCKS * CLOCK_US);
	MMC_STAT = MMC_STAT_End_of_Cmd;
	test_eq_u32("End_of_Cmd cleared by writing 1", 0, MMC_STAT);

	is_ended = mmc_send(MMC_CMD_Init | MMC_CMD_Type_BC | MMC_CMD_Response_NONE, MMC_STAT_End_of_Cmd, &elapsed_us);
	test_check("End_of_Cmd with Init", is_ended);
	test_check("after 80 + 48 clocks", elapsed_us >= (INIT_CLOCKS + COMMAND_CLOCKS) * CLOCK_US);
	mmc_power_down();
}

/*
 * SPRU680 sections 1.7.4 and 1.7.6: a command that expects a response sets Cmd_timeout when no card answers within
 * CTO clocks. The SX1 slot is unpowered: the Sofia regulator that supplies it is not set up.
 */
static void test_command_timeout(void) {
	test_category("Command time-out");
	uint32_t elapsed_us = 0;

	mmc_power_up();
	MMC_CTO = CTO_CLOCKS;
	MMC_IE = MMC_IE_Cmd_timeout_IE;
	IH_ITR(IH2) = ~MMC_LINE;
	bool is_timed_out = mmc_send(MMC_CMD_Type_BCR | MMC_CMD_Response_R3 | (CMD_SEND_OP_COND << MMC_CMD_Cmd_Index_SHIFT),
		MMC_STAT_Cmd_timeout, &elapsed_us);
	test_check("Cmd_timeout", is_timed_out);
	test_check("after the command and CTO clocks", elapsed_us >= (COMMAND_CLOCKS + CTO_CLOCKS) * CLOCK_US);
	test_eq_u32("only Cmd_timeout", MMC_STAT_Cmd_timeout, MMC_STAT);
	test_check("interrupt in IH2", test_wait_for_flag(&IH_ITR(IH2), MMC_LINE, 1));

	MMC_STAT = MMC_STAT_Cmd_timeout;
	IH_ITR(IH2) = ~MMC_LINE;
	test_eq_u32("interrupt released", 0, IH_ITR(IH2) & MMC_LINE);
	MMC_IE = 0;
	mmc_power_down();
}

/* SPRU674 section 3.1.3: with FS a DMA request moves one frame from memory to MMC_DATA. */
static void mmc_start_tx_dma(void) {
	uint32_t from = (uint32_t) tx_words;
	uint32_t to = (uint32_t) &MMC_DATA;

	DMA_CSDP(DMA_CH) = DMA_CSDP_DATA_TYPE_S16 | DMA_CSDP_SRC_EMIFF | DMA_CSDP_DST_TIPB;
	DMA_CSSA_L(DMA_CH) = from;
	DMA_CSSA_U(DMA_CH) = from >> 16;
	DMA_CDSA_L(DMA_CH) = to;
	DMA_CDSA_U(DMA_CH) = to >> 16;
	DMA_CEN(DMA_CH) = DMA_FRAME_WORDS;
	DMA_CFN(DMA_CH) = DMA_FRAMES;
	DMA_CICR(DMA_CH) = DMA_CICR_FRAME_IE | DMA_CICR_BLOCK_IE;
	DMA_CCR(DMA_CH) = DMA_CCR_SRC_AMODE_POST_INC | DMA_CCR_DST_AMODE_CONSTANT | DMA_CCR_FS_FRAME |
		DMA_CCR_SYNC_MMC_TX | DMA_CCR_EN;
}

/*
 * SPRU680 section 1.9.2: a block-write command requests n = AE_Level + 1 words at once, and the next request waits
 * until the core reads the FIFO. With no card the data never leaves, so the DMA moves exactly one frame.
 */
static void test_tx_dma_request(void) {
	test_category("DMA transmit request");
	uint32_t elapsed_us = 0;

	mmc_power_up();
	MMC_CTO = CTO_CLOCKS;
	MMC_BLEN = WRITE_BLOCK_BYTES - 1;
	MMC_NBLK = 0;
	MMC_BUF = MMC_BUF_TX_DMA_En | ((DMA_FRAME_WORDS - 1) << MMC_BUF_AE_Level_SHIFT);
	mmc_start_tx_dma();
	bool is_timed_out = mmc_send(MMC_CMD_Type_ADTC | MMC_CMD_Response_R1 | MMC_CMD_DDir_WRITE |
		(CMD_WRITE_BLOCK << MMC_CMD_Cmd_Index_SHIFT), MMC_STAT_Cmd_timeout, &elapsed_us);
	test_check("no response", is_timed_out);
	test_eq_u32("one frame moved", DMA_CSR_FRAME, DMA_CSR(DMA_CH) & (DMA_CSR_FRAME | DMA_CSR_BLOCK));
	test_eq_u32("channel waits for the next request", DMA_CCR_EN, DMA_CCR(DMA_CH) & DMA_CCR_EN);

	DMA_CCR(DMA_CH) = 0;
	MMC_STAT = MMC_STAT_Cmd_timeout;
	mmc_power_down();
}

/*
 * SPRU680 section 1.7.3: with Power_up = 0 the MMC_STAT flags are reset and a write into MMC_CMD is ignored.
 */
static void test_pseudo_reset(void) {
	test_category("Power_up pseudo-reset");
	uint32_t elapsed_us = 0;

	mmc_power_up();
	test_check("End_of_Cmd", mmc_send(MMC_CMD_Type_BC | MMC_CMD_Response_NONE, MMC_STAT_End_of_Cmd, &elapsed_us));
	MMC_CON = CLK_DIV << MMC_CON_Clk_div_SHIFT;
	test_eq_u32("flags reset", 0, MMC_STAT);
	test_check("command ignored",
		!mmc_send(MMC_CMD_Type_BC | MMC_CMD_Response_NONE, MMC_STAT_End_of_Cmd, &elapsed_us));
	mmc_power_down();
}

int main(void) {
	test_start("MMC test");
	test_reset_values();
	test_clock_request();
	test_command_without_response();
	test_command_timeout();
	test_tx_dma_request();
	test_pseudo_reset();
	return test_finish();
}
