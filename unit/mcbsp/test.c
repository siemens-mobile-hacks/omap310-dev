#include <omap.h>

#include "test.h"

/* SPRU592E Figure 12-6: SRGR1.CLKGDV and SRGR2.CLKSM reset to 1, the other control registers to 0. */
#define SRGR1_RESET				0x0001
#define SRGR2_RESET				0x2000
/* SPRS197D Table 2-3: MCBSP3.CLKX is mode 1 of W16. */
#define W16_MCBSP3_CLKX			1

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

int main(void) {
	test_start("McBSP test");
	mcbsp_enable_clock();
	mcbsp_set_reset(false);
	test_reset_values();
	test_peripheral_reset();
	test_clkx_gpio();
	return test_finish();
}
