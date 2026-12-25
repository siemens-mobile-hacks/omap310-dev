#include <omap.h>

#include "test.h"

/*
 * Linux arch/arm/mach-omap1/id.c, omap_ids: the OMAP310 reads omap_id 0x03310315 in OMAP32_ID_0 and die_rev 2 in the
 * version of IDCODE. The TI documents give no values for the OMAP310.
 */
#define OMAP310_ID				0x03310315
#define OMAP310_DIE_REV			2

/* SPRU671 Table 104: the IDCODE fields; the part number of the OMAP310 is the one of Linux omap_ids. */
static void test_idcode(void) {
	test_category("IDCODE");
	uint32_t idcode = JTAG_IDCODE;

	test_check("fixed LSB", idcode & JTAG_IDCODE_FIXED_LSB);
	test_eq_u32("manufacturer", JTAG_IDCODE_MANUFACTURER_IDENTITY_TI, idcode & JTAG_IDCODE_MANUFACTURER_IDENTITY);
	test_eq_u32("part number", JTAG_IDCODE_PART_NUMBER_OMAP310, idcode & JTAG_IDCODE_PART_NUMBER);
	test_eq_u32("version", OMAP310_DIE_REV, (idcode & JTAG_IDCODE_VERSION_NUMBER) >> JTAG_IDCODE_VERSION_NUMBER_SHIFT);
}

static void test_chip_id(void) {
	test_category("Chip identification");
	test_eq_u32("OMAP32_ID_0", OMAP310_ID, JTAG_OMAP32_ID_0);
}

int main(void) {
	test_start("JTAG identification test");
	test_idcode();
	test_chip_id();
	return test_finish();
}
