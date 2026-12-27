#pragma once

#include <stdbool.h>
#include <stdint.h>

void module_i2c_enable(void);
void module_i2c_disable(void);
/* TCM8210MD (A) control I/F: one register write, one register read; false if the module does not answer. */
bool module_write(uint8_t reg, uint8_t value);
bool module_read(uint8_t reg, uint8_t *value);
/* Waits the time the module needs after RESET before it takes commands. */
void module_wait_after_reset(void);
/* Runs CAM.EXCLK at 12 MHz and releases CAM.RSTZ. */
void module_start(void);
/* Switches the camera LDO on or off as the SX1 Symbian driver does. */
void module_power_on(void);
void module_power_off(void);
