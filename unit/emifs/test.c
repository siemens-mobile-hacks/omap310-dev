#include <omap.h>
#include <stopwatch.h>

#include "test.h"

/*
 * The 28F256L18T on CS0 (hwdb board siemens-sx1) is the target of the 16-bit writes. Its top parameter block is
 * erased and programmed by this test.
 */
#define FLASH_BLOCK			0x01FF8000
#define FLASH_TIMEOUT_MS	2000
#define LOW_DATA			0x1234
#define HIGH_DATA			0x5678

/* 28F256L18 datasheet 251902, Table 9: the commands used here. */
enum flash_command {
	FLASH_CMD_BLOCK_ERASE_SETUP = 0x20,
	FLASH_CMD_WORD_PROGRAM_SETUP = 0x40,
	FLASH_CMD_CLEAR_STATUS_REGISTER = 0x50,
	FLASH_CMD_BLOCK_LOCK_SETUP = 0x60,
	FLASH_CMD_CONFIRM = 0xD0,
	FLASH_CMD_READ_ARRAY = 0xFF,
};

/* 28F256L18 datasheet 251902, Table 16: SR.7 (device ready) and the error bits SR.5, SR.4, SR.3 and SR.1. */
#define FLASH_SR_READY		0x80
#define FLASH_SR_ERRORS		0x3A

static bool flash_wait_ready(uint32_t address) {
	stopwatch_t start = stopwatch_get();

	while (!(MMIO16(address) & FLASH_SR_READY) && stopwatch_elapsed_ms(start) < FLASH_TIMEOUT_MS);
	uint16_t status = MMIO16(address);
	MMIO16(address) = FLASH_CMD_CLEAR_STATUS_REGISTER;
	MMIO16(address) = FLASH_CMD_READ_ARRAY;
	return (status & FLASH_SR_READY) && !(status & FLASH_SR_ERRORS);
}

static bool flash_erase_block(uint32_t address) {
	MMIO16(address) = FLASH_CMD_BLOCK_LOCK_SETUP;
	MMIO16(address) = FLASH_CMD_CONFIRM;
	MMIO16(address) = FLASH_CMD_BLOCK_ERASE_SETUP;
	MMIO16(address) = FLASH_CMD_CONFIRM;
	return flash_wait_ready(address);
}

/* The word program command and its data in one 32-bit write: the low half is the command, the high half the data. */
static bool flash_program_with_one_write(uint32_t address, uint16_t data) {
	MMIO32(address) = FLASH_CMD_WORD_PROGRAM_SETUP | (data << 16);
	return flash_wait_ready(address);
}

/*
 * SPRU673 Table 14: EMIFS moves a 32-bit write on the 16-bit bus as two 16-bit accesses, the low half first. With
 * FL = 0 the second access goes to the next address, with FL = 1 to the same one.
 */
static void test_fl(void) {
	test_category("32-bit writes (FL)");
	uint32_t cs_config = TC_EMIFS_CS_CONFIG(0);

	test_check("block erased", flash_erase_block(FLASH_BLOCK));

	TC_EMIFS_CS_CONFIG(0) = (cs_config & ~TC_EMIFS_CS_CONFIG_FL) | TC_EMIFS_CS_CONFIG_FL_INCREMENT;
	bool is_programmed_increment = flash_program_with_one_write(FLASH_BLOCK, LOW_DATA);
	TC_EMIFS_CS_CONFIG(0) = (cs_config & ~TC_EMIFS_CS_CONFIG_FL) | TC_EMIFS_CS_CONFIG_FL_NO_INCREMENT;
	bool is_programmed_same = flash_program_with_one_write(FLASH_BLOCK + 0x10, HIGH_DATA);
	TC_EMIFS_CS_CONFIG(0) = cs_config;

	test_check("FL = 0: program completes", is_programmed_increment);
	test_eq_u32("FL = 0: first address stays erased", 0xFFFF, MMIO16(FLASH_BLOCK));
	test_eq_u32("FL = 0: data at the next address", LOW_DATA, MMIO16(FLASH_BLOCK + 2));
	test_check("FL = 1: program completes", is_programmed_same);
	test_eq_u32("FL = 1: data at the same address", HIGH_DATA, MMIO16(FLASH_BLOCK + 0x10));
	test_eq_u32("FL = 1: next address stays erased", 0xFFFF, MMIO16(FLASH_BLOCK + 0x12));
}

int main(void) {
	test_start("EMIFS test");
	test_fl();
	return test_finish();
}
