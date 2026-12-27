#pragma once

#include <bitops.h> // IWYU pragma: export

// PANASONIC_VGA_CAMERA
// Panasonic VGA camera module of the Siemens SX1, chip unknown
#define	PANASONIC_VGA_CAMERA_I2C_ADDR	0x2A

/* Read by the driver to probe the module; the value is ignored */
#define	PANASONIC_VGA_CAMERA_UNK00		0x00

/* The driver writes 0x02 at power-up */
#define	PANASONIC_VGA_CAMERA_UNK83		0x83

/* The driver writes 0x81 at power-up, first of the five writes */
#define	PANASONIC_VGA_CAMERA_UNK8F		0x8F

/* The driver writes 0x03 at power-up, last of the five writes */
#define	PANASONIC_VGA_CAMERA_UNK98		0x98

/* The driver writes 0x08 at power-up */
#define	PANASONIC_VGA_CAMERA_UNKFA		0xFA

/* The driver writes 0x10 at power-up */
#define	PANASONIC_VGA_CAMERA_UNKFB		0xFB
