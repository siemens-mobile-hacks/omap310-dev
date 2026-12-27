#pragma once

#include <bitops.h> // IWYU pragma: export

// MBS03
// Fujitsu MBS03 VGA CMOS camera module, image sensor part
#define	MBS03_I2C_ADDR			0x20

/* SX1 writes 0x31 first and 0x00 last in its init table */
#define	MBS03_UNK00				0x00

/* Sensor control */
#define	MBS03_CONTROL			0x01
#define	MBS03_CONTROL_STANDBY	BIT(5)	 // Sleep: the SX1 driver sets it to stop the camera and clears it to start

/* SX1 writes 0x00; V558 writes 0x00 */
#define	MBS03_UNK02				0x02

/* SX1 writes 0x06; V558 writes 0x00 */
#define	MBS03_UNK03				0x03

/* SX1 writes 0x24; V558 writes 0x83 */
#define	MBS03_UNK04				0x04

/* SX1 writes 0x0E; V558 writes 0x03 */
#define	MBS03_UNK05				0x05

/* SX1 writes 0x00; V558 writes 0x00 */
#define	MBS03_UNK06				0x06

/* SX1 writes 0xC4; V558 writes 0xC4 */
#define	MBS03_UNK07				0x07

/* SX1 writes 0x20; V558 writes 0x20 */
#define	MBS03_UNK08				0x08

/* SX1 writes 0x18; V558 writes 0x18 */
#define	MBS03_UNK09				0x09

/* SX1 writes 0x00; V558 writes 0x00 */
#define	MBS03_UNK0A				0x0A

/* SX1 writes 0x00; V558 writes 0x00 */
#define	MBS03_UNK0B				0x0B

/* SX1 writes 0x03; V558 writes 0x03 */
#define	MBS03_UNK0C				0x0C

/* SX1 writes 0x03; V558 writes 0x03 */
#define	MBS03_UNK0D				0x0D

/* SX1 writes 0xF4; V558 writes 0xF4 */
#define	MBS03_UNK0E				0x0E

/* SX1 writes 0x59; V558 writes 0x59 */
#define	MBS03_UNK0F				0x0F

/* SX1 writes 0x02; V558 writes 0x02 */
#define	MBS03_UNK10				0x10

/* SX1 writes 0x0C; V558 writes 0x0C */
#define	MBS03_UNK11				0x11

/* SX1 writes 0x70; V558 writes 0x70 */
#define	MBS03_UNK12				0x12

/* SX1 writes 0x85; V558 writes 0x85 */
#define	MBS03_UNK13				0x13

/* SX1 writes 0xF7; V558 writes 0xF4 */
#define	MBS03_UNK14				0x14

/* SX1 writes 0x00; V558 writes 0x10 */
#define	MBS03_UNK15				0x15

/* SX1 writes 0x00; V558 writes 0x04 */
#define	MBS03_UNK16				0x16

/* SX1 writes 0x00; V558 writes 0x00 */
#define	MBS03_UNK17				0x17

/* SX1 writes 0xFF; V558 writes 0xFF */
#define	MBS03_UNK18				0x18

/* SX1 writes 0x00; V558 writes 0x00 */
#define	MBS03_UNK19				0x19

/* SX1 writes 0xFF; V558 writes 0xC2 */
#define	MBS03_UNK1A				0x1A

/* SX1 writes 0x00; V558 writes 0x00 */
#define	MBS03_UNK1B				0x1B

/* SX1 writes 0x00; V558 writes 0x00 */
#define	MBS03_UNK1C				0x1C

/* SX1 writes 0x00; V558 writes 0x00 */
#define	MBS03_UNK1D				0x1D

/* SX1 writes 0x00; V558 writes 0x00 */
#define	MBS03_UNK1E				0x1E

/* SX1 writes 0x0F; V558 writes 0x00 */
#define	MBS03_UNK1F				0x1F
