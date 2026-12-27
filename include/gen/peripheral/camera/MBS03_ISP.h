#pragma once

#include <bitops.h> // IWYU pragma: export

// MBS03_ISP
// Fujitsu MBS03 VGA CMOS camera module, image signal processor part
#define	MBS03_ISP_I2C_ADDR				0x64

/* SX1 writes 0x22 first and 0x00 last in its init table */
#define	MBS03_ISP_UNK00					0x00

/* SX1 writes 0x7A; V558 writes 0x22 */
#define	MBS03_ISP_UNK01					0x01

/* SX1 writes 0xFB; V558 writes 0xFF */
#define	MBS03_ISP_UNK02					0x02

/* Output mode */
#define	MBS03_ISP_OUTPUT_MODE			0x03
#define	MBS03_ISP_OUTPUT_MODE_SUBSAMPLE	BIT(1)					 // Halve the frame (the SX1 320x240 mode from the full field of view)

/* SX1 writes 0x41; V558 writes 0x41 */
#define	MBS03_ISP_UNK04					0x04

/* SX1 writes 0x80; V558 writes 0x81 */
#define	MBS03_ISP_UNK05					0x05

/* SX1 writes 0x08; V558 writes 0x00 */
#define	MBS03_ISP_UNK06					0x06

/* V558 writes 0x03 */
#define	MBS03_ISP_UNK07					0x07

/* V558 writes 0xB0 */
#define	MBS03_ISP_UNK08					0x08

/* V558 writes 0x90 */
#define	MBS03_ISP_UNK09					0x09

/* Output window horizontal start in units of 4 pixels */
#define	MBS03_ISP_H_START				0x0A

/* V558 writes 0x40 */
#define	MBS03_ISP_UNK0B					0x0B

/* Output width / 4; SX1 writes 0xA0 (640), 0x50 (320); V558 writes 0xA0 */
#define	MBS03_ISP_WIDTH					0x0C

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK0D					0x0D

/* Output window vertical start */
#define	MBS03_ISP_V_START				0x0E

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK0F					0x0F

/* Output height / 2; SX1 writes 0xF0 (480), 0x78 (240); V558 writes 0xF0 */
#define	MBS03_ISP_HEIGHT				0x10

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK11					0x11

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK12					0x12

/* V558 writes 0x08 */
#define	MBS03_ISP_UNK13					0x13

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK14					0x14

/* V558 writes 0x08 */
#define	MBS03_ISP_UNK15					0x15

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK16					0x16

/* V558 writes 0x08 */
#define	MBS03_ISP_UNK17					0x17

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK18					0x18

/* V558 writes 0x08 */
#define	MBS03_ISP_UNK19					0x19

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK1A					0x1A

/* V558 writes 0x08 */
#define	MBS03_ISP_UNK1B					0x1B

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK1C					0x1C

/* V558 writes 0x08 */
#define	MBS03_ISP_UNK1D					0x1D

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK1E					0x1E

/* V558 writes 0x08 */
#define	MBS03_ISP_UNK1F					0x1F

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK20					0x20

/* V558 writes 0x08 */
#define	MBS03_ISP_UNK21					0x21

/* SX1 writes 0x20; V558 writes 0x20 */
#define	MBS03_ISP_UNK22					0x22

/* SX1 writes 0x00; V558 writes 0x00 */
#define	MBS03_ISP_UNK23					0x23

/* V558 writes 0x20 */
#define	MBS03_ISP_UNK24					0x24

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK25					0x25

/* SX1 writes 0x20; V558 writes 0x20 */
#define	MBS03_ISP_UNK26					0x26

/* SX1 writes 0x00; V558 writes 0x00 */
#define	MBS03_ISP_UNK27					0x27

/* V558 writes 0x20 */
#define	MBS03_ISP_UNK28					0x28

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK29					0x29

/* V558 writes 0x20 */
#define	MBS03_ISP_UNK2A					0x2A

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK2B					0x2B

/* V558 writes 0x2C */
#define	MBS03_ISP_UNK2C					0x2C

/* V558 writes 0xC0 */
#define	MBS03_ISP_UNK2D					0x2D

/* V558 writes 0x20 */
#define	MBS03_ISP_UNK2E					0x2E

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK2F					0x2F

/* SX1 writes 0x40; V558 writes 0x2C */
#define	MBS03_ISP_UNK30					0x30

/* V558 writes 0xC0 */
#define	MBS03_ISP_UNK31					0x31

/* V558 writes 0x80 */
#define	MBS03_ISP_UNK32					0x32

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK33					0x33

/* V558 writes 0x80 */
#define	MBS03_ISP_UNK34					0x34

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK35					0x35

/* V558 writes 0x80 */
#define	MBS03_ISP_UNK36					0x36

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK37					0x37

/* V558 writes 0x80 */
#define	MBS03_ISP_UNK38					0x38

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK39					0x39

/* V558 writes 0x80 */
#define	MBS03_ISP_UNK3A					0x3A

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK3B					0x3B

/* V558 writes 0x80 */
#define	MBS03_ISP_UNK3C					0x3C

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK3D					0x3D

/* V558 writes 0x80 */
#define	MBS03_ISP_UNK3E					0x3E

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK3F					0x3F

/* V558 writes 0x80 */
#define	MBS03_ISP_UNK40					0x40

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK41					0x41

/* SX1 writes 0x20; V558 writes 0x20 */
#define	MBS03_ISP_UNK42					0x42

/* SX1 writes 0x00; V558 writes 0x00 */
#define	MBS03_ISP_UNK43					0x43

/* V558 writes 0x20 */
#define	MBS03_ISP_UNK44					0x44

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK45					0x45

/* SX1 writes 0x20; V558 writes 0x20 */
#define	MBS03_ISP_UNK46					0x46

/* SX1 writes 0x00; V558 writes 0x00 */
#define	MBS03_ISP_UNK47					0x47

/* V558 writes 0x20 */
#define	MBS03_ISP_UNK48					0x48

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK49					0x49

/* V558 writes 0x20 */
#define	MBS03_ISP_UNK4A					0x4A

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK4B					0x4B

/* SX1 writes 0x40; V558 writes 0x2C */
#define	MBS03_ISP_UNK4C					0x4C

/* V558 writes 0xC0 */
#define	MBS03_ISP_UNK4D					0x4D

/* V558 writes 0x20 */
#define	MBS03_ISP_UNK4E					0x4E

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK4F					0x4F

/* SX1 writes 0x40; V558 writes 0x2C */
#define	MBS03_ISP_UNK50					0x50

/* V558 writes 0xC0 */
#define	MBS03_ISP_UNK51					0x51

/* SX1 writes 0xD8; V558 writes 0xDD */
#define	MBS03_ISP_UNK52					0x52

/* V558 writes 0x40 */
#define	MBS03_ISP_UNK53					0x53

/* V558 writes 0x40 */
#define	MBS03_ISP_UNK54					0x54

/* SX1 writes 0x10; V558 writes 0x10 */
#define	MBS03_ISP_UNK55					0x55

/* SX1 writes 0x10; V558 writes 0x10 */
#define	MBS03_ISP_UNK56					0x56

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK57					0x57

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK58					0x58

/* V558 writes 0x20 */
#define	MBS03_ISP_UNK59					0x59

/* V558 writes 0xF0 */
#define	MBS03_ISP_UNK5A					0x5A

/* V558 writes 0xF0 */
#define	MBS03_ISP_UNK5B					0x5B

/* SX1 writes 0xEC; V558 writes 0xF0 */
#define	MBS03_ISP_UNK5C					0x5C

/* SX1 writes 0x28; V558 writes 0x20 */
#define	MBS03_ISP_UNK5D					0x5D

/* SX1 writes 0xEC; V558 writes 0xF0 */
#define	MBS03_ISP_UNK5E					0x5E

/* V558 writes 0xF0 */
#define	MBS03_ISP_UNK5F					0x5F

/* V558 writes 0xF0 */
#define	MBS03_ISP_UNK60					0x60

/* V558 writes 0x20 */
#define	MBS03_ISP_UNK61					0x61

/* V558 writes 0x0B */
#define	MBS03_ISP_UNK62					0x62

/* V558 writes 0x40 */
#define	MBS03_ISP_UNK63					0x63

/* V558 writes 0x0F */
#define	MBS03_ISP_UNK64					0x64

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK65					0x65

/* V558 writes 0xAA */
#define	MBS03_ISP_UNK66					0x66

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK67					0x67

/* SX1 writes 0x41; V558 writes 0x59 */
#define	MBS03_ISP_UNK68					0x68

/* V558 writes 0x80 */
#define	MBS03_ISP_UNK69					0x69

/* SX1 writes 0x71; V558 writes 0x71 */
#define	MBS03_ISP_UNK6A					0x6A

/* V558 writes 0x80 */
#define	MBS03_ISP_UNK6B					0x6B

/* V558 writes 0x04 */
#define	MBS03_ISP_UNK6C					0x6C

/* V558 writes 0x04 */
#define	MBS03_ISP_UNK6D					0x6D

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK6E					0x6E

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK6F					0x6F

/* V558 writes 0x40 */
#define	MBS03_ISP_UNK70					0x70

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK71					0x71

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK72					0x72

/* V558 writes 0xEE */
#define	MBS03_ISP_UNK73					0x73

/* V558 writes 0x0E */
#define	MBS03_ISP_UNK74					0x74

/* V558 writes 0xFA */
#define	MBS03_ISP_UNK75					0x75

/* V558 writes 0x04 */
#define	MBS03_ISP_UNK76					0x76

/* V558 writes 0x17 */
#define	MBS03_ISP_UNK77					0x77

/* V558 writes 0xD9 */
#define	MBS03_ISP_UNK78					0x78

/* SX1 writes 0x80 */
#define	MBS03_ISP_UNK7A					0x7A

/* SX1 writes 0x80 */
#define	MBS03_ISP_UNK7B					0x7B

/* SX1 writes 0xC0 */
#define	MBS03_ISP_UNK7C					0x7C

/* SX1 writes 0x46; V558 writes 0x30 */
#define	MBS03_ISP_UNK7D					0x7D

/* SX1 writes 0x00; V558 writes 0x6E */
#define	MBS03_ISP_UNK7E					0x7E

/* SX1 writes 0x46; V558 writes 0x30 */
#define	MBS03_ISP_UNK7F					0x7F

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK80					0x80

/* SX1 writes 0x46; V558 writes 0x30 */
#define	MBS03_ISP_UNK81					0x81

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK82					0x82

/* V558 writes 0x01 */
#define	MBS03_ISP_UNK83					0x83

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK84					0x84

/* V558 writes 0xFF */
#define	MBS03_ISP_UNK85					0x85

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK86					0x86

/* V558 writes 0x0F */
#define	MBS03_ISP_UNK87					0x87

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK88					0x88

/* V558 writes 0x16 */
#define	MBS03_ISP_UNK89					0x89

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK8A					0x8A

/* V558 writes 0x28 */
#define	MBS03_ISP_UNK8B					0x8B

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK8C					0x8C

/* V558 writes 0x41 */
#define	MBS03_ISP_UNK8D					0x8D

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK8E					0x8E

/* V558 writes 0x64 */
#define	MBS03_ISP_UNK8F					0x8F

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK90					0x90

/* V558 writes 0x87 */
#define	MBS03_ISP_UNK91					0x91

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK92					0x92

/* V558 writes 0xB4 */
#define	MBS03_ISP_UNK93					0x93

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK94					0x94

/* V558 writes 0x0F */
#define	MBS03_ISP_UNK95					0x95

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK96					0x96

/* V558 writes 0x16 */
#define	MBS03_ISP_UNK97					0x97

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK98					0x98

/* V558 writes 0x28 */
#define	MBS03_ISP_UNK99					0x99

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK9A					0x9A

/* V558 writes 0x41 */
#define	MBS03_ISP_UNK9B					0x9B

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK9C					0x9C

/* V558 writes 0x64 */
#define	MBS03_ISP_UNK9D					0x9D

/* V558 writes 0x00 */
#define	MBS03_ISP_UNK9E					0x9E

/* V558 writes 0x87 */
#define	MBS03_ISP_UNK9F					0x9F

/* V558 writes 0x00 */
#define	MBS03_ISP_UNKA0					0xA0

/* V558 writes 0xB4 */
#define	MBS03_ISP_UNKA1					0xA1

/* V558 writes 0x00 */
#define	MBS03_ISP_UNKA2					0xA2

/* V558 writes 0x0F */
#define	MBS03_ISP_UNKA3					0xA3

/* V558 writes 0x00 */
#define	MBS03_ISP_UNKA4					0xA4

/* V558 writes 0x16 */
#define	MBS03_ISP_UNKA5					0xA5

/* V558 writes 0x00 */
#define	MBS03_ISP_UNKA6					0xA6

/* V558 writes 0x28 */
#define	MBS03_ISP_UNKA7					0xA7

/* V558 writes 0x00 */
#define	MBS03_ISP_UNKA8					0xA8

/* V558 writes 0x41 */
#define	MBS03_ISP_UNKA9					0xA9

/* V558 writes 0x00 */
#define	MBS03_ISP_UNKAA					0xAA

/* V558 writes 0x64 */
#define	MBS03_ISP_UNKAB					0xAB

/* V558 writes 0x00 */
#define	MBS03_ISP_UNKAC					0xAC

/* V558 writes 0x87 */
#define	MBS03_ISP_UNKAD					0xAD

/* V558 writes 0x00 */
#define	MBS03_ISP_UNKAE					0xAE

/* V558 writes 0xB4 */
#define	MBS03_ISP_UNKAF					0xAF

/* V558 writes 0x00 */
#define	MBS03_ISP_UNKB0					0xB0

/* Gamma curve 0, 9 points from black to white */
#define	MBS03_ISP_GAMMA0(n)				(0xB1 + ((n) * 0x1))

/* Gamma curve 1, 9 points from black to white */
#define	MBS03_ISP_GAMMA1(n)				(0xBA + ((n) * 0x1))

/* Gamma curve 2, 9 points from black to white */
#define	MBS03_ISP_GAMMA2(n)				(0xC3 + ((n) * 0x1))

/* SX1 writes 0x28; V558 writes 0x0B */
#define	MBS03_ISP_UNKCC					0xCC

/* V558 writes 0x40 */
#define	MBS03_ISP_UNKCD					0xCD

/* SX1 writes 0x28; V558 writes 0x10 */
#define	MBS03_ISP_UNKCE					0xCE

/* V558 writes 0x00 */
#define	MBS03_ISP_UNKCF					0xCF

/* SX1 writes 0x88; V558 writes 0xAA */
#define	MBS03_ISP_UNKD0					0xD0

/* V558 writes 0x00 */
#define	MBS03_ISP_UNKD1					0xD1

/* SX1 writes 0x0A; V558 writes 0x0A */
#define	MBS03_ISP_UNKD2					0xD2

/* V558 writes 0x40 */
#define	MBS03_ISP_UNKD3					0xD3

/* Flicker frequency: V558 writes 0x07 for 50 Hz, its comment gives 0x08 for 60 Hz */
#define	MBS03_ISP_FLICKER				0xD4

/* V558 writes 0x30 */
#define	MBS03_ISP_UNKD5					0xD5

/* V558 writes 0x00 */
#define	MBS03_ISP_UNKD6					0xD6

/* SX1 writes 0x08; V558 writes 0x08 */
#define	MBS03_ISP_UNKD7					0xD7

/* V558 writes 0x08 */
#define	MBS03_ISP_UNKD8					0xD8

/* SX1 writes 0x14; V558 writes 0x12 */
#define	MBS03_ISP_UNKD9					0xD9

/* SX1 writes 0x6E; V558 writes 0x60 */
#define	MBS03_ISP_UNKDA					0xDA

/* SX1 writes 0x66 */
#define	MBS03_ISP_UNKDB					0xDB

/* SX1 writes 0x18 */
#define	MBS03_ISP_UNKDC					0xDC

/* SX1 writes 0x90 */
#define	MBS03_ISP_UNKDD					0xDD

/* SX1 writes 0x11 */
#define	MBS03_ISP_UNKDE					0xDE

/* SX1 writes 0x02; V558 writes 0x02 */
#define	MBS03_ISP_UNKDF					0xDF

/* V558 writes 0x13 */
#define	MBS03_ISP_UNKE0					0xE0

/* V558 writes 0x44 */
#define	MBS03_ISP_UNKE1					0xE1

/* V558 writes 0xD0 */
#define	MBS03_ISP_UNKE2					0xE2

/* V558 writes 0x40 */
#define	MBS03_ISP_UNKE3					0xE3

/* V558 writes 0xC0 */
#define	MBS03_ISP_UNKE4					0xE4

/* V558 writes 0x40 */
#define	MBS03_ISP_UNKE5					0xE5

/* V558 writes 0xC0 */
#define	MBS03_ISP_UNKE6					0xE6

/* V558 writes 0x00 */
#define	MBS03_ISP_UNKE7					0xE7

/* SX1 writes 0xA0; V558 writes 0x80 */
#define	MBS03_ISP_UNKE8					0xE8

/* V558 writes 0x00 */
#define	MBS03_ISP_UNKE9					0xE9

/* V558 writes 0x00 */
#define	MBS03_ISP_UNKEA					0xEA

/* SX1 writes 0xA0; V558 writes 0x80 */
#define	MBS03_ISP_UNKEB					0xEB

/* V558 writes 0x00 */
#define	MBS03_ISP_UNKEC					0xEC

/* V558 writes 0x7E */
#define	MBS03_ISP_UNKED					0xED

/* V558 writes 0xE1 */
#define	MBS03_ISP_UNKEE					0xEE

/* V558 writes 0x00 */
#define	MBS03_ISP_UNKEF					0xEF

/* V558 writes 0xFF */
#define	MBS03_ISP_UNKF0					0xF0

/* V558 writes 0x00 */
#define	MBS03_ISP_UNKF1					0xF1

/* V558 writes 0xFF */
#define	MBS03_ISP_UNKF2					0xF2

/* V558 writes 0x00 */
#define	MBS03_ISP_UNKF3					0xF3

/* V558 writes 0xFF */
#define	MBS03_ISP_UNKF4					0xF4

/* SX1 writes 0x00 */
#define	MBS03_ISP_UNKF5					0xF5

/* SX1 writes 0x00 */
#define	MBS03_ISP_UNKF6					0xF6

/* SX1 writes 0x00; V558 writes 0x20 */
#define	MBS03_ISP_UNKF7					0xF7

/* SX1 writes 0x00 */
#define	MBS03_ISP_UNKF8					0xF8

/* SX1 writes 0x00 */
#define	MBS03_ISP_UNKF9					0xF9

/* SX1 writes 0x00 */
#define	MBS03_ISP_UNKFA					0xFA

/* SX1 writes 0x00 */
#define	MBS03_ISP_UNKFB					0xFB

/* SX1 writes 0x00 */
#define	MBS03_ISP_UNKFC					0xFC

/* SX1 writes 0x00 */
#define	MBS03_ISP_UNKFD					0xFD

/* SX1 writes 0x00 */
#define	MBS03_ISP_UNKFE					0xFE

/* SX1 writes 0x00 */
#define	MBS03_ISP_UNKFF					0xFF
