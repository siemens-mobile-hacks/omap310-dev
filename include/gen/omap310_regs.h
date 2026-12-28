#pragma once
// IWYU pragma: private, include <omap.h>
#include <omap.h>

// IRQ numbers
#define	IH2_IRQ					IRQ_L1(0)
#define	CAMERA_IRQ				IRQ_L1(1)
#define	MCBSP2_TX_IRQ			IRQ_L1(4)
#define	MCBSP2_RX_IRQ			IRQ_L1(5)
#define	DSP_MMU_ABORT_IRQ		IRQ_L1(7)
#define	MAILBOX_DSP2ARM1_IRQ	IRQ_L1(10)
#define	MAILBOX_DSP2ARM2_IRQ	IRQ_L1(11)
#define	TIPB_PRIVATE_IRQ		IRQ_L1(13)
#define	GPIO_IRQ				IRQ_L1(14)
#define	UART3_IRQ				IRQ_L1(15)
#define	TIMER3_IRQ				IRQ_L1(16)
#define	LB_MMU_IRQ				IRQ_L1(17)
#define	DMA_CH0_CH6_IRQ			IRQ_L1(19)
#define	DMA_CH1_CH7_IRQ			IRQ_L1(20)
#define	DMA_CH2_CH8_IRQ			IRQ_L1(21)
#define	DMA_CH3_IRQ				IRQ_L1(22)
#define	DMA_CH4_IRQ				IRQ_L1(23)
#define	DMA_CH5_IRQ				IRQ_L1(24)
#define	DMA_LCD_IRQ				IRQ_L1(25)
#define	TIMER1_IRQ				IRQ_L1(26)
#define	WDT_IRQ					IRQ_L1(27)
#define	TIPB_PUBLIC_IRQ			IRQ_L1(28)
#define	LB_IRQ					IRQ_L1(29)
#define	TIMER2_IRQ				IRQ_L1(30)
#define	LCDC_IRQ				IRQ_L1(31)
#define	FAC_IRQ					IRQ_L2(0)
#define	MPUIO_KBD_IRQ			IRQ_L2(1)
#define	MICROWIRE_TX_IRQ		IRQ_L2(2)
#define	MICROWIRE_RX_IRQ		IRQ_L2(3)
#define	I2C_IRQ					IRQ_L2(4)
#define	MPUIO_GPIO_IRQ			IRQ_L2(5)
#define	USB_HOST_IRQ			IRQ_L2(6)
#define	MCBSP3_TX_IRQ			IRQ_L2(10)
#define	MCBSP3_RX_IRQ			IRQ_L2(11)
#define	MCBSP1_TX_IRQ			IRQ_L2(12)
#define	MCBSP1_RX_IRQ			IRQ_L2(13)
#define	UART1_IRQ				IRQ_L2(14)
#define	UART2_IRQ				IRQ_L2(15)
#define	MCSI1_IRQ				IRQ_L2(16)
#define	MCSI2_IRQ				IRQ_L2(17)
#define	USB_FUNC_GENI_IRQ		IRQ_L2(20)
#define	HDQ_IRQ					IRQ_L2(21)
#define	TIMER32K_IRQ			IRQ_L2(22)
#define	MMC_IRQ					IRQ_L2(23)
#define	ULPD_IRQ				IRQ_L2(24)
#define	RTC_TIMER_IRQ			IRQ_L2(25)
#define	RTC_ALARM_IRQ			IRQ_L2(26)
#define	DSP_MMU_IRQ				IRQ_L2(28)
#define	USB_FUNC_ISO_ON_IRQ		IRQ_L2(29)
#define	USB_FUNC_NONISO_ON_IRQ	IRQ_L2(30)
#define	MCBSP2_RX_OVERFLOW_IRQ	IRQ_L2(31)


// DSP_CLKM
// DSP clock/reset/power mode control registers (SPRU678A section 4, Tables 17-23)
#define	DSP_CLKM_BASE											0xE1008000
/* DSP clock control: DSP_GPIO_CK and DSPTIM_CK frequency */
#define	DSP_CLKM_DSP_CKCTL										MMIO32(DSP_CLKM_BASE + 0x00)
#define	DSP_CLKM_DSP_CKCTL_GPIODIV								GENMASK(6, 5)					 // Prescaler from CK_GEN2 to DSP_GPIO_CK
#define	DSP_CLKM_DSP_CKCTL_GPIODIV_SHIFT						5
#define	DSP_CLKM_DSP_CKCTL_GPIODIV_DIV1							0x0
#define	DSP_CLKM_DSP_CKCTL_GPIODIV_DIV2							0x20
#define	DSP_CLKM_DSP_CKCTL_GPIODIV_DIV4							0x40
#define	DSP_CLKM_DSP_CKCTL_GPIODIV_DIV8							0x60
#define	DSP_CLKM_DSP_CKCTL_GPIOXO								BIT(7)							 // Clock of the DSP GPIO (DSP_GPIO_CK)
#define	DSP_CLKM_DSP_CKCTL_GPIOXO_CLKIN							0x0
#define	DSP_CLKM_DSP_CKCTL_GPIOXO_CK_GEN2						0x80
#define	DSP_CLKM_DSP_CKCTL_TIMXO								BIT(8)							 // Clock of the DSP timers (DSPTIM_CK)
#define	DSP_CLKM_DSP_CKCTL_TIMXO_CLKIN							0x0
#define	DSP_CLKM_DSP_CKCTL_TIMXO_CK_GEN2_DIV2					0x100

/* DSP idle mode entry 1: idle-mode entry of each clock domain */
#define	DSP_CLKM_DSP_IDLECT1									MMIO32(DSP_CLKM_BASE + 0x04)
#define	DSP_CLKM_DSP_IDLECT1_IDLWDT_DSP							BIT(0)							 // Stop the DSP timer/watchdog clock in DSP idle mode; never stopped in watchdog mode
#define	DSP_CLKM_DSP_IDLECT1_IDLXORP_DSP						BIT(1)							 // Stop DSPXOR_CK in DSP idle mode
#define	DSP_CLKM_DSP_IDLECT1_IDLTIM_DSP							BIT(8)							 // Stop DSPTIM_CK in DSP idle mode

/* DSP idle mode entry 2: clock domain enables */
#define	DSP_CLKM_DSP_IDLECT2									MMIO32(DSP_CLKM_BASE + 0x08)
#define	DSP_CLKM_DSP_IDLECT2_EN_WDTCK							BIT(0)							 // Enable DSPWDT_CK
#define	DSP_CLKM_DSP_IDLECT2_EN_XORPCK							BIT(1)							 // Enable DSPXOR_CK
#define	DSP_CLKM_DSP_IDLECT2_EN_GPIOCK							BIT(4)							 // Enable GPIO_CK; clear before sleep modes
#define	DSP_CLKM_DSP_IDLECT2_EN_TIMCK							BIT(5)							 // Enable DSPTIM_CK

/* DSP reset control 2 */
#define	DSP_CLKM_DSP_RSTCT2										MMIO32(DSP_CLKM_BASE + 0x14)
#define	DSP_CLKM_DSP_RSTCT2_PER_EN								BIT(0)							 // Release DSPPER_nRST of the DSP peripherals

/* DSP system status: reset flags, processor state */
#define	DSP_CLKM_DSP_SYSST										MMIO32(DSP_CLKM_BASE + 0x18)
#define	DSP_CLKM_DSP_SYSST_DSP_WDRST							BIT(0)							 // DSP timer/watchdog underflow reset; write 0 to clear
#define	DSP_CLKM_DSP_SYSST_GLOB_SWRST							BIT(1)							 // Global software reset requested; write 0 to clear
#define	DSP_CLKM_DSP_SYSST_ARM_WDRST							BIT(2)							 // MPU timer/watchdog underflow reset; write 0 to clear
#define	DSP_CLKM_DSP_SYSST_DSP_ARM_RST							BIT(3)							 // Hold the MPU in reset; testing and debugging only
#define	DSP_CLKM_DSP_SYSST_EXT_RST								BIT(4)							 // External reset asserted; write 0 to clear
#define	DSP_CLKM_DSP_SYSST_POR									BIT(5)							 // Power-on reset occurred; write 0 to clear
#define	DSP_CLKM_DSP_SYSST_IDLE_ARM								BIT(6)							 // MPU is in idle state
#define	DSP_CLKM_DSP_SYSST_CLOCK_SELECT							GENMASK(13, 11)					 // Clocking scheme
#define	DSP_CLKM_DSP_SYSST_CLOCK_SELECT_SHIFT					11
#define	DSP_CLKM_DSP_SYSST_CLOCK_SELECT_FULLY_SYNCHRONOUS		0x0
#define	DSP_CLKM_DSP_SYSST_CLOCK_SELECT_SYNCHRONOUS_SCALABLE	0x1000


// MCBSP1
// Multichannel buffered serial port McBSP1-3 (SPRU708 Tables 5, 16, 32; bit fields from SPRU592E chapter 12)
#define	MCBSP1_BASE							0xE1011800
#define	MCBSP1								0xE1011800

#define	MCBSP3_BASE							0xE1017000
#define	MCBSP3								0xE1017000

#define	MCBSP2_BASE							0xFFFB1000
#define	MCBSP2								0xFFFB1000

/* Data receive register 2 */
#define	MCBSP_DRR2(base)					MMIO16((base) + 0x00)

/* Data receive register 1 */
#define	MCBSP_DRR1(base)					MMIO16((base) + 0x02)

/* Data transmit register 2 */
#define	MCBSP_DXR2(base)					MMIO16((base) + 0x04)

/* Data transmit register 1 */
#define	MCBSP_DXR1(base)					MMIO16((base) + 0x06)

/* Serial port control register 2 */
#define	MCBSP_SPCR2(base)					MMIO16((base) + 0x08)
#define	MCBSP_SPCR2_XRST					BIT(0)					 // Transmitter reset, active low
#define	MCBSP_SPCR2_XRDY					BIT(1)					 // Transmitter ready
#define	MCBSP_SPCR2_XEMPTY					BIT(2)					 // Transmitter empty, active low
#define	MCBSP_SPCR2_XSYNCERR				BIT(3)					 // Transmit frame-sync error
#define	MCBSP_SPCR2_XINTM					GENMASK(5, 4)			 // Transmit interrupt mode
#define	MCBSP_SPCR2_XINTM_SHIFT				4
#define	MCBSP_SPCR2_XINTM_XRDY				0x0
#define	MCBSP_SPCR2_XINTM_END_OF_BLOCK		0x10
#define	MCBSP_SPCR2_XINTM_NEW_FRAME			0x20
#define	MCBSP_SPCR2_XINTM_XSYNCERR			0x30
#define	MCBSP_SPCR2_GRST					BIT(6)					 // Sample rate generator reset, active low
#define	MCBSP_SPCR2_FRST					BIT(7)					 // Frame-sync logic reset, active low
#define	MCBSP_SPCR2_SOFT					BIT(8)					 // Soft stop: transmit clock stops after the current word
#define	MCBSP_SPCR2_FREE					BIT(9)					 // Free run: clocks continue on an emulation suspend

/* Serial port control register 1 */
#define	MCBSP_SPCR1(base)					MMIO16((base) + 0x0A)
#define	MCBSP_SPCR1_RRST					BIT(0)					 // Receiver reset, active low
#define	MCBSP_SPCR1_RRDY					BIT(1)					 // Receiver ready
#define	MCBSP_SPCR1_RFULL					BIT(2)					 // Receiver full: RSR and RBR full, DRR not read
#define	MCBSP_SPCR1_RSYNCERR				BIT(3)					 // Receive frame-sync error
#define	MCBSP_SPCR1_RINTM					GENMASK(5, 4)			 // Receive interrupt mode
#define	MCBSP_SPCR1_RINTM_SHIFT				4
#define	MCBSP_SPCR1_RINTM_RRDY				0x0
#define	MCBSP_SPCR1_RINTM_END_OF_BLOCK		0x10
#define	MCBSP_SPCR1_RINTM_NEW_FRAME			0x20
#define	MCBSP_SPCR1_RINTM_RSYNCERR			0x30
#define	MCBSP_SPCR1_DXENA					BIT(7)					 // DX delay enabler
#define	MCBSP_SPCR1_CLKSTP					GENMASK(12, 11)			 // Clock stop mode (SPI)
#define	MCBSP_SPCR1_CLKSTP_SHIFT			11
#define	MCBSP_SPCR1_CLKSTP_DISABLED			0x0
#define	MCBSP_SPCR1_CLKSTP_NO_DELAY			0x1000
#define	MCBSP_SPCR1_CLKSTP_HALF_CYCLE_DELAY	0x1800
#define	MCBSP_SPCR1_RJUST					GENMASK(14, 13)			 // Receive sign-extension and justification mode
#define	MCBSP_SPCR1_RJUST_SHIFT				13
#define	MCBSP_SPCR1_RJUST_RIGHT_ZERO		0x0
#define	MCBSP_SPCR1_RJUST_RIGHT_SIGN		0x2000
#define	MCBSP_SPCR1_RJUST_LEFT_ZERO			0x4000
#define	MCBSP_SPCR1_DLB						BIT(15)					 // Digital loopback mode

/* Receive control register 2 */
#define	MCBSP_RCR2(base)					MMIO16((base) + 0x0C)
#define	MCBSP_RCR2_RDATDLY					GENMASK(1, 0)			 // Receive data delay
#define	MCBSP_RCR2_RDATDLY_SHIFT			0
#define	MCBSP_RCR2_RDATDLY_DELAY_0			0x0
#define	MCBSP_RCR2_RDATDLY_DELAY_1			0x1
#define	MCBSP_RCR2_RDATDLY_DELAY_2			0x2
#define	MCBSP_RCR2_RFIG						BIT(2)					 // Receive frame-sync ignore
#define	MCBSP_RCR2_RCOMPAND					GENMASK(4, 3)			 // Receive companding mode
#define	MCBSP_RCR2_RCOMPAND_SHIFT			3
#define	MCBSP_RCR2_RCOMPAND_NONE_MSB_FIRST	0x0
#define	MCBSP_RCR2_RCOMPAND_NONE_LSB_FIRST	0x8
#define	MCBSP_RCR2_RCOMPAND_ULAW			0x10
#define	MCBSP_RCR2_RCOMPAND_ALAW			0x18
#define	MCBSP_RCR2_RWDLEN2					GENMASK(7, 5)			 // Receive word length 2
#define	MCBSP_RCR2_RWDLEN2_SHIFT			5
#define	MCBSP_RCR2_RWDLEN2_BITS_8			0x0
#define	MCBSP_RCR2_RWDLEN2_BITS_12			0x20
#define	MCBSP_RCR2_RWDLEN2_BITS_16			0x40
#define	MCBSP_RCR2_RWDLEN2_BITS_20			0x60
#define	MCBSP_RCR2_RWDLEN2_BITS_24			0x80
#define	MCBSP_RCR2_RWDLEN2_BITS_32			0xA0
#define	MCBSP_RCR2_RFRLEN2					GENMASK(14, 8)			 // Receive frame length 2: words in phase 2 minus 1
#define	MCBSP_RCR2_RFRLEN2_SHIFT			8
#define	MCBSP_RCR2_RPHASE					BIT(15)					 // Receive phase number
#define	MCBSP_RCR2_RPHASE_SINGLE			0x0
#define	MCBSP_RCR2_RPHASE_DUAL				0x8000

/* Receive control register 1 */
#define	MCBSP_RCR1(base)					MMIO16((base) + 0x0E)
#define	MCBSP_RCR1_RWDLEN1					GENMASK(7, 5)			 // Receive word length 1
#define	MCBSP_RCR1_RWDLEN1_SHIFT			5
#define	MCBSP_RCR1_RWDLEN1_BITS_8			0x0
#define	MCBSP_RCR1_RWDLEN1_BITS_12			0x20
#define	MCBSP_RCR1_RWDLEN1_BITS_16			0x40
#define	MCBSP_RCR1_RWDLEN1_BITS_20			0x60
#define	MCBSP_RCR1_RWDLEN1_BITS_24			0x80
#define	MCBSP_RCR1_RWDLEN1_BITS_32			0xA0
#define	MCBSP_RCR1_RFRLEN1					GENMASK(14, 8)			 // Receive frame length 1: words in phase 1 minus 1
#define	MCBSP_RCR1_RFRLEN1_SHIFT			8

/* Transmit control register 2 */
#define	MCBSP_XCR2(base)					MMIO16((base) + 0x10)
#define	MCBSP_XCR2_XDATDLY					GENMASK(1, 0)			 // Transmit data delay
#define	MCBSP_XCR2_XDATDLY_SHIFT			0
#define	MCBSP_XCR2_XDATDLY_DELAY_0			0x0
#define	MCBSP_XCR2_XDATDLY_DELAY_1			0x1
#define	MCBSP_XCR2_XDATDLY_DELAY_2			0x2
#define	MCBSP_XCR2_XFIG						BIT(2)					 // Transmit frame-sync ignore
#define	MCBSP_XCR2_XCOMPAND					GENMASK(4, 3)			 // Transmit companding mode
#define	MCBSP_XCR2_XCOMPAND_SHIFT			3
#define	MCBSP_XCR2_XCOMPAND_NONE_MSB_FIRST	0x0
#define	MCBSP_XCR2_XCOMPAND_NONE_LSB_FIRST	0x8
#define	MCBSP_XCR2_XCOMPAND_ULAW			0x10
#define	MCBSP_XCR2_XCOMPAND_ALAW			0x18
#define	MCBSP_XCR2_XWDLEN2					GENMASK(7, 5)			 // Transmit word length 2
#define	MCBSP_XCR2_XWDLEN2_SHIFT			5
#define	MCBSP_XCR2_XWDLEN2_BITS_8			0x0
#define	MCBSP_XCR2_XWDLEN2_BITS_12			0x20
#define	MCBSP_XCR2_XWDLEN2_BITS_16			0x40
#define	MCBSP_XCR2_XWDLEN2_BITS_20			0x60
#define	MCBSP_XCR2_XWDLEN2_BITS_24			0x80
#define	MCBSP_XCR2_XWDLEN2_BITS_32			0xA0
#define	MCBSP_XCR2_XFRLEN2					GENMASK(14, 8)			 // Transmit frame length 2: words in phase 2 minus 1
#define	MCBSP_XCR2_XFRLEN2_SHIFT			8
#define	MCBSP_XCR2_XPHASE					BIT(15)					 // Transmit phase number
#define	MCBSP_XCR2_XPHASE_SINGLE			0x0
#define	MCBSP_XCR2_XPHASE_DUAL				0x8000

/* Transmit control register 1 */
#define	MCBSP_XCR1(base)					MMIO16((base) + 0x12)
#define	MCBSP_XCR1_XWDLEN1					GENMASK(7, 5)			 // Transmit word length 1
#define	MCBSP_XCR1_XWDLEN1_SHIFT			5
#define	MCBSP_XCR1_XWDLEN1_BITS_8			0x0
#define	MCBSP_XCR1_XWDLEN1_BITS_12			0x20
#define	MCBSP_XCR1_XWDLEN1_BITS_16			0x40
#define	MCBSP_XCR1_XWDLEN1_BITS_20			0x60
#define	MCBSP_XCR1_XWDLEN1_BITS_24			0x80
#define	MCBSP_XCR1_XWDLEN1_BITS_32			0xA0
#define	MCBSP_XCR1_XFRLEN1					GENMASK(14, 8)			 // Transmit frame length 1: words in phase 1 minus 1
#define	MCBSP_XCR1_XFRLEN1_SHIFT			8

/* Sample rate generator register 2 */
#define	MCBSP_SRGR2(base)					MMIO16((base) + 0x14)
#define	MCBSP_SRGR2_FPER					GENMASK(11, 0)			 // Frame-sync period for FSG minus 1, in CLKG periods
#define	MCBSP_SRGR2_FPER_SHIFT				0
#define	MCBSP_SRGR2_FSGM					BIT(12)					 // Transmit frame-sync mode: 0 on DXR-to-XSR copy, 1 from FSG
#define	MCBSP_SRGR2_CLKSM					BIT(13)					 // Sample rate generator input clock mode, with PCR0.SCLKME
#define	MCBSP_SRGR2_CLKSM_CLKS				0x0
#define	MCBSP_SRGR2_CLKSM_INTERNAL			0x2000
#define	MCBSP_SRGR2_CLKSP					BIT(14)					 // CLKS pin polarity
#define	MCBSP_SRGR2_CLKSP_RISING			0x0
#define	MCBSP_SRGR2_CLKSP_FALLING			0x4000
#define	MCBSP_SRGR2_GSYNC					BIT(15)					 // Sample rate generator clock synchronization

/* Sample rate generator register 1 */
#define	MCBSP_SRGR1(base)					MMIO16((base) + 0x16)
#define	MCBSP_SRGR1_CLKGDV					GENMASK(7, 0)			 // Divide-down value for CLKG minus 1
#define	MCBSP_SRGR1_CLKGDV_SHIFT			0
#define	MCBSP_SRGR1_FWID					GENMASK(15, 8)			 // Frame-sync pulse width for FSG minus 1, in CLKG periods
#define	MCBSP_SRGR1_FWID_SHIFT				8

/* Multichannel control register 2 */
#define	MCBSP_MCR2(base)					MMIO16((base) + 0x18)
#define	MCBSP_MCR2_XMCM						GENMASK(1, 0)			 // Transmit multichannel selection mode
#define	MCBSP_MCR2_XMCM_SHIFT				0
#define	MCBSP_MCR2_XMCM_OFF					0x0
#define	MCBSP_MCR2_XMCM_ENABLE_SELECTED		0x1
#define	MCBSP_MCR2_XMCM_UNMASK_SELECTED		0x2
#define	MCBSP_MCR2_XMCM_SYMMETRIC			0x3
#define	MCBSP_MCR2_XCBLK					GENMASK(4, 2)			 // Transmit current block indicator: block 0-7 (16 channels each)
#define	MCBSP_MCR2_XCBLK_SHIFT				2
#define	MCBSP_MCR2_XPABLK					GENMASK(6, 5)			 // Transmit partition A block
#define	MCBSP_MCR2_XPABLK_SHIFT				5
#define	MCBSP_MCR2_XPABLK_BLOCK_0			0x0
#define	MCBSP_MCR2_XPABLK_BLOCK_2			0x20
#define	MCBSP_MCR2_XPABLK_BLOCK_4			0x40
#define	MCBSP_MCR2_XPABLK_BLOCK_6			0x60
#define	MCBSP_MCR2_XPBBLK					GENMASK(8, 7)			 // Transmit partition B block
#define	MCBSP_MCR2_XPBBLK_SHIFT				7
#define	MCBSP_MCR2_XPBBLK_BLOCK_1			0x0
#define	MCBSP_MCR2_XPBBLK_BLOCK_3			0x80
#define	MCBSP_MCR2_XPBBLK_BLOCK_5			0x100
#define	MCBSP_MCR2_XPBBLK_BLOCK_7			0x180
#define	MCBSP_MCR2_XMCME					BIT(9)					 // Transmit multichannel partition mode
#define	MCBSP_MCR2_XMCME_PARTITIONS_2		0x0
#define	MCBSP_MCR2_XMCME_PARTITIONS_8		0x200

/* Multichannel control register 1 */
#define	MCBSP_MCR1(base)					MMIO16((base) + 0x1A)
#define	MCBSP_MCR1_RMCM						BIT(0)					 // Receive multichannel selection mode
#define	MCBSP_MCR1_RMCM_ALL					0x0
#define	MCBSP_MCR1_RMCM_SELECTED			0x1
#define	MCBSP_MCR1_RCBLK					GENMASK(4, 2)			 // Receive current block indicator: block 0-7 (16 channels each)
#define	MCBSP_MCR1_RCBLK_SHIFT				2
#define	MCBSP_MCR1_RPABLK					GENMASK(6, 5)			 // Receive partition A block
#define	MCBSP_MCR1_RPABLK_SHIFT				5
#define	MCBSP_MCR1_RPABLK_BLOCK_0			0x0
#define	MCBSP_MCR1_RPABLK_BLOCK_2			0x20
#define	MCBSP_MCR1_RPABLK_BLOCK_4			0x40
#define	MCBSP_MCR1_RPABLK_BLOCK_6			0x60
#define	MCBSP_MCR1_RPBBLK					GENMASK(8, 7)			 // Receive partition B block
#define	MCBSP_MCR1_RPBBLK_SHIFT				7
#define	MCBSP_MCR1_RPBBLK_BLOCK_1			0x0
#define	MCBSP_MCR1_RPBBLK_BLOCK_3			0x80
#define	MCBSP_MCR1_RPBBLK_BLOCK_5			0x100
#define	MCBSP_MCR1_RPBBLK_BLOCK_7			0x180
#define	MCBSP_MCR1_RMCME					BIT(9)					 // Receive multichannel partition mode
#define	MCBSP_MCR1_RMCME_PARTITIONS_2		0x0
#define	MCBSP_MCR1_RMCME_PARTITIONS_8		0x200

/* Receive channel enable register partition A */
#define	MCBSP_RCERA(base)					MMIO16((base) + 0x1C)

/* Receive channel enable register partition B */
#define	MCBSP_RCERB(base)					MMIO16((base) + 0x1E)

/* Transmit channel enable register partition A */
#define	MCBSP_XCERA(base)					MMIO16((base) + 0x20)

/* Transmit channel enable register partition B */
#define	MCBSP_XCERB(base)					MMIO16((base) + 0x22)

/* Pin control register 0 */
#define	MCBSP_PCR0(base)					MMIO16((base) + 0x24)
#define	MCBSP_PCR0_CLKRP					BIT(0)					 // Receive clock polarity: 0 samples receive data on the falling edge of CLKR
#define	MCBSP_PCR0_CLKXP					BIT(1)					 // Transmit clock polarity: edge that drives transmit data
#define	MCBSP_PCR0_CLKXP_RISING				0x0
#define	MCBSP_PCR0_CLKXP_FALLING			0x2
#define	MCBSP_PCR0_FSRP						BIT(2)					 // Receive frame-sync polarity
#define	MCBSP_PCR0_FSRP_ACTIVE_HIGH			0x0
#define	MCBSP_PCR0_FSRP_ACTIVE_LOW			0x4
#define	MCBSP_PCR0_FSXP						BIT(3)					 // Transmit frame-sync polarity
#define	MCBSP_PCR0_FSXP_ACTIVE_HIGH			0x0
#define	MCBSP_PCR0_FSXP_ACTIVE_LOW			0x8
#define	MCBSP_PCR0_DRSTAT					BIT(4)					 // DR pin status
#define	MCBSP_PCR0_DXSTAT					BIT(5)					 // DX pin status
#define	MCBSP_PCR0_CLKSSTAT					BIT(6)					 // CLKS pin status
#define	MCBSP_PCR0_SCLKME					BIT(7)					 // Sample rate generator input clock mode, with SRGR2.CLKSM
#define	MCBSP_PCR0_CLKRM					BIT(8)					 // Receive clock mode
#define	MCBSP_PCR0_CLKXM					BIT(9)					 // Transmit clock mode
#define	MCBSP_PCR0_CLKXM_EXTERNAL			0x0
#define	MCBSP_PCR0_CLKXM_INTERNAL			0x200
#define	MCBSP_PCR0_FSRM						BIT(10)					 // Receive frame-sync mode
#define	MCBSP_PCR0_FSRM_EXTERNAL			0x0
#define	MCBSP_PCR0_FSRM_INTERNAL			0x400
#define	MCBSP_PCR0_FSXM						BIT(11)					 // Transmit frame-sync mode
#define	MCBSP_PCR0_FSXM_EXTERNAL			0x0
#define	MCBSP_PCR0_FSXM_INTERNAL			0x800
#define	MCBSP_PCR0_RIOEN					BIT(12)					 // Receive I/O enable: CLKR, FSR, DR as GPIO while RRST = 0
#define	MCBSP_PCR0_RIOEN_SERIAL_PORT		0x0
#define	MCBSP_PCR0_RIOEN_GPIO				0x1000
#define	MCBSP_PCR0_XIOEN					BIT(13)					 // Transmit I/O enable: CLKX, FSX, DX as GPIO while XRST = 0
#define	MCBSP_PCR0_XIOEN_SERIAL_PORT		0x0
#define	MCBSP_PCR0_XIOEN_GPIO				0x2000

/* Receive channel enable register partition C */
#define	MCBSP_RCERC(base)					MMIO16((base) + 0x26)

/* Receive channel enable register partition D */
#define	MCBSP_RCERD(base)					MMIO16((base) + 0x28)

/* Transmit channel enable register partition C */
#define	MCBSP_XCERC(base)					MMIO16((base) + 0x2A)

/* Transmit channel enable register partition D */
#define	MCBSP_XCERD(base)					MMIO16((base) + 0x2C)

/* Receive channel enable register partition E */
#define	MCBSP_RCERE(base)					MMIO16((base) + 0x2E)

/* Receive channel enable register partition F */
#define	MCBSP_RCERF(base)					MMIO16((base) + 0x30)

/* Transmit channel enable register partition E */
#define	MCBSP_XCERE(base)					MMIO16((base) + 0x32)

/* Transmit channel enable register partition F */
#define	MCBSP_XCERF(base)					MMIO16((base) + 0x34)

/* Receive channel enable register partition G */
#define	MCBSP_RCERG(base)					MMIO16((base) + 0x36)

/* Receive channel enable register partition H */
#define	MCBSP_RCERH(base)					MMIO16((base) + 0x38)

/* Transmit channel enable register partition G */
#define	MCBSP_XCERG(base)					MMIO16((base) + 0x3A)

/* Transmit channel enable register partition H */
#define	MCBSP_XCERH(base)					MMIO16((base) + 0x3C)


// MCSI2
// Multichannel serial interface MCSI1 (Bluetooth) and MCSI2 (modem) (SPRU685A Tables 1-9, 16)
#define	MCSI2_BASE											0xE1012000
#define	MCSI2												0xE1012000

#define	MCSI1_BASE											0xE1012800
#define	MCSI1												0xE1012800

/* Activity control */
#define	MCSI_CONTROL_REG(base)								MMIO16((base) + 0x00)
#define	MCSI_CONTROL_REG_MCSI_clk_enable					BIT(0)								 // Enable clock of the MCSI
#define	MCSI_CONTROL_REG_SW_RESET							BIT(1)								 // Asynchronous reset of the MCSI, applied while set; clears MCSI_clk_enable and STATUS_REG

/* Main parameters */
#define	MCSI_MAIN_PARAMETERS_REG(base)						MMIO16((base) + 0x02)
#define	MCSI_MAIN_PARAMETERS_REG_WORD_SIZE					GENMASK(3, 0)						 // Word size in bits minus 1 (2 to 15)
#define	MCSI_MAIN_PARAMETERS_REG_WORD_SIZE_SHIFT			0
#define	MCSI_MAIN_PARAMETERS_REG_clock_polarity				BIT(4)								 // Clock edge selection
#define	MCSI_MAIN_PARAMETERS_REG_clock_polarity_POSITIVE	0x0
#define	MCSI_MAIN_PARAMETERS_REG_clock_polarity_NEGATIVE	0x10
#define	MCSI_MAIN_PARAMETERS_REG_FRAME_MODE					BIT(5)								 // Frame mode
#define	MCSI_MAIN_PARAMETERS_REG_FRAME_MODE_BURST			0x0
#define	MCSI_MAIN_PARAMETERS_REG_FRAME_MODE_CONTINUOUS		0x20
#define	MCSI_MAIN_PARAMETERS_REG_MCSI_MODE					BIT(6)								 // Interface transmission mode
#define	MCSI_MAIN_PARAMETERS_REG_MCSI_MODE_SLAVE			0x0
#define	MCSI_MAIN_PARAMETERS_REG_MCSI_MODE_MASTER			0x40
#define	MCSI_MAIN_PARAMETERS_REG_MULTI						BIT(7)								 // Frame structure
#define	MCSI_MAIN_PARAMETERS_REG_MULTI_SINGLE				0x0
#define	MCSI_MAIN_PARAMETERS_REG_MULTI_MULTI				0x80
#define	MCSI_MAIN_PARAMETERS_REG_fsynch_size				BIT(8)								 // Frame-synchronization pulse shape
#define	MCSI_MAIN_PARAMETERS_REG_fsynch_size_SHORT			0x0
#define	MCSI_MAIN_PARAMETERS_REG_fsynch_size_LONG			0x100
#define	MCSI_MAIN_PARAMETERS_REG_fsynch_mode				BIT(9)								 // Frame-synchronization pulse position
#define	MCSI_MAIN_PARAMETERS_REG_fsynch_mode_NORMAL			0x0
#define	MCSI_MAIN_PARAMETERS_REG_fsynch_mode_ALTERNATE		0x200
#define	MCSI_MAIN_PARAMETERS_REG_fsynch_polarity			BIT(10)								 // Frame-synchronization pulse polarity
#define	MCSI_MAIN_PARAMETERS_REG_fsynch_polarity_POSITIVE	0x0
#define	MCSI_MAIN_PARAMETERS_REG_fsynch_polarity_NEGATIVE	0x400
#define	MCSI_MAIN_PARAMETERS_REG_DMA_ENABLE					GENMASK(15, 14)						 // DMA enable: bit 14 transmit, bit 15 receive
#define	MCSI_MAIN_PARAMETERS_REG_DMA_ENABLE_SHIFT			14
#define	MCSI_MAIN_PARAMETERS_REG_DMA_ENABLE_NONE			0x0
#define	MCSI_MAIN_PARAMETERS_REG_DMA_ENABLE_TX				0x4000
#define	MCSI_MAIN_PARAMETERS_REG_DMA_ENABLE_RX				0x8000
#define	MCSI_MAIN_PARAMETERS_REG_DMA_ENABLE_TX_RX			0xC000

/* Interrupt masks */
#define	MCSI_INTERRUPTS_REG(base)							MMIO16((base) + 0x04)
#define	MCSI_INTERRUPTS_REG_NB_CHAN_IT_RX					GENMASK(3, 0)						 // Channel number for receive interrupt generation
#define	MCSI_INTERRUPTS_REG_NB_CHAN_IT_RX_SHIFT				0
#define	MCSI_INTERRUPTS_REG_Number_channel_for_it_tx		GENMASK(7, 4)						 // Channel number for transmit interrupt generation
#define	MCSI_INTERRUPTS_REG_Number_channel_for_it_tx_SHIFT	4
#define	MCSI_INTERRUPTS_REG_mask_it_rx						BIT(8)								 // Receive interrupt mask, 0 masks
#define	MCSI_INTERRUPTS_REG_mask_it_tx						BIT(9)								 // Transmit interrupt mask, 0 masks
#define	MCSI_INTERRUPTS_REG_mask_it_error					BIT(10)								 // Frame duration error interrupt mask, 0 masks

/* Channel selection; multichannel mode only */
#define	MCSI_CHANNEL_USED_REG(base)							MMIO16((base) + 0x06)
#define	MCSI_CHANNEL_USED_REG_use_ch0						BIT(0)								 // Channel 0 used
#define	MCSI_CHANNEL_USED_REG_use_ch1						BIT(1)								 // Channel 1 used
#define	MCSI_CHANNEL_USED_REG_use_ch2						BIT(2)								 // Channel 2 used
#define	MCSI_CHANNEL_USED_REG_use_ch3						BIT(3)								 // Channel 3 used
#define	MCSI_CHANNEL_USED_REG_use_ch4						BIT(4)								 // Channel 4 used
#define	MCSI_CHANNEL_USED_REG_use_ch5						BIT(5)								 // Channel 5 used
#define	MCSI_CHANNEL_USED_REG_use_ch6						BIT(6)								 // Channel 6 used
#define	MCSI_CHANNEL_USED_REG_use_ch7						BIT(7)								 // Channel 7 used
#define	MCSI_CHANNEL_USED_REG_use_ch8						BIT(8)								 // Channel 8 used
#define	MCSI_CHANNEL_USED_REG_use_ch9						BIT(9)								 // Channel 9 used
#define	MCSI_CHANNEL_USED_REG_use_ch10						BIT(10)								 // Channel 10 used
#define	MCSI_CHANNEL_USED_REG_use_ch11						BIT(11)								 // Channel 11 used
#define	MCSI_CHANNEL_USED_REG_use_ch12						BIT(12)								 // Channel 12 used
#define	MCSI_CHANNEL_USED_REG_use_ch13						BIT(13)								 // Channel 13 used
#define	MCSI_CHANNEL_USED_REG_use_ch14						BIT(14)								 // Channel 14 used
#define	MCSI_CHANNEL_USED_REG_use_ch15						BIT(15)								 // Channel 15 used

/* Oversized frame dimension */
#define	MCSI_OVER_CLOCK_REG(base)							MMIO16((base) + 0x08)
#define	MCSI_OVER_CLOCK_REG_over_clock						GENMASK(9, 0)						 // Overhead clock periods at the end of each frame (0 to 1023)
#define	MCSI_OVER_CLOCK_REG_over_clock_SHIFT				0

/* Clock frequency; master mode only */
#define	MCSI_CLOCK_FREQUENCY_REG(base)						MMIO16((base) + 0x0A)
#define	MCSI_CLOCK_FREQUENCY_REG_clk_freq					GENMASK(10, 0)						 // Division factor of the 12-MHz reference clock (2 to 2047)
#define	MCSI_CLOCK_FREQUENCY_REG_clk_freq_SHIFT				0

/* Interface status */
#define	MCSI_STATUS_REG(base)								MMIO16((base) + 0x0C)
#define	MCSI_STATUS_REG_FRAME_ERROR							BIT(0)								 // Wrong frame duration
#define	MCSI_STATUS_REG_Error_type_few_many					BIT(1)								 // Frame duration error type
#define	MCSI_STATUS_REG_Error_type_few_many_SHORT			0x0
#define	MCSI_STATUS_REG_Error_type_few_many_LONG			0x2
#define	MCSI_STATUS_REG_RX_READY							BIT(2)								 // Receive interrupt occurred
#define	MCSI_STATUS_REG_RX_overflow							BIT(3)								 // Receive overflow
#define	MCSI_STATUS_REG_TX_READY							BIT(4)								 // Transmit interrupt occurred
#define	MCSI_STATUS_REG_TX_underflow						BIT(5)								 // Transmit underflow

/* Transmit word, channels 0-15 */
#define	MCSI_TX(base, n)									MMIO16(base + 0x40 + ((n) * 0x2))

/* Receive word, channels 0-15 */
#define	MCSI_RX(base, n)									MMIO16(base + 0x60 + ((n) * 0x2))


// UART1
// UART modem/autobaud (UART1, UART2) and UART/IrDA (UART3) (SPRU676 sections 3 and 7)
#define	UART1_BASE								0xFFFB0000
#define	UART1									0xFFFB0000

#define	UART2_BASE								0xFFFB0800
#define	UART2									0xFFFB0800

#define	UART3_BASE								0xFFFB9800
#define	UART3									0xFFFB9800

/* Divisor latch low */
#define	UART_DLL(base)							MMIO8((base) + 0x00)

/* Receive holding */
#define	UART_RHR(base)							MMIO8((base) + 0x00)

/* Transmit holding */
#define	UART_THR(base)							MMIO8((base) + 0x00)

/* Divisor latch high */
#define	UART_DLH(base)							MMIO8((base) + 0x04)

/* Interrupt enable */
#define	UART_IER(base)							MMIO8((base) + 0x04)
#define	UART_IER_RHR_IT							BIT(0)					 // Enables the RHR interrupt and time-out interrupt
#define	UART_IER_THR_IT							BIT(1)					 // Enables the THR interrupt
#define	UART_IER_LAST_RX_BYTE_IT				BIT(2)					 // SIR: enables the last byte of the frame in the RX FIFO interrupt
#define	UART_IER_LINE_STS_IT					BIT(2)					 // Enables the receiver line status interrupt
#define	UART_IER_MODEM_STS_IT					BIT(3)					 // Enables the modem status register interrupt
#define	UART_IER_RX_OVERRUN_IT					BIT(3)					 // SIR: enables the RX overrun interrupt
#define	UART_IER_SLEEP_MODE						BIT(4)					 // Enables sleep mode (stops baud rate clock when the module is inactive)
#define	UART_IER_STS_FIFO_TRIG_IT				BIT(4)					 // SIR: enables the status FIFO trigger level interrupt
#define	UART_IER_TX_UNDERRUN_IT					BIT(5)					 // SIR: enables the TX underrun interrupt
#define	UART_IER_XOFF_IT						BIT(5)					 // Enables the XOFF interrupt
#define	UART_IER_RTS_IT							BIT(6)					 // Enables the RTS interrupt
#define	UART_IER_CTS_IT							BIT(7)					 // Enables the CTS interrupt
#define	UART_IER_EOF_IT							BIT(7)					 // SIR: enables the received EOF interrupt

/* Enhanced feature */
#define	UART_EFR(base)							MMIO8((base) + 0x08)
#define	UART_EFR_SW_FLOW_CONTROL				GENMASK(3, 0)			 // Software flow control options (SPRU676 Table 26)
#define	UART_EFR_SW_FLOW_CONTROL_SHIFT			0
#define	UART_EFR_ENHANCED_EN					BIT(4)					 // Enables writing to IER[7:4], FCR[5:4] and MCR[7:5]
#define	UART_EFR_SPECIAL_CHAR_DETECT			BIT(5)					 // Special character detect enable
#define	UART_EFR_AUTO_RTS_EN					BIT(6)					 // Automatic RTS flow control enable
#define	UART_EFR_AUTO_CTS_EN					BIT(7)					 // Automatic CTS flow control enable

/* FIFO control */
#define	UART_FCR(base)							MMIO8((base) + 0x08)
#define	UART_FCR_FIFO_EN						BIT(0)					 // Enables the transmit and receive FIFOs
#define	UART_FCR_RX_FIFO_CLEAR					BIT(1)					 // Clears the receive FIFO; returns to 0 after clearing
#define	UART_FCR_TX_FIFO_CLEAR					BIT(2)					 // Clears the transmit FIFO; returns to 0 after clearing
#define	UART_FCR_DMA_MODE						BIT(3)					 // DMA mode, used if SCR[0] = 0
#define	UART_FCR_DMA_MODE_MODE_0				0x0
#define	UART_FCR_DMA_MODE_MODE_1				0x8
#define	UART_FCR_TX_FIFO_TRIG					GENMASK(5, 4)			 // TX FIFO trigger level if SCR[6] = 0 and TLR[3:0] = 0
#define	UART_FCR_TX_FIFO_TRIG_SHIFT				4
#define	UART_FCR_TX_FIFO_TRIG_CHARS_8			0x0
#define	UART_FCR_TX_FIFO_TRIG_CHARS_16			0x10
#define	UART_FCR_TX_FIFO_TRIG_CHARS_56			0x20
#define	UART_FCR_TX_FIFO_TRIG_CHARS_60			0x30
#define	UART_FCR_RX_FIFO_TRIG					GENMASK(7, 6)			 // RX FIFO trigger level if SCR[7] = 0 and TLR[7:4] = 0
#define	UART_FCR_RX_FIFO_TRIG_SHIFT				6
#define	UART_FCR_RX_FIFO_TRIG_CHARS_8			0x0
#define	UART_FCR_RX_FIFO_TRIG_CHARS_16			0x40
#define	UART_FCR_RX_FIFO_TRIG_CHARS_56			0x80
#define	UART_FCR_RX_FIFO_TRIG_CHARS_60			0xC0

/* Interrupt identification */
#define	UART_IIR(base)							MMIO8((base) + 0x08)
#define	UART_IIR_IT_PENDING						BIT(0)					 // Interrupt pending
#define	UART_IIR_IT_PENDING_PENDING				0x0
#define	UART_IIR_IT_PENDING_NONE				0x1
#define	UART_IIR_RHR_IT							BIT(0)					 // SIR: RHR interrupt is active
#define	UART_IIR_IT_TYPE						GENMASK(5, 1)			 // Interrupt source
#define	UART_IIR_IT_TYPE_SHIFT					1
#define	UART_IIR_IT_TYPE_MODEM					0x0
#define	UART_IIR_IT_TYPE_THR					0x2
#define	UART_IIR_IT_TYPE_RHR					0x4
#define	UART_IIR_IT_TYPE_LINE_STS				0x6
#define	UART_IIR_IT_TYPE_RX_TIMEOUT				0xC
#define	UART_IIR_IT_TYPE_XOFF					0x10
#define	UART_IIR_IT_TYPE_CTS_RTS_DSR			0x20
#define	UART_IIR_THR_IT							BIT(1)					 // SIR: THR interrupt is active
#define	UART_IIR_RX_FIFO_LAST_BYTE_IT			BIT(2)					 // SIR: last byte of the frame in the RX FIFO interrupt is active
#define	UART_IIR_RX_OE_IT						BIT(3)					 // SIR: RX overrun interrupt is active
#define	UART_IIR_STS_FIFO_IT					BIT(4)					 // SIR: status FIFO trigger level interrupt is active
#define	UART_IIR_TX_UE_IT						BIT(5)					 // SIR: TX underrun interrupt is active
#define	UART_IIR_FCR_MIRROR						GENMASK(7, 6)			 // Mirror the contents of FCR[0] on both bits
#define	UART_IIR_FCR_MIRROR_SHIFT				6
#define	UART_IIR_LINE_STS_IT					BIT(6)					 // SIR: receiver line status interrupt is active
#define	UART_IIR_EOF_IT							BIT(7)					 // SIR: received EOF interrupt is active

/* Line control */
#define	UART_LCR(base)							MMIO8((base) + 0x0C)
#define	UART_LCR_CHAR_LENGTH					GENMASK(1, 0)			 // Word length
#define	UART_LCR_CHAR_LENGTH_SHIFT				0
#define	UART_LCR_CHAR_LENGTH_BITS_5				0x0
#define	UART_LCR_CHAR_LENGTH_BITS_6				0x1
#define	UART_LCR_CHAR_LENGTH_BITS_7				0x2
#define	UART_LCR_CHAR_LENGTH_BITS_8				0x3
#define	UART_LCR_NB_STOP						BIT(2)					 // Number of stop bits
#define	UART_LCR_NB_STOP_STOP_1					0x0
#define	UART_LCR_NB_STOP_STOP_2					0x4
#define	UART_LCR_PARITY_EN						BIT(3)					 // Parity enable
#define	UART_LCR_PARITY_TYPE1					BIT(4)					 // Parity type
#define	UART_LCR_PARITY_TYPE1_ODD				0x0
#define	UART_LCR_PARITY_TYPE1_EVEN				0x10
#define	UART_LCR_PARITY_TYPE2					BIT(5)					 // Forced parity: LCR[5:4] = 10 forces 1, 11 forces 0
#define	UART_LCR_BREAK_EN						BIT(6)					 // Forces the transmitter output low
#define	UART_LCR_DIV_EN							BIT(7)					 // Divisor latch enable: access to DLL, DLH and other registers

/* Line control written as a whole to select a register map */
#define	UART_LCR_MODE(base)						MMIO8((base) + 0x0C)
#define	UART_LCR_MODE_MODE						GENMASK(7, 0)			 // Register map
#define	UART_LCR_MODE_MODE_SHIFT				0
#define	UART_LCR_MODE_MODE_CONFIG_B				0xBF

/* Modem control */
#define	UART_MCR(base)							MMIO8((base) + 0x10)
#define	UART_MCR_DTR							BIT(0)					 // Forces DTR output to active (low)
#define	UART_MCR_RTS							BIT(1)					 // Forces RTS output to active (low)
#define	UART_MCR_LOOPBACK_EN					BIT(4)					 // Enables the local loopback mode
#define	UART_MCR_XON_EN							BIT(5)					 // Enables XON for any function
#define	UART_MCR_TCR_TLR						BIT(6)					 // Enables access to the TCR and TLR registers
#define	UART_MCR_CLKSEL							BIT(7)					 // Divides clock input by 4

/* XON1 character; ADDR1 address 1 in UART3 SIR mode */
#define	UART_XON1(base)							MMIO8((base) + 0x10)

/* Line status */
#define	UART_LSR(base)							MMIO8((base) + 0x14)
#define	UART_LSR_RX_FIFO_E						BIT(0)					 // At least one data character is in the RX FIFO
#define	UART_LSR_RX_OE							BIT(1)					 // Overrun error
#define	UART_LSR_RX_PE							BIT(2)					 // Parity error in the data being read from the RX FIFO
#define	UART_LSR_RX_FE							BIT(3)					 // Framing error in the data being read from the RX FIFO
#define	UART_LSR_RX_BI							BIT(4)					 // Break detected
#define	UART_LSR_TX_FIFO_E						BIT(5)					 // Transmit hold register is empty
#define	UART_LSR_TX_SR_E						BIT(6)					 // Transmitter hold and shift registers are empty
#define	UART_LSR_RX_FIFO_STS					BIT(7)					 // At least one parity error, framing error or break indication in the RX FIFO

/* Line status in SIR mode (UART3 only) */
#define	UART_SIR_LSR(base)						MMIO8((base) + 0x14)
#define	UART_SIR_LSR_RX_FIFO_E					BIT(0)					 // No data is in the RX FIFO
#define	UART_SIR_LSR_STS_FIFO_E					BIT(1)					 // Status FIFO is empty
#define	UART_SIR_LSR_CRC						BIT(2)					 // CRC error in the frame at the top of the status FIFO
#define	UART_SIR_LSR_ABORT						BIT(3)					 // Abort pattern received
#define	UART_SIR_LSR_FRAME_TOO_LONG				BIT(4)					 // Frame-too-long error in the frame at the top of the status FIFO
#define	UART_SIR_LSR_RX_LAST_BYTE				BIT(5)					 // Last byte of a frame received from the FIFO
#define	UART_SIR_LSR_STS_FIFO_FULL				BIT(6)					 // Status FIFO is full
#define	UART_SIR_LSR_THR_EMPTY					BIT(7)					 // Transmit hold register is empty

/* XON2 character; ADDR2 address 2 in UART3 SIR mode */
#define	UART_XON2(base)							MMIO8((base) + 0x14)

/* Modem status */
#define	UART_MSR(base)							MMIO8((base) + 0x18)
#define	UART_MSR_CTS_STS						BIT(0)					 // CTS input (or MCR[1] in loopback) has changed state; cleared on read
#define	UART_MSR_DSR_STS						BIT(1)					 // DSR input (or MCR[0] in loopback) has changed state; cleared on read
#define	UART_MSR_NCTS_STS						BIT(4)					 // Complement of the CTS input
#define	UART_MSR_NDSR_STS						BIT(5)					 // Complement of the DSR input

/* Transmission control */
#define	UART_TCR(base)							MMIO8((base) + 0x18)
#define	UART_TCR_RX_FIFO_TRIG_HALT				GENMASK(3, 0)			 // RX FIFO trigger level to halt transmission, in steps of 4
#define	UART_TCR_RX_FIFO_TRIG_HALT_SHIFT		0
#define	UART_TCR_RX_FIFO_TRIG_START				GENMASK(7, 4)			 // RX FIFO trigger level to restore transmission, in steps of 4
#define	UART_TCR_RX_FIFO_TRIG_START_SHIFT		4

/* XOFF1 character */
#define	UART_XOFF1(base)						MMIO8((base) + 0x18)

/* Scratchpad */
#define	UART_SPR(base)							MMIO8((base) + 0x1C)

/* Trigger level */
#define	UART_TLR(base)							MMIO8((base) + 0x1C)
#define	UART_TLR_TX_FIFO_TRIG_DMA				GENMASK(3, 0)			 // Transmit FIFO trigger level
#define	UART_TLR_TX_FIFO_TRIG_DMA_SHIFT			0
#define	UART_TLR_RX_FIFO_TRIG_DMA				GENMASK(7, 4)			 // Receive FIFO trigger level
#define	UART_TLR_RX_FIFO_TRIG_DMA_SHIFT			4

/* XOFF2 character */
#define	UART_XOFF2(base)						MMIO8((base) + 0x1C)

/* Mode definition 1 */
#define	UART_MDR1(base)							MMIO8((base) + 0x20)
#define	UART_MDR1_MODE_SELECT					GENMASK(2, 0)			 // Mode of operation
#define	UART_MDR1_MODE_SELECT_SHIFT				0
#define	UART_MDR1_MODE_SELECT_UART				0x0
#define	UART_MDR1_MODE_SELECT_SIR				0x1
#define	UART_MDR1_MODE_SELECT_UART_AUTOBAUD		0x2
#define	UART_MDR1_MODE_SELECT_DISABLE			0x7
#define	UART_MDR1_IR_SLEEP						BIT(3)					 // UART3: SIR sleep mode enable
#define	UART_MDR1_SCT							BIT(5)					 // UART3: store and control the SIR transmission
#define	UART_MDR1_SCT_THR_WRITE					0x0
#define	UART_MDR1_SCT_ACREG						0x20
#define	UART_MDR1_FRAME_END_MODE				BIT(7)					 // UART3: frame closing method
#define	UART_MDR1_FRAME_END_MODE_FRAME_LENGTH	0x0
#define	UART_MDR1_FRAME_END_MODE_SET_EOT		0x80

/* Mode definition 2 (UART3 only) */
#define	UART_MDR2(base)							MMIO8((base) + 0x24)
#define	UART_MDR2_STS_FIFO_TRIG					GENMASK(2, 1)			 // Frame status FIFO threshold
#define	UART_MDR2_STS_FIFO_TRIG_SHIFT			1
#define	UART_MDR2_STS_FIFO_TRIG_ENTRIES_1		0x0
#define	UART_MDR2_STS_FIFO_TRIG_ENTRIES_4		0x2
#define	UART_MDR2_STS_FIFO_TRIG_ENTRIES_7		0x4
#define	UART_MDR2_STS_FIFO_TRIG_ENTRIES_8		0x6
#define	UART_MDR2_DIV_1_6M						GENMASK(4, 3)			 // MSB part of DIV_1.6
#define	UART_MDR2_DIV_1_6M_SHIFT				3

/* Status FIFO line status (UART3 only) */
#define	UART_SFLSR(base)						MMIO8((base) + 0x28)
#define	UART_SFLSR_CRC_ERROR					BIT(1)					 // CRC error in the frame at the top of the FIFO
#define	UART_SFLSR_ABORT_DETECT					BIT(2)					 // Abort pattern detected in the frame at the top of the FIFO
#define	UART_SFLSR_FRAME_LENGTH_ERROR			BIT(3)					 // Frame-length error in the frame at the top of the FIFO
#define	UART_SFLSR_OE_ERROR						BIT(4)					 // Overrun error in the RX FIFO when the frame at the top of the FIFO was received

/* Transmit frame length low (UART3 only) */
#define	UART_TXFLL(base)						MMIO8((base) + 0x28)

/* Resume: dummy read restarts the halted TX or RX (UART3 only) */
#define	UART_RESUME(base)						MMIO8((base) + 0x2C)

/* Transmit frame length high (UART3 only) */
#define	UART_TXFLH(base)						MMIO8((base) + 0x2C)
#define	UART_TXFLH_TXFLH						GENMASK(4, 0)			 // MSB part of the frame length
#define	UART_TXFLH_TXFLH_SHIFT					0

/* Received frame length low (UART3 only) */
#define	UART_RXFLL(base)						MMIO8((base) + 0x30)

/* Status FIFO low: LSB part of the frame length (UART3 only) */
#define	UART_SFREGL(base)						MMIO8((base) + 0x30)

/* Received frame length high (UART3 only) */
#define	UART_RXFLH(base)						MMIO8((base) + 0x34)
#define	UART_RXFLH_RXFLH						GENMASK(3, 0)			 // MSB part of the maximum receive frame length
#define	UART_RXFLH_RXFLH_SHIFT					0

/* Status FIFO high (UART3 only) */
#define	UART_SFREGH(base)						MMIO8((base) + 0x34)
#define	UART_SFREGH_SFREGH						GENMASK(3, 0)			 // MSB part of the frame length
#define	UART_SFREGH_SFREGH_SHIFT				0

/* BOF control (UART3 only) */
#define	UART_BLR(base)							MMIO8((base) + 0x38)
#define	UART_BLR_XBOF_TYPE						BIT(6)					 // SIR XBOF select
#define	UART_BLR_XBOF_TYPE_FF					0x0
#define	UART_BLR_XBOF_TYPE_C0					0x40
#define	UART_BLR_STS_FIFO_RESET					BIT(7)					 // Status FIFO reset; self-clearing

/* Autobauding status (UART1 and UART2 only) */
#define	UART_UASR(base)							MMIO8((base) + 0x38)
#define	UART_UASR_SPEED							GENMASK(4, 0)			 // Identified speed
#define	UART_UASR_SPEED_SHIFT					0
#define	UART_UASR_SPEED_NONE					0x0
#define	UART_UASR_SPEED_BAUD_115200				0x1
#define	UART_UASR_SPEED_BAUD_57600				0x2
#define	UART_UASR_SPEED_BAUD_38400				0x3
#define	UART_UASR_SPEED_BAUD_28800				0x4
#define	UART_UASR_SPEED_BAUD_19200				0x5
#define	UART_UASR_SPEED_BAUD_14400				0x6
#define	UART_UASR_SPEED_BAUD_9600				0x7
#define	UART_UASR_SPEED_BAUD_4800				0x8
#define	UART_UASR_SPEED_BAUD_2400				0x9
#define	UART_UASR_SPEED_BAUD_1200				0xA
#define	UART_UASR_BIT_BY_CHAR					BIT(5)					 // Identified character length
#define	UART_UASR_BIT_BY_CHAR_BITS_7			0x0
#define	UART_UASR_BIT_BY_CHAR_BITS_8			0x20
#define	UART_UASR_PARITY_TYPE					GENMASK(7, 6)			 // Identified parity
#define	UART_UASR_PARITY_TYPE_SHIFT				6
#define	UART_UASR_PARITY_TYPE_NONE				0x0
#define	UART_UASR_PARITY_TYPE_SPACE				0x40
#define	UART_UASR_PARITY_TYPE_EVEN				0x80
#define	UART_UASR_PARITY_TYPE_ODD				0xC0

/* Auxiliary control (UART3 only) */
#define	UART_ACREG(base)						MMIO8((base) + 0x3C)
#define	UART_ACREG_EOT_EN						BIT(0)					 // End of transmission: set before writing the last byte in the set-EOT frame closing method
#define	UART_ACREG_ABORT_EN						BIT(1)					 // Aborts the frame transmission
#define	UART_ACREG_SCTX_EN						BIT(2)					 // Store and controlled TX start; self-clearing
#define	UART_ACREG_DIS_TX_UNDERRUN				BIT(4)					 // Disables TX underrun; long stop bits can be transmitted
#define	UART_ACREG_DIS_IR_RX					BIT(5)					 // Disables the RXIR input
#define	UART_ACREG_SD_MOD						BIT(6)					 // SD_MODE pin level
#define	UART_ACREG_SD_MOD_HIGH					0x0
#define	UART_ACREG_SD_MOD_LOW					0x40
#define	UART_ACREG_PULSE_TYPE					BIT(7)					 // SIR pulse width
#define	UART_ACREG_PULSE_TYPE_BAUD_3_16			0x0
#define	UART_ACREG_PULSE_TYPE_US_1_6			0x80

/* DIV1.6: LSB part of the 1.6-us pulse divisor (UART3 only) */
#define	UART_DIV16(base)						MMIO8((base) + 0x3C)

/* Supplementary control */
#define	UART_SCR(base)							MMIO8((base) + 0x40)
#define	UART_SCR_DMA_MODE_CTL					BIT(0)					 // DMA mode source
#define	UART_SCR_DMA_MODE_CTL_FCR				0x0
#define	UART_SCR_DMA_MODE_CTL_SCR				0x1
#define	UART_SCR_DMA_MODE_2						GENMASK(2, 1)			 // DMA mode, used if SCR[0] = 1
#define	UART_SCR_DMA_MODE_2_SHIFT				1
#define	UART_SCR_DMA_MODE_2_MODE_0				0x0
#define	UART_SCR_DMA_MODE_2_MODE_1				0x2
#define	UART_SCR_DMA_MODE_2_MODE_2				0x4
#define	UART_SCR_DMA_MODE_2_MODE_3				0x6
#define	UART_SCR_TX_EMPTY_CTL_IT				BIT(3)					 // THR interrupt when the TX FIFO and TX shift register are empty
#define	UART_SCR_RX_CTS_DSR_WAKE_UP_ENABLE		BIT(4)					 // Wake-up interrupt on a falling edge of RX, CTS or DSR
#define	UART_SCR_DSR_IT							BIT(5)					 // Enables the DSR interrupt
#define	UART_SCR_TX_TRIG_GRANU1					BIT(6)					 // Enables the granularity of 1 for the TX trigger level
#define	UART_SCR_RX_TRIG_GRANU1					BIT(7)					 // Enables the granularity of 1 for the RX trigger level

/* Supplementary status */
#define	UART_SSR(base)							MMIO8((base) + 0x44)
#define	UART_SSR_TX_FIFO_FULL					BIT(0)					 // TX FIFO is full
#define	UART_SSR_RX_CTS_DSR_WAKE_UP_STS			BIT(1)					 // A falling edge occurred on RX, CTS or DSR

/* BOF length: number of BOF + XBOFs to transmit (UART3 only) */
#define	UART_EBLR(base)							MMIO8((base) + 0x48)

/* 12-MHz oscillator select */
#define	UART_OSC_12M_SEL(base)					MMIO8((base) + 0x4C)
#define	UART_OSC_12M_SEL_OSC_12M_SEL			BIT(0)					 // Selects the 6.5 division factor with a 12-MHz clock

/* Module version */
#define	UART_MVR(base)							MMIO8((base) + 0x50)
#define	UART_MVR_MINOR_REV						GENMASK(3, 0)			 // Minor revision number
#define	UART_MVR_MINOR_REV_SHIFT				0
#define	UART_MVR_MAJOR_REV						GENMASK(7, 4)			 // Major revision number
#define	UART_MVR_MAJOR_REV_SHIFT				4


// MICROWIRE
// MICROWIRE serial interface (SPRU686 section 1.1, Table 1)
#define	MICROWIRE_BASE						0xFFFB3000
/* Receive data, LSB aligned (read) */
#define	MICROWIRE_RDR						MMIO32(MICROWIRE_BASE + 0x00)

/* Transmit data, MSB aligned (write) */
#define	MICROWIRE_TDR						MMIO32(MICROWIRE_BASE + 0x00)

/* Control and status */
#define	MICROWIRE_CSR						MMIO32(MICROWIRE_BASE + 0x04)
#define	MICROWIRE_CSR_NB_BITS_RD			GENMASK(4, 0)					 // Number of bits to receive
#define	MICROWIRE_CSR_NB_BITS_RD_SHIFT		0
#define	MICROWIRE_CSR_NB_BITS_WR			GENMASK(9, 5)					 // Number of bits to transmit
#define	MICROWIRE_CSR_NB_BITS_WR_SHIFT		5
#define	MICROWIRE_CSR_INDEX					GENMASK(11, 10)					 // Index of the external device
#define	MICROWIRE_CSR_INDEX_SHIFT			10
#define	MICROWIRE_CSR_INDEX_CS0				0x0
#define	MICROWIRE_CSR_INDEX_CS3				0xC00
#define	MICROWIRE_CSR_CS_CMD				BIT(12)							 // Set the chip-select of the selected device to its active level
#define	MICROWIRE_CSR_START					BIT(13)							 // Start a write and/or read process
#define	MICROWIRE_CSR_CSRB					BIT(14)							 // CSR busy
#define	MICROWIRE_CSR_RDRB					BIT(15)							 // RDR full

/* Setup register 1 (CS0) */
#define	MICROWIRE_SR1						MMIO32(MICROWIRE_BASE + 0x08)
#define	MICROWIRE_SR1_CS0_EDGE_RD			BIT(0)							 // SCLK edge to read DI
#define	MICROWIRE_SR1_CS0_EDGE_RD_FALLING	0x0
#define	MICROWIRE_SR1_CS0_EDGE_RD_RISING	0x1
#define	MICROWIRE_SR1_CS0_EDGE_WR			BIT(1)							 // SCLK edge to write DO
#define	MICROWIRE_SR1_CS0_EDGE_WR_FALLING	0x0
#define	MICROWIRE_SR1_CS0_EDGE_WR_RISING	0x2
#define	MICROWIRE_SR1_CS0CS_LVL				BIT(2)							 // Active level of CS0
#define	MICROWIRE_SR1_CS0_FRQ				GENMASK(4, 3)					 // SCLK frequency with CS0 selected
#define	MICROWIRE_SR1_CS0_FRQ_SHIFT			3
#define	MICROWIRE_SR1_CS0_FRQ_F_INT_DIV2	0x0
#define	MICROWIRE_SR1_CS0_FRQ_F_INT_DIV4	0x8
#define	MICROWIRE_SR1_CS0_FRQ_F_INT_DIV8	0x10
#define	MICROWIRE_SR1_CS0_CHK				BIT(5)							 // Wait for DI high before a write

/* Setup register 2 (CS3) */
#define	MICROWIRE_SR2						MMIO32(MICROWIRE_BASE + 0x0C)
#define	MICROWIRE_SR2_CS3_EDGE_RD			BIT(6)							 // SCLK edge to read DI
#define	MICROWIRE_SR2_CS3_EDGE_RD_FALLING	0x0
#define	MICROWIRE_SR2_CS3_EDGE_RD_RISING	0x40
#define	MICROWIRE_SR2_CS3_EDGE_WR			BIT(7)							 // SCLK edge to write DO
#define	MICROWIRE_SR2_CS3_EDGE_WR_FALLING	0x0
#define	MICROWIRE_SR2_CS3_EDGE_WR_RISING	0x80
#define	MICROWIRE_SR2_CS3CS_LVL				BIT(8)							 // Active level of CS3
#define	MICROWIRE_SR2_CS3_FRQ				GENMASK(10, 9)					 // SCLK frequency with CS3 selected
#define	MICROWIRE_SR2_CS3_FRQ_SHIFT			9
#define	MICROWIRE_SR2_CS3_FRQ_F_INT_DIV2	0x0
#define	MICROWIRE_SR2_CS3_FRQ_F_INT_DIV4	0x200
#define	MICROWIRE_SR2_CS3_FRQ_F_INT_DIV8	0x400
#define	MICROWIRE_SR2_CS3_CHK				BIT(11)							 // Wait for DI high before a write

/* Setup register 3 (internal clock) */
#define	MICROWIRE_SR3						MMIO32(MICROWIRE_BASE + 0x10)
#define	MICROWIRE_SR3_CLK_EN				BIT(0)							 // Internal clock enable
#define	MICROWIRE_SR3_CK_FREQ				GENMASK(2, 1)					 // Internal clock F_INT
#define	MICROWIRE_SR3_CK_FREQ_SHIFT			1
#define	MICROWIRE_SR3_CK_FREQ_DIV2			0x0
#define	MICROWIRE_SR3_CK_FREQ_DIV4			0x2
#define	MICROWIRE_SR3_CK_FREQ_DIV7			0x4
#define	MICROWIRE_SR3_CK_FREQ_DIV10			0x6

/* Setup register 4 (serial clock polarity) */
#define	MICROWIRE_SR4						MMIO32(MICROWIRE_BASE + 0x14)
#define	MICROWIRE_SR4_CLK_IN				BIT(0)							 // Serial clock inverted

/* Setup register 5 (modes) */
#define	MICROWIRE_SR5						MMIO32(MICROWIRE_BASE + 0x18)
#define	MICROWIRE_SR5_DMA_TX_EN				BIT(0)							 // DMA transmit mode enable
#define	MICROWIRE_SR5_IT_EN					BIT(1)							 // Interrupt on each transferred word
#define	MICROWIRE_SR5_AUTO_TX_EN			BIT(2)							 // Autotransmit mode enable
#define	MICROWIRE_SR5_CS_TOGGLE_TX_EN		BIT(3)							 // CS toggle transmit mode enable (autotransmit only)


// I2C
// Master/slave I2C controller (SPRU681B section 2.7, Table 3)
#define	I2C_BASE						0xFFFB3800
/* Module version */
#define	I2C_REV							MMIO16(I2C_BASE + 0x00)
#define	I2C_REV_REV						GENMASK(7, 0)			 // Module version: major in bits 7-4, minor in bits 3-0
#define	I2C_REV_REV_SHIFT				0

/* Interrupt enable */
#define	I2C_IE							MMIO16(I2C_BASE + 0x04)
#define	I2C_IE_AL_IE					BIT(0)					 // Arbitration lost interrupt enable
#define	I2C_IE_NACK_IE					BIT(1)					 // No acknowledgment interrupt enable
#define	I2C_IE_ARDY_IE					BIT(2)					 // Register access ready interrupt enable
#define	I2C_IE_RRDY_IE					BIT(3)					 // Receive data ready interrupt enable
#define	I2C_IE_XRDY_IE					BIT(4)					 // Transmit data ready interrupt enable

/* Status */
#define	I2C_STAT						MMIO16(I2C_BASE + 0x08)
#define	I2C_STAT_AL						BIT(0)					 // Arbitration lost
#define	I2C_STAT_NACK					BIT(1)					 // No acknowledgment
#define	I2C_STAT_ARDY					BIT(2)					 // Register access ready
#define	I2C_STAT_RRDY					BIT(3)					 // Receive data ready
#define	I2C_STAT_XRDY					BIT(4)					 // Transmit data ready
#define	I2C_STAT_AD0					BIT(8)					 // Address zero (general call)
#define	I2C_STAT_AAS					BIT(9)					 // Address as slave
#define	I2C_STAT_XUDF					BIT(10)					 // Transmit underflow
#define	I2C_STAT_ROVR					BIT(11)					 // Receive overrun
#define	I2C_STAT_BB						BIT(12)					 // Bus busy
#define	I2C_STAT_SBD					BIT(15)					 // Single byte data in the last 16-bit read

/* Interrupt vector */
#define	I2C_IV							MMIO16(I2C_BASE + 0x0C)
#define	I2C_IV_INTCODE					GENMASK(2, 0)			 // Interrupt code; reading clears the highest priority flag
#define	I2C_IV_INTCODE_SHIFT			0
#define	I2C_IV_INTCODE_NONE				0x0
#define	I2C_IV_INTCODE_AL				0x1
#define	I2C_IV_INTCODE_NACK				0x2
#define	I2C_IV_INTCODE_ARDY				0x3
#define	I2C_IV_INTCODE_RRDY				0x4
#define	I2C_IV_INTCODE_XRDY				0x5

/* Buffer configuration */
#define	I2C_BUF							MMIO16(I2C_BASE + 0x14)
#define	I2C_BUF_XDMA_EN					BIT(7)					 // Transmit DMA channel enable
#define	I2C_BUF_RDMA_EN					BIT(15)					 // Receive DMA channel enable

/* Data counter */
#define	I2C_CNT							MMIO16(I2C_BASE + 0x18)

/* Transmit/receive FIFO data */
#define	I2C_DATA						MMIO16(I2C_BASE + 0x1C)

/* Configuration */
#define	I2C_CON							MMIO16(I2C_BASE + 0x24)
#define	I2C_CON_STT						BIT(0)					 // Start condition (master mode only)
#define	I2C_CON_STP						BIT(1)					 // Stop condition (master mode only)
#define	I2C_CON_RM						BIT(2)					 // Repeat mode (master mode only)
#define	I2C_CON_XA						BIT(8)					 // Expand address
#define	I2C_CON_XA_ADDR_7BIT			0x0
#define	I2C_CON_XA_ADDR_10BIT			0x100
#define	I2C_CON_TRX						BIT(9)					 // Transmitter/receiver mode (master mode only)
#define	I2C_CON_TRX_RECEIVER			0x0
#define	I2C_CON_TRX_TRANSMITTER			0x200
#define	I2C_CON_MST						BIT(10)					 // Master/slave mode
#define	I2C_CON_MST_SLAVE				0x0
#define	I2C_CON_MST_MASTER				0x400
#define	I2C_CON_STB						BIT(11)					 // Start byte mode (master mode only)
#define	I2C_CON_BE						BIT(14)					 // Big-endian mode
#define	I2C_CON_BE_LITTLE_ENDIAN		0x0
#define	I2C_CON_BE_BIG_ENDIAN			0x4000
#define	I2C_CON_I2C_EN					BIT(15)					 // I2C module enable

/* Own address */
#define	I2C_OA							MMIO16(I2C_BASE + 0x28)
#define	I2C_OA_OA						GENMASK(9, 0)			 // Own address
#define	I2C_OA_OA_SHIFT					0

/* Slave address */
#define	I2C_SA							MMIO16(I2C_BASE + 0x2C)
#define	I2C_SA_SA						GENMASK(9, 0)			 // Slave address
#define	I2C_SA_SA_SHIFT					0

/* Clock prescaler */
#define	I2C_PSC							MMIO16(I2C_BASE + 0x30)
#define	I2C_PSC_PSC						GENMASK(7, 0)			 // Prescale sampling clock divider value
#define	I2C_PSC_PSC_SHIFT				0

/* SCL low time control */
#define	I2C_SCLL						MMIO16(I2C_BASE + 0x34)
#define	I2C_SCLL_SCLL					GENMASK(7, 0)			 // SCL low time
#define	I2C_SCLL_SCLL_SHIFT				0

/* SCL high time control */
#define	I2C_SCLH						MMIO16(I2C_BASE + 0x38)
#define	I2C_SCLH_SCLH					GENMASK(7, 0)			 // SCL high time
#define	I2C_SCLH_SCLH_SHIFT				0

/* System test */
#define	I2C_SYSTEST						MMIO16(I2C_BASE + 0x3C)
#define	I2C_SYSTEST_SDA_O				BIT(0)					 // SDA line drive output value
#define	I2C_SYSTEST_SDA_I				BIT(1)					 // SDA line sense input value
#define	I2C_SYSTEST_SCL_O				BIT(2)					 // SCL line drive output value
#define	I2C_SYSTEST_SCL_I				BIT(3)					 // SCL line sense input value
#define	I2C_SYSTEST_TMODE				GENMASK(13, 12)			 // Test mode select
#define	I2C_SYSTEST_TMODE_SHIFT			12
#define	I2C_SYSTEST_TMODE_FUNCTIONAL	0x0
#define	I2C_SYSTEST_TMODE_SCL_COUNTER	0x2000
#define	I2C_SYSTEST_TMODE_LOOPBACK_IO	0x3000
#define	I2C_SYSTEST_FREE				BIT(14)					 // Free running mode on breakpoint
#define	I2C_SYSTEST_ST_EN				BIT(15)					 // System test enable


// USB_FUNC
// USB function controller (W2FC) (SPRU677 section 12)
#define	USB_FUNC_BASE							0xFFFB4000
/* Revision */
#define	USB_FUNC_REV							MMIO16(USB_FUNC_BASE + 0x00)
#define	USB_FUNC_REV_Rev_nb						GENMASK(7, 0)								 // Revision number
#define	USB_FUNC_REV_Rev_nb_SHIFT				0

/* Endpoint selection */
#define	USB_FUNC_EP_NUM							MMIO16(USB_FUNC_BASE + 0x04)
#define	USB_FUNC_EP_NUM_EP_Num					GENMASK(3, 0)								 // Endpoint number
#define	USB_FUNC_EP_NUM_EP_Num_SHIFT			0
#define	USB_FUNC_EP_NUM_EP_Dir					BIT(4)										 // Endpoint direction
#define	USB_FUNC_EP_NUM_EP_Dir_OUT				0x0
#define	USB_FUNC_EP_NUM_EP_Dir_IN				0x10
#define	USB_FUNC_EP_NUM_EP_Sel					BIT(5)										 // TX/RX FIFO select: access STAT_FLG, RXFSTAT and DATA of the selected endpoint
#define	USB_FUNC_EP_NUM_Setup_Sel				BIT(6)										 // Setup FIFO select: read the EP0 setup FIFO through DATA

/* Transmit/receive FIFO data of the selected endpoint */
#define	USB_FUNC_DATA							MMIO16(USB_FUNC_BASE + 0x08)

/* Control of the selected endpoint; set only, reads 0 */
#define	USB_FUNC_CTRL							MMIO16(USB_FUNC_BASE + 0x0C)
#define	USB_FUNC_CTRL_Reset_EP					BIT(0)										 // Endpoint reset (non-control)
#define	USB_FUNC_CTRL_Clr_EP					BIT(1)										 // Clear endpoint
#define	USB_FUNC_CTRL_Set_FIFO_En				BIT(2)										 // Set FIFO enable (non-isochronous)
#define	USB_FUNC_CTRL_Set_Halt					BIT(6)										 // Set halt endpoint (non-isochronous)
#define	USB_FUNC_CTRL_Clr_Halt					BIT(7)										 // Clear halt endpoint (non-isochronous)

/* Status flag of the selected endpoint */
#define	USB_FUNC_STAT_FLG						MMIO16(USB_FUNC_BASE + 0x10)
#define	USB_FUNC_STAT_FLG_Non_ISO_FIFO_Full		BIT(0)										 // Non-isochronous FIFO full
#define	USB_FUNC_STAT_FLG_Non_ISO_FIFO_Empty	BIT(1)										 // Non-isochronous FIFO empty
#define	USB_FUNC_STAT_FLG_FIFO_En				BIT(2)										 // FIFO enable status (non-isochronous)
#define	USB_FUNC_STAT_FLG_ACK					BIT(3)										 // Transaction acknowledge (non-isochronous)
#define	USB_FUNC_STAT_FLG_NAK					BIT(4)										 // Transaction non-acknowledge (non-isochronous)
#define	USB_FUNC_STAT_FLG_STALL					BIT(5)										 // Transaction stall (non-isochronous)
#define	USB_FUNC_STAT_FLG_EP_Halted				BIT(6)										 // Endpoint halted flag (non-isochronous)
#define	USB_FUNC_STAT_FLG_ISO_FIFO_Full			BIT(8)										 // Isochronous FIFO full
#define	USB_FUNC_STAT_FLG_ISO_FIFO_Empty		BIT(9)										 // Isochronous FIFO empty
#define	USB_FUNC_STAT_FLG_ISO_Err				BIT(12)										 // Isochronous receive data error (isochronous OUT)
#define	USB_FUNC_STAT_FLG_Data_Flush			BIT(13)										 // Isochronous receive data flush (isochronous OUT)
#define	USB_FUNC_STAT_FLG_Miss_In				BIT(14)										 // Isochronous missed IN token for the previous frame (isochronous IN)

/* Receive FIFO status of the selected endpoint */
#define	USB_FUNC_RXFSTAT						MMIO16(USB_FUNC_BASE + 0x14)
#define	USB_FUNC_RXFSTAT_RXF_Count				GENMASK(9, 0)								 // Receive FIFO byte count
#define	USB_FUNC_RXFSTAT_RXF_Count_SHIFT		0

/* System configuration 1 */
#define	USB_FUNC_SYSCON1						MMIO16(USB_FUNC_BASE + 0x18)
#define	USB_FUNC_SYSCON1_Pullup_En				BIT(0)										 // External pullup enable; 0 also forces the 48-MHz USB clock off
#define	USB_FUNC_SYSCON1_SOFF_Dis				BIT(1)										 // Shutoff disable
#define	USB_FUNC_SYSCON1_Self_Pwr				BIT(2)										 // Self-powered
#define	USB_FUNC_SYSCON1_Self_Pwr_BUS_POWERED	0x0
#define	USB_FUNC_SYSCON1_Self_Pwr_SELF_POWERED	0x4
#define	USB_FUNC_SYSCON1_Nak_En					BIT(4)										 // NAK enable
#define	USB_FUNC_SYSCON1_Cfg_Lock				BIT(8)										 // Device configuration locked

/* System configuration 2; set only, reads 0 */
#define	USB_FUNC_SYSCON2						MMIO16(USB_FUNC_BASE + 0x1C)
#define	USB_FUNC_SYSCON2_Clr_Cfg				BIT(2)										 // Clear configured
#define	USB_FUNC_SYSCON2_Dev_Cfg				BIT(3)										 // Device configured
#define	USB_FUNC_SYSCON2_Stall_Cmd				BIT(5)										 // Stall command
#define	USB_FUNC_SYSCON2_Rmt_Wkp				BIT(6)										 // Remote wakeup

/* Device status */
#define	USB_FUNC_DEVSTAT						MMIO16(USB_FUNC_BASE + 0x20)
#define	USB_FUNC_DEVSTAT_ATT					BIT(0)										 // Attached state
#define	USB_FUNC_DEVSTAT_DEF					BIT(1)										 // Default state
#define	USB_FUNC_DEVSTAT_ADD					BIT(2)										 // Addressed state
#define	USB_FUNC_DEVSTAT_CFG					BIT(3)										 // Configured state
#define	USB_FUNC_DEVSTAT_SUS					BIT(4)										 // Suspended state
#define	USB_FUNC_DEVSTAT_USB_Reset				BIT(5)										 // USB reset signaling is active
#define	USB_FUNC_DEVSTAT_R_WK_OK				BIT(6)										 // Remote wakeup granted

/* Start of frame */
#define	USB_FUNC_SOF							MMIO16(USB_FUNC_BASE + 0x24)
#define	USB_FUNC_SOF_TS							GENMASK(10, 0)								 // Time stamp number
#define	USB_FUNC_SOF_TS_SHIFT					0
#define	USB_FUNC_SOF_TS_OK						BIT(11)										 // Time stamp OK
#define	USB_FUNC_SOF_FT_Lock					BIT(12)										 // Frame timer locked

/* Interrupt enable */
#define	USB_FUNC_IRQ_EN							MMIO16(USB_FUNC_BASE + 0x28)
#define	USB_FUNC_IRQ_EN_EP0_IE					BIT(0)										 // EP0 transactions interrupt enable
#define	USB_FUNC_IRQ_EN_DS_Chg_IE				BIT(3)										 // Device state changed interrupt enable
#define	USB_FUNC_IRQ_EN_EPn_TX_IE				BIT(4)										 // Transmit endpoint n interrupt enable (non-isochronous)
#define	USB_FUNC_IRQ_EN_EPn_RX_IE				BIT(5)										 // Receive endpoint n interrupt enable (non-isochronous)
#define	USB_FUNC_IRQ_EN_SOF_IE					BIT(7)										 // Start-of-frame interrupt enable

/* DMA interrupt enable */
#define	USB_FUNC_DMA_IRQ_EN						MMIO16(USB_FUNC_BASE + 0x2C)
#define	USB_FUNC_DMA_IRQ_EN_RX0_EOT_IE			BIT(0)										 // Receive DMA channel 0 end of transfer interrupt enable
#define	USB_FUNC_DMA_IRQ_EN_RX0_Cnt_IE			BIT(1)										 // Receive DMA channel 0 transactions count interrupt enable
#define	USB_FUNC_DMA_IRQ_EN_TX0_Done_IE			BIT(2)										 // Transmit DMA channel 0 done interrupt enable
#define	USB_FUNC_DMA_IRQ_EN_RX1_EOT_IE			BIT(4)										 // Receive DMA channel 1 end of transfer interrupt enable
#define	USB_FUNC_DMA_IRQ_EN_RX1_Cnt_IE			BIT(5)										 // Receive DMA channel 1 transactions count interrupt enable
#define	USB_FUNC_DMA_IRQ_EN_TX1_Done_IE			BIT(6)										 // Transmit DMA channel 1 done interrupt enable
#define	USB_FUNC_DMA_IRQ_EN_RX2_EOT_IE			BIT(8)										 // Receive DMA channel 2 end of transfer interrupt enable
#define	USB_FUNC_DMA_IRQ_EN_RX2_Cnt_IE			BIT(9)										 // Receive DMA channel 2 transactions count interrupt enable
#define	USB_FUNC_DMA_IRQ_EN_TX2_Done_IE			BIT(10)										 // Transmit DMA channel 2 done interrupt enable

/* Interrupt source; write 1 to clear */
#define	USB_FUNC_IRQ_SRC						MMIO16(USB_FUNC_BASE + 0x30)
#define	USB_FUNC_IRQ_SRC_EP0_TX					BIT(0)										 // EP0 IN transactions interrupt flag
#define	USB_FUNC_IRQ_SRC_EP0_RX					BIT(1)										 // EP0 OUT transactions interrupt flag
#define	USB_FUNC_IRQ_SRC_Setup					BIT(2)										 // Setup transaction interrupt flag; cleared by Setup_Sel
#define	USB_FUNC_IRQ_SRC_DS_Chg					BIT(3)										 // Device state changed interrupt flag
#define	USB_FUNC_IRQ_SRC_EPn_TX					BIT(4)										 // EPn IN transactions interrupt flag
#define	USB_FUNC_IRQ_SRC_EPn_RX					BIT(5)										 // EPn OUT transactions interrupt flag
#define	USB_FUNC_IRQ_SRC_SOF					BIT(7)										 // Start-of-frame interrupt flag
#define	USB_FUNC_IRQ_SRC_RXn_EOT				BIT(8)										 // Receive DMA channel n end of transfer interrupt flag (non-isochronous)
#define	USB_FUNC_IRQ_SRC_RXn_Cnt				BIT(9)										 // Receive DMA channel n transactions count interrupt flag (non-isochronous)
#define	USB_FUNC_IRQ_SRC_TXn_Done				BIT(10)										 // Transmit DMA channel n done interrupt flag (non-isochronous)

/* Non-isochronous endpoint interrupt status */
#define	USB_FUNC_EPN_STAT						MMIO16(USB_FUNC_BASE + 0x34)
#define	USB_FUNC_EPN_STAT_EPn_TX_IT_src			GENMASK(3, 0)								 // Transmit endpoint interrupt source: endpoint number
#define	USB_FUNC_EPN_STAT_EPn_TX_IT_src_SHIFT	0
#define	USB_FUNC_EPN_STAT_EPn_TX_IT_src_NONE	0x0
#define	USB_FUNC_EPN_STAT_EPn_RX_IT_src			GENMASK(11, 8)								 // Receive endpoint interrupt source: endpoint number
#define	USB_FUNC_EPN_STAT_EPn_RX_IT_src_SHIFT	8
#define	USB_FUNC_EPN_STAT_EPn_RX_IT_src_NONE	0x0

/* Non-isochronous DMA endpoint interrupt status */
#define	USB_FUNC_DMAN_STAT						MMIO16(USB_FUNC_BASE + 0x38)
#define	USB_FUNC_DMAN_STAT_DMAn_TX_IT_src		GENMASK(3, 0)								 // DMA transmit interrupt source: endpoint number
#define	USB_FUNC_DMAN_STAT_DMAn_TX_IT_src_SHIFT	0
#define	USB_FUNC_DMAN_STAT_DMAn_TX_IT_src_NONE	0x0
#define	USB_FUNC_DMAN_STAT_DMAn_RX_IT_src		GENMASK(11, 8)								 // DMA receive interrupt source: endpoint number
#define	USB_FUNC_DMAN_STAT_DMAn_RX_IT_src_SHIFT	8
#define	USB_FUNC_DMAN_STAT_DMAn_RX_IT_src_NONE	0x0
#define	USB_FUNC_DMAN_STAT_DMAn_RX_SB			BIT(12)										 // DMA receive single byte: an EOT DMA interrupt is pending and an odd number of bytes was received

/* Receive channels DMA configuration */
#define	USB_FUNC_RXDMA_CFG						MMIO16(USB_FUNC_BASE + 0x40)
#define	USB_FUNC_RXDMA_CFG_RXDMA0_EP			GENMASK(3, 0)								 // Receive endpoint number for DMA channel 0
#define	USB_FUNC_RXDMA_CFG_RXDMA0_EP_SHIFT		0
#define	USB_FUNC_RXDMA_CFG_RXDMA0_EP_DISABLED	0x0
#define	USB_FUNC_RXDMA_CFG_RXDMA1_EP			GENMASK(7, 4)								 // Receive endpoint number for DMA channel 1
#define	USB_FUNC_RXDMA_CFG_RXDMA1_EP_SHIFT		4
#define	USB_FUNC_RXDMA_CFG_RXDMA1_EP_DISABLED	0x0
#define	USB_FUNC_RXDMA_CFG_RXDMA2_EP			GENMASK(11, 8)								 // Receive endpoint number for DMA channel 2
#define	USB_FUNC_RXDMA_CFG_RXDMA2_EP_SHIFT		8
#define	USB_FUNC_RXDMA_CFG_RXDMA2_EP_DISABLED	0x0

/* Transmit channels DMA configuration */
#define	USB_FUNC_TXDMA_CFG						MMIO16(USB_FUNC_BASE + 0x44)
#define	USB_FUNC_TXDMA_CFG_TXDMA0_EP			GENMASK(3, 0)								 // Transmit endpoint number for DMA channel 0
#define	USB_FUNC_TXDMA_CFG_TXDMA0_EP_SHIFT		0
#define	USB_FUNC_TXDMA_CFG_TXDMA0_EP_DISABLED	0x0
#define	USB_FUNC_TXDMA_CFG_TXDMA1_EP			GENMASK(7, 4)								 // Transmit endpoint number for DMA channel 1
#define	USB_FUNC_TXDMA_CFG_TXDMA1_EP_SHIFT		4
#define	USB_FUNC_TXDMA_CFG_TXDMA1_EP_DISABLED	0x0
#define	USB_FUNC_TXDMA_CFG_TXDMA2_EP			GENMASK(11, 8)								 // Transmit endpoint number for DMA channel 2
#define	USB_FUNC_TXDMA_CFG_TXDMA2_EP_SHIFT		8
#define	USB_FUNC_TXDMA_CFG_TXDMA2_EP_DISABLED	0x0

/* DMA FIFO data */
#define	USB_FUNC_DATA_DMA						MMIO16(USB_FUNC_BASE + 0x48)

/* Transmit DMA control (TXDMA0..TXDMA2) */
#define	USB_FUNC_TXDMA(n)						MMIO16(USB_FUNC_BASE + 0x50 + ((n) * 0x4))
#define	USB_FUNC_TXDMA_TXn_TSC					GENMASK(9, 0)								 // Transmit DMA channel n transfer size counter
#define	USB_FUNC_TXDMA_TXn_TSC_SHIFT			0
#define	USB_FUNC_TXDMA_TXn_Start				BIT(14)										 // Transmit DMA channel n start
#define	USB_FUNC_TXDMA_TXn_EOT					BIT(15)										 // Transmit DMA channel n end of transfer: unit of TXn_TSC
#define	USB_FUNC_TXDMA_TXn_EOT_BUFFERS			0x0
#define	USB_FUNC_TXDMA_TXn_EOT_BYTES			0x8000

/* Receive DMA control (RXDMA0..RXDMA2) */
#define	USB_FUNC_RXDMA(n)						MMIO16(USB_FUNC_BASE + 0x60 + ((n) * 0x4))
#define	USB_FUNC_RXDMA_RXn_TC					GENMASK(7, 0)								 // Receive DMA channel n transactions count, minus 1
#define	USB_FUNC_RXDMA_RXn_TC_SHIFT				0
#define	USB_FUNC_RXDMA_RXn_Stop					BIT(15)										 // Receive DMA channel n transfer stop after RXn_TC + 1 transactions

/* Endpoint 0 configuration */
#define	USB_FUNC_EP0							MMIO16(USB_FUNC_BASE + 0x80)
#define	USB_FUNC_EP0_EP0_ptr					GENMASK(10, 0)								 // Endpoint 0 pointer, in 8-byte units
#define	USB_FUNC_EP0_EP0_ptr_SHIFT				0
#define	USB_FUNC_EP0_EP0_Size					GENMASK(13, 12)								 // Endpoint 0 FIFO size
#define	USB_FUNC_EP0_EP0_Size_SHIFT				12
#define	USB_FUNC_EP0_EP0_Size_BYTES_8			0x0
#define	USB_FUNC_EP0_EP0_Size_BYTES_16			0x1000
#define	USB_FUNC_EP0_EP0_Size_BYTES_32			0x2000
#define	USB_FUNC_EP0_EP0_Size_BYTES_64			0x3000

/* Receive endpoint n configuration (EP1_RX..EP15_RX) */
#define	USB_FUNC_EP_RX(n)						MMIO16(USB_FUNC_BASE + 0x84 + ((n) * 0x4))
#define	USB_FUNC_EP_RX_EPn_RX_ptr				GENMASK(10, 0)								 // Receive endpoint n pointer, in 8-byte units; 0 is the setup FIFO
#define	USB_FUNC_EP_RX_EPn_RX_ptr_SHIFT			0
#define	USB_FUNC_EP_RX_EPn_RX_Iso				BIT(11)										 // Receive isochronous endpoint n
#define	USB_FUNC_EP_RX_EPn_RX_Size				GENMASK(13, 12)								 // Receive endpoint n size; isochronous sizes use bits 14-12 (128, 256, 512 bytes)
#define	USB_FUNC_EP_RX_EPn_RX_Size_SHIFT		12
#define	USB_FUNC_EP_RX_EPn_RX_Size_BYTES_8		0x0
#define	USB_FUNC_EP_RX_EPn_RX_Size_BYTES_16		0x1000
#define	USB_FUNC_EP_RX_EPn_RX_Size_BYTES_32		0x2000
#define	USB_FUNC_EP_RX_EPn_RX_Size_BYTES_64		0x3000
#define	USB_FUNC_EP_RX_EPn_RX_Db				BIT(14)										 // Receive non-isochronous endpoint n double-buffer, or isochronous endpoint size bit 2
#define	USB_FUNC_EP_RX_EPn_RX_Valid				BIT(15)										 // Receive endpoint n valid

/* Transmit endpoint n configuration (EP1_TX..EP15_TX) */
#define	USB_FUNC_EP_TX(n)						MMIO16(USB_FUNC_BASE + 0xC4 + ((n) * 0x4))
#define	USB_FUNC_EP_TX_EPn_TX_ptr				GENMASK(10, 0)								 // Transmit endpoint n pointer, in 8-byte units
#define	USB_FUNC_EP_TX_EPn_TX_ptr_SHIFT			0
#define	USB_FUNC_EP_TX_EPn_TX_Iso				BIT(11)										 // Transmit isochronous endpoint n
#define	USB_FUNC_EP_TX_EPn_TX_Size				GENMASK(13, 12)								 // Transmit endpoint n size; isochronous sizes use bits 14-12 (128, 256, 512 bytes)
#define	USB_FUNC_EP_TX_EPn_TX_Size_SHIFT		12
#define	USB_FUNC_EP_TX_EPn_TX_Size_BYTES_8		0x0
#define	USB_FUNC_EP_TX_EPn_TX_Size_BYTES_16		0x1000
#define	USB_FUNC_EP_TX_EPn_TX_Size_BYTES_32		0x2000
#define	USB_FUNC_EP_TX_EPn_TX_Size_BYTES_64		0x3000
#define	USB_FUNC_EP_TX_EPn_TX_Db				BIT(14)										 // Transmit non-isochronous endpoint n double-buffer (DMA only), or isochronous endpoint size bit 2
#define	USB_FUNC_EP_TX_EPn_TX_Valid				BIT(15)										 // Transmit endpoint n valid


// RTC
// Real-time clock (SPRU687 section 1)
#define	RTC_BASE								0xFFFB4800
/* Seconds (BCD) */
#define	RTC_SECONDS_REG							MMIO32(RTC_BASE + 0x00)
#define	RTC_SECONDS_REG_SEC0					GENMASK(3, 0)			 // 1st digit of seconds, 0 to 9
#define	RTC_SECONDS_REG_SEC0_SHIFT				0
#define	RTC_SECONDS_REG_SEC1					GENMASK(6, 4)			 // 2nd digit of seconds, 0 to 5
#define	RTC_SECONDS_REG_SEC1_SHIFT				4

/* Minutes (BCD) */
#define	RTC_MINUTES_REG							MMIO32(RTC_BASE + 0x04)
#define	RTC_MINUTES_REG_MIN0					GENMASK(3, 0)			 // 1st digit of minutes, 0 to 9
#define	RTC_MINUTES_REG_MIN0_SHIFT				0
#define	RTC_MINUTES_REG_MIN1					GENMASK(6, 4)			 // 2nd digit of minutes, 0 to 5
#define	RTC_MINUTES_REG_MIN1_SHIFT				4

/* Hours (BCD) */
#define	RTC_HOURS_REG							MMIO32(RTC_BASE + 0x08)
#define	RTC_HOURS_REG_HOUR0						GENMASK(3, 0)			 // 1st digit of hours, 0 to 9
#define	RTC_HOURS_REG_HOUR0_SHIFT				0
#define	RTC_HOURS_REG_HOUR1						GENMASK(5, 4)			 // 2nd digit of hours, 0 to 2
#define	RTC_HOURS_REG_HOUR1_SHIFT				4
#define	RTC_HOURS_REG_PM_nAM					BIT(7)					 // Only used in PM/AM mode (otherwise 0)
#define	RTC_HOURS_REG_PM_nAM_AM					0x0
#define	RTC_HOURS_REG_PM_nAM_PM					0x80

/* Days (BCD) */
#define	RTC_DAYS_REG							MMIO32(RTC_BASE + 0x0C)
#define	RTC_DAYS_REG_DAY0						GENMASK(3, 0)			 // 1st digit of days, 0 to 9
#define	RTC_DAYS_REG_DAY0_SHIFT					0
#define	RTC_DAYS_REG_DAY1						GENMASK(5, 4)			 // 2nd digit of days, 0 to 3
#define	RTC_DAYS_REG_DAY1_SHIFT					4

/* Months (BCD), 01 = January */
#define	RTC_MONTHS_REG							MMIO32(RTC_BASE + 0x10)
#define	RTC_MONTHS_REG_MONTH0					GENMASK(3, 0)			 // 1st digit of months, 0 to 9
#define	RTC_MONTHS_REG_MONTH0_SHIFT				0
#define	RTC_MONTHS_REG_MONTH1					BIT(4)					 // 2nd digit of months, 0 to 1

/* Years (BCD) */
#define	RTC_YEARS_REG							MMIO32(RTC_BASE + 0x14)
#define	RTC_YEARS_REG_YEAR0						GENMASK(3, 0)			 // 1st digit of years, 0 to 9
#define	RTC_YEARS_REG_YEAR0_SHIFT				0
#define	RTC_YEARS_REG_YEAR1						GENMASK(7, 4)			 // 2nd digit of years, 0 to 9
#define	RTC_YEARS_REG_YEAR1_SHIFT				4

/* Day of the week */
#define	RTC_WEEK_REG							MMIO32(RTC_BASE + 0x18)
#define	RTC_WEEK_REG_WEEK						GENMASK(2, 0)			 // Day of the week, 0 to 6: Sunday = 0, Saturday = 6
#define	RTC_WEEK_REG_WEEK_SHIFT					0

/* Alarm seconds (BCD) */
#define	RTC_ALARM_SECOND_REG					MMIO32(RTC_BASE + 0x20)
#define	RTC_ALARM_SECOND_REG_ALARM_SEC0			GENMASK(3, 0)			 // 1st digit of seconds, 0 to 9
#define	RTC_ALARM_SECOND_REG_ALARM_SEC0_SHIFT	0
#define	RTC_ALARM_SECOND_REG_ALARM_SEC1			GENMASK(6, 4)			 // 2nd digit of seconds, 0 to 5
#define	RTC_ALARM_SECOND_REG_ALARM_SEC1_SHIFT	4

/* Alarm minutes (BCD) */
#define	RTC_ALARM_MINUTES_REG					MMIO32(RTC_BASE + 0x24)
#define	RTC_ALARM_MINUTES_REG_ALARM_MIN0		GENMASK(3, 0)			 // 1st digit of minutes, 0 to 9
#define	RTC_ALARM_MINUTES_REG_ALARM_MIN0_SHIFT	0
#define	RTC_ALARM_MINUTES_REG_ALARM_MIN1		GENMASK(6, 4)			 // 2nd digit of minutes, 0 to 5
#define	RTC_ALARM_MINUTES_REG_ALARM_MIN1_SHIFT	4

/* Alarm hours (BCD) */
#define	RTC_ALARM_HOURS_REG						MMIO32(RTC_BASE + 0x28)
#define	RTC_ALARM_HOURS_REG_ALARM_HOUR0			GENMASK(3, 0)			 // 1st digit of hours, 0 to 9
#define	RTC_ALARM_HOURS_REG_ALARM_HOUR0_SHIFT	0
#define	RTC_ALARM_HOURS_REG_ALARM_HOUR1			GENMASK(5, 4)			 // 2nd digit of hours, 0 to 2
#define	RTC_ALARM_HOURS_REG_ALARM_HOUR1_SHIFT	4
#define	RTC_ALARM_HOURS_REG_ALARM_PM_nAM		BIT(7)					 // Only used in PM/AM mode (otherwise 0)
#define	RTC_ALARM_HOURS_REG_ALARM_PM_nAM_AM		0x0
#define	RTC_ALARM_HOURS_REG_ALARM_PM_nAM_PM		0x80

/* Alarm days (BCD) */
#define	RTC_ALARM_DAYS_REG						MMIO32(RTC_BASE + 0x2C)
#define	RTC_ALARM_DAYS_REG_ALARM_DAY0			GENMASK(3, 0)			 // 1st digit of days, 0 to 9
#define	RTC_ALARM_DAYS_REG_ALARM_DAY0_SHIFT		0
#define	RTC_ALARM_DAYS_REG_ALARM_DAY1			GENMASK(5, 4)			 // 2nd digit of days, 0 to 3
#define	RTC_ALARM_DAYS_REG_ALARM_DAY1_SHIFT		4

/* Alarm months (BCD) */
#define	RTC_ALARM_MONTHS_REG					MMIO32(RTC_BASE + 0x30)
#define	RTC_ALARM_MONTHS_REG_ALARM_MONTH0		GENMASK(3, 0)			 // 1st digit of months, 0 to 9
#define	RTC_ALARM_MONTHS_REG_ALARM_MONTH0_SHIFT	0
#define	RTC_ALARM_MONTHS_REG_ALARM_MONTH1		BIT(4)					 // 2nd digit of months, 0 to 1

/* Alarm years (BCD) */
#define	RTC_ALARM_YEARS_REG						MMIO32(RTC_BASE + 0x34)
#define	RTC_ALARM_YEARS_REG_ALARM_YEAR0			GENMASK(3, 0)			 // 1st digit of years, 0 to 9
#define	RTC_ALARM_YEARS_REG_ALARM_YEAR0_SHIFT	0
#define	RTC_ALARM_YEARS_REG_ALARM_YEAR1			GENMASK(7, 4)			 // 2nd digit of years, 0 to 9
#define	RTC_ALARM_YEARS_REG_ALARM_YEAR1_SHIFT	4

/* RTC control */
#define	RTC_CTRL_REG							MMIO32(RTC_BASE + 0x40)
#define	RTC_CTRL_REG_STOP_RTC					BIT(0)					 // Freeze/run the RTC
#define	RTC_CTRL_REG_STOP_RTC_FROZEN			0x0
#define	RTC_CTRL_REG_STOP_RTC_RUNNING			0x1
#define	RTC_CTRL_REG_ROUND_30S					BIT(1)					 // Round to the closest minute at the next second; write 1, cleared by the RTC
#define	RTC_CTRL_REG_AUTO_COMP					BIT(2)					 // Autocompensation enable
#define	RTC_CTRL_REG_MODE_12_24					BIT(3)					 // Hour mode
#define	RTC_CTRL_REG_MODE_12_24_HOUR_24			0x0
#define	RTC_CTRL_REG_MODE_12_24_HOUR_12			0x8
#define	RTC_CTRL_REG_TEST_MODE					BIT(4)					 // Test mode: autocompensation when the 32-kHz counter reaches its end
#define	RTC_CTRL_REG_TEST_MODE_FUNCTIONAL		0x0
#define	RTC_CTRL_REG_TEST_MODE_TEST				0x10
#define	RTC_CTRL_REG_SET_32_COUNTER				BIT(5)					 // Set the 32-kHz counter with COMP_REG[14:0]; only while the RTC is frozen
#define	RTC_CTRL_REG_RTC_DISABLE				BIT(6)					 // Disable the RTC (no 32-kHz clock); unpredictable if cleared after being set
#define	RTC_CTRL_REG_RTC_DISABLE_ENABLED		0x0
#define	RTC_CTRL_REG_RTC_DISABLE_DISABLED		0x40

/* RTC status */
#define	RTC_STATUS_REG							MMIO32(RTC_BASE + 0x44)
#define	RTC_STATUS_REG_BUSY						BIT(0)					 // Updating event; 0: no update in the next 15 us
#define	RTC_STATUS_REG_RUN						BIT(1)					 // Actual RTC state
#define	RTC_STATUS_REG_RUN_FROZEN				0x0
#define	RTC_STATUS_REG_RUN_RUNNING				0x2
#define	RTC_STATUS_REG_1S_EVENT					BIT(2)					 // One second has occurred
#define	RTC_STATUS_REG_1M_EVENT					BIT(3)					 // One minute has occurred
#define	RTC_STATUS_REG_1H_EVENT					BIT(4)					 // One hour has occurred
#define	RTC_STATUS_REG_1D_EVENT					BIT(5)					 // One day has occurred
#define	RTC_STATUS_REG_ALARM					BIT(6)					 // Alarm interrupt generated; write 1 to release the interrupt line
#define	RTC_STATUS_REG_POWER_UP					BIT(7)					 // A reset occurred; write 1 to clear

/* RTC interrupts */
#define	RTC_INTERRUPTS_REG						MMIO32(RTC_BASE + 0x48)
#define	RTC_INTERRUPTS_REG_EVERY				GENMASK(1, 0)			 // Periodic interrupt period
#define	RTC_INTERRUPTS_REG_EVERY_SHIFT			0
#define	RTC_INTERRUPTS_REG_EVERY_SECOND			0x0
#define	RTC_INTERRUPTS_REG_EVERY_MINUTE			0x1
#define	RTC_INTERRUPTS_REG_EVERY_HOUR			0x2
#define	RTC_INTERRUPTS_REG_EVERY_DAY			0x3
#define	RTC_INTERRUPTS_REG_IT_TIMER				BIT(2)					 // Periodic interrupt enable
#define	RTC_INTERRUPTS_REG_IT_ALARM				BIT(3)					 // Alarm interrupt enable

/* RTC compensation LSB */
#define	RTC_COMP_LSB_REG						MMIO32(RTC_BASE + 0x4C)

/* RTC compensation MSB */
#define	RTC_COMP_MSB_REG						MMIO32(RTC_BASE + 0x50)


// MPUIO
// MPU I/O and keyboard interface (SPRU679A section 2)
#define	MPUIO_BASE											0xFFFB5000
/* General-purpose inputs */
#define	MPUIO_INPUT_LATCH									MMIO32(MPUIO_BASE + 0x00)

/* General-purpose outputs */
#define	MPUIO_OUTPUT_REG									MMIO32(MPUIO_BASE + 0x04)

/* Input/output control: 0 output, 1 input */
#define	MPUIO_IO_CNTL										MMIO32(MPUIO_BASE + 0x08)

/* Keyboard row inputs */
#define	MPUIO_KBR_LATCH										MMIO32(MPUIO_BASE + 0x10)
#define	MPUIO_KBR_LATCH_KBR_LATCH							GENMASK(4, 0)				 // Keyboard row inputs
#define	MPUIO_KBR_LATCH_KBR_LATCH_SHIFT						0

/* Keyboard column outputs */
#define	MPUIO_KBC_REG										MMIO32(MPUIO_BASE + 0x14)
#define	MPUIO_KBC_REG_KBC_REG								GENMASK(7, 0)				 // Keyboard column outputs
#define	MPUIO_KBC_REG_KBC_REG_SHIFT							0

/* GPIO event mode */
#define	MPUIO_GPIO_EVENT_MODE_REG							MMIO32(MPUIO_BASE + 0x18)
#define	MPUIO_GPIO_EVENT_MODE_REG_SET_GPIO_EVENT_MODE		BIT(0)						 // GPIO event mode enable
#define	MPUIO_GPIO_EVENT_MODE_REG_PIN_SELECT				GENMASK(4, 1)				 // MPUIO_IN pin number used as the GPIO_CLK event
#define	MPUIO_GPIO_EVENT_MODE_REG_PIN_SELECT_SHIFT			1

/* GPIO interrupt edge: 0 falling, 1 rising edge */
#define	MPUIO_GPIO_INT_EDGE_REG								MMIO32(MPUIO_BASE + 0x1C)

/* Keyboard interrupt */
#define	MPUIO_KBD_INT										MMIO32(MPUIO_BASE + 0x20)
#define	MPUIO_KBD_INT_KBD_INT								BIT(0)						 // Keyboard interrupt (active high)

/* GPIO interrupts (active high), after the mask; cleared on read */
#define	MPUIO_GPIO_INT										MMIO32(MPUIO_BASE + 0x24)

/* Keyboard mask interrupt */
#define	MPUIO_KBD_MASKIT									MMIO32(MPUIO_BASE + 0x28)
#define	MPUIO_KBD_MASKIT_KBD_MASKIT							BIT(0)						 // Mask is active at 1

/* GPIO mask interrupt: mask is active at 1 */
#define	MPUIO_GPIO_MASKIT									MMIO32(MPUIO_BASE + 0x2C)

/* GPIO debouncing */
#define	MPUIO_GPIO_DEBOUNCING_REG							MMIO32(MPUIO_BASE + 0x30)
#define	MPUIO_GPIO_DEBOUNCING_REG_GPIO_DEBOUNCING_REG		GENMASK(8, 0)				 // Debouncing time in 31-us steps
#define	MPUIO_GPIO_DEBOUNCING_REG_GPIO_DEBOUNCING_REG_SHIFT	0

/* MPUIO inputs latched after the debouncing time */
#define	MPUIO_GPIO_LATCH_REG								MMIO32(MPUIO_BASE + 0x34)


// PWL
// Pseudonoise pulse-width light modulator (SPRU689 section 1)
#define	PWL_BASE			0xFFFB5800
/* PWL level: mean value of the output, 0 = continuous 0, 255 = 255/256 cycles high */
#define	PWL_LEVEL			MMIO32(PWL_BASE + 0x00)

/* PWL control */
#define	PWL_CTRL			MMIO32(PWL_BASE + 0x04)
#define	PWL_CTRL_CLK_ENABLE	BIT(0)					 // Internal clock enable


// PWT
// Pulse-width tone (SPRU689 section 2)
#define	PWT_BASE					0xFFFB6000
/* Frequency control */
#define	PWT_FRC						MMIO32(PWT_BASE + 0x00)
#define	PWT_FRC_OCT					GENMASK(1, 0)			 // Octave selection
#define	PWT_FRC_OCT_SHIFT			0
#define	PWT_FRC_OCT_DIV2			0x0
#define	PWT_FRC_OCT_DIV4			0x1
#define	PWT_FRC_OCT_DIV8			0x2
#define	PWT_FRC_OCT_DIV16			0x3
#define	PWT_FRC_FRQ					GENMASK(5, 2)			 // Frequency selection: 12 half-tones 0-11, 12-15 illegal (SPRU689 Table 8)
#define	PWT_FRC_FRQ_SHIFT			2

/* Volume control */
#define	PWT_VRC						MMIO32(PWT_BASE + 0x04)
#define	PWT_VRC_ONOFF				BIT(0)					 // Tone on/off
#define	PWT_VRC_ONOFF_OFF			0x0
#define	PWT_VRC_ONOFF_ON			0x1
#define	PWT_VRC_VOL					GENMASK(6, 1)			 // Volume: output high for VOL + 1 PWT_CLK periods
#define	PWT_VRC_VOL_SHIFT			1

/* General control */
#define	PWT_GCR						MMIO32(PWT_BASE + 0x08)
#define	PWT_GCR_CLK_EN				BIT(0)					 // PWT clock enable
#define	PWT_GCR_TESTIN				BIT(1)					 // Divider 1/154
#define	PWT_GCR_TESTIN_DIVIDER_ON	0x0
#define	PWT_GCR_TESTIN_DIVIDER_OFF	0x2


// CAMERA
// Camera interface (SPRU684 section 1.1.10)
#define	CAMERA_BASE								0xFFFB6800
/* Clock control */
#define	CAMERA_CTRLCLOCK						MMIO32(CAMERA_BASE + 0x00)
#define	CAMERA_CTRLCLOCK_FOSCMOD				GENMASK(2, 0)				 // Frequency of the CAM.EXCLK clock
#define	CAMERA_CTRLCLOCK_FOSCMOD_SHIFT			0
#define	CAMERA_CTRLCLOCK_FOSCMOD_CLK_12MHZ		0x0
#define	CAMERA_CTRLCLOCK_FOSCMOD_CLK_6MHZ		0x2
#define	CAMERA_CTRLCLOCK_FOSCMOD_CLK_9_6MHZ		0x4
#define	CAMERA_CTRLCLOCK_FOSCMOD_CLK_24MHZ		0x5
#define	CAMERA_CTRLCLOCK_FOSCMOD_CLK_8MHZ		0x6
#define	CAMERA_CTRLCLOCK_POLCLK					BIT(3)						 // Polarity of CAM.LCLK
#define	CAMERA_CTRLCLOCK_POLCLK_RISING			0x0
#define	CAMERA_CTRLCLOCK_POLCLK_FALLING			0x8
#define	CAMERA_CTRLCLOCK_CAMEXCLK_EN			BIT(4)						 // Enable CAM.EXCLK
#define	CAMERA_CTRLCLOCK_MCLK_EN				BIT(5)						 // Enable the internal clock of the interface; required before any register access
#define	CAMERA_CTRLCLOCK_DPLL_EN				BIT(6)						 // Enable the DPLL source (48 MHz)
#define	CAMERA_CTRLCLOCK_LCLK_EN				BIT(7)						 // Enable the incoming CAM.LCLK

/* Interrupt source status; reading clears it */
#define	CAMERA_IT_STATUS						MMIO32(CAMERA_BASE + 0x04)
#define	CAMERA_IT_STATUS_V_UP					BIT(0)						 // Vertical sync rising edge occurred
#define	CAMERA_IT_STATUS_V_DOWN					BIT(1)						 // Vertical sync falling edge occurred
#define	CAMERA_IT_STATUS_H_UP					BIT(2)						 // Horizontal sync rising edge occurred
#define	CAMERA_IT_STATUS_H_DOWN					BIT(3)						 // Horizontal sync falling edge occurred
#define	CAMERA_IT_STATUS_FIFO_FULL				BIT(4)						 // Rising edge on the FIFO-full flag
#define	CAMERA_IT_STATUS_DATA_TRANSFER			BIT(5)						 // Data transfer: the trigger is reached

/* Camera-interface mode configuration */
#define	CAMERA_MODE								MMIO32(CAMERA_BASE + 0x08)
#define	CAMERA_MODE_ORDERCAMD					BIT(3)						 // Order of 2 consecutive bytes received from the camera (YUV)
#define	CAMERA_MODE_ORDERCAMD_NOT_SWAPPED		0x0
#define	CAMERA_MODE_ORDERCAMD_SWAPPED			0x8
#define	CAMERA_MODE_EN_V_UP						BIT(4)						 // Interrupt on the VSYNC rising edge enable
#define	CAMERA_MODE_EN_V_DOWN					BIT(5)						 // Interrupt on the VSYNC falling edge enable
#define	CAMERA_MODE_EN_H_UP						BIT(6)						 // Interrupt on the HSYNC rising edge enable
#define	CAMERA_MODE_EN_H_DOWN					BIT(7)						 // Interrupt on the HSYNC falling edge enable
#define	CAMERA_MODE_DMA							BIT(8)						 // DMA mode enable
#define	CAMERA_MODE_THRESHOLD					GENMASK(15, 9)				 // DMA request when the FIFO counter equals this value; set to 1 in DMA mode
#define	CAMERA_MODE_THRESHOLD_SHIFT				9
#define	CAMERA_MODE_EN_NIRQ						BIT(16)						 // Data transfer interrupt enable (bypass DMA mode)
#define	CAMERA_MODE_EN_FIFO_FULL				BIT(17)						 // Interrupt on FIFO_FULL enable
#define	CAMERA_MODE_RAZ_FIFO					BIT(18)						 // Clear the FIFO, its pointers, the FIFO-full interrupt and the peak counter; resynchronize

/* Status */
#define	CAMERA_STATUS							MMIO32(CAMERA_BASE + 0x0C)
#define	CAMERA_STATUS_VSTATUS					BIT(0)						 // CAM.VS status (edge detection)
#define	CAMERA_STATUS_HSTATUS					BIT(1)						 // CAM.HS status (edge detection)

/* Image data from the FIFO */
#define	CAMERA_CAMDATA							MMIO32(CAMERA_BASE + 0x10)

/* Camera-interface GPIO */
#define	CAMERA_GPIO								MMIO32(CAMERA_BASE + 0x14)
#define	CAMERA_GPIO_CAM_RST						BIT(0)						 // CAM.RST pin state: reset of the external camera module

/* FIFO peak counter; read the FIFO empty before clearing it */
#define	CAMERA_PEAK_COUNTER						MMIO32(CAMERA_BASE + 0x18)
#define	CAMERA_PEAK_COUNTER_PEAK_COUNTER		GENMASK(6, 0)				 // Maximum number of 32-bit words written to the FIFO during a transfer
#define	CAMERA_PEAK_COUNTER_PEAK_COUNTER_SHIFT	0


// MMC
// MMC/SD host controller (SPRU680 section 1.7)
#define	MMC_BASE							0xFFFB7800
/* MMC command */
#define	MMC_CMD								MMIO32(MMC_BASE + 0x00)
#define	MMC_CMD_Cmd_Index					GENMASK(5, 0)							 // Command index CMD0-CMD63
#define	MMC_CMD_Cmd_Index_SHIFT				0
#define	MMC_CMD_OD							BIT(6)									 // Card bus is in open-drain mode during the response
#define	MMC_CMD_OD_PUSH_PULL				0x0
#define	MMC_CMD_OD_OPEN_DRAIN				0x40
#define	MMC_CMD_Init						BIT(7)									 // Send the initialization stream (80 clocks) before the command
#define	MMC_CMD_Response					GENMASK(10, 8)							 // Command response
#define	MMC_CMD_Response_SHIFT				8
#define	MMC_CMD_Response_NONE				0x0
#define	MMC_CMD_Response_R1					0x100
#define	MMC_CMD_Response_R2					0x200
#define	MMC_CMD_Response_R3					0x300
#define	MMC_CMD_Response_R4					0x400
#define	MMC_CMD_Response_R5					0x500
#define	MMC_CMD_Response_R6					0x600
#define	MMC_CMD_Busy						BIT(11)									 // Command with busy response (R1b)
#define	MMC_CMD_Type						GENMASK(13, 12)							 // Command type; adtc also resets the FIFO
#define	MMC_CMD_Type_SHIFT					12
#define	MMC_CMD_Type_BC						0x0
#define	MMC_CMD_Type_BCR					0x1000
#define	MMC_CMD_Type_AC						0x2000
#define	MMC_CMD_Type_ADTC					0x3000
#define	MMC_CMD_SHR							BIT(14)									 // Stream command (adtc) or broadcast host response (bc)
#define	MMC_CMD_SHR_NORMAL					0x0
#define	MMC_CMD_SHR_STREAM_OR_HOST_RESPONSE	0x4000
#define	MMC_CMD_DDir						BIT(15)									 // Data direction, valid for type adtc
#define	MMC_CMD_DDir_WRITE					0x0
#define	MMC_CMD_DDir_READ					0x8000

/* MMC argument low: command argument bits 15-0 */
#define	MMC_ARGL							MMIO32(MMC_BASE + 0x04)

/* MMC argument high: command argument bits 31-16 */
#define	MMC_ARGH							MMIO32(MMC_BASE + 0x08)

/* MMC system configuration */
#define	MMC_CON								MMIO32(MMC_BASE + 0x0C)
#define	MMC_CON_Clk_div						GENMASK(7, 0)							 // Clock divider: 48-MHz reference clock / Clk_div
#define	MMC_CON_Clk_div_SHIFT				0
#define	MMC_CON_Clk_div_DISABLED			0x0
#define	MMC_CON_Power_up					BIT(11)									 // Power-up control: card powered up and controller core enabled
#define	MMC_CON_Mode						GENMASK(13, 12)							 // Operating mode select
#define	MMC_CON_Mode_SHIFT					12
#define	MMC_CON_Mode_MMC_SD					0x0
#define	MMC_CON_Mode_SPI_MODE1				0x1000
#define	MMC_CON_Mode_SYSTEST				0x2000
#define	MMC_CON_Mode_SPI_MODE2				0x3000
#define	MMC_CON_DW							BIT(15)									 // Data bus width, SD card only
#define	MMC_CON_DW_BITS_1					0x0
#define	MMC_CON_DW_BITS_4					0x8000

/* MMC status; write 1 to clear */
#define	MMC_STAT							MMIO32(MMC_BASE + 0x10)
#define	MMC_STAT_End_of_Cmd					BIT(0)									 // End-of-command phase
#define	MMC_STAT_Card_Busy					BIT(2)									 // Card enter busy state
#define	MMC_STAT_Block_RS					BIT(3)									 // Block received/sent
#define	MMC_STAT_EOF_Busy					BIT(4)									 // Card exit busy state
#define	MMC_STAT_Data_timeout				BIT(5)									 // Data-response time-out (no response)
#define	MMC_STAT_Data_CRC					BIT(6)									 // Data-CRC error
#define	MMC_STAT_Cmd_timeout				BIT(7)									 // Command-response time-out (no response)
#define	MMC_STAT_Cmd_CRC					BIT(8)									 // Command-CRC error
#define	MMC_STAT_A_Full						BIT(10)									 // Buffer almost-full
#define	MMC_STAT_A_Empty					BIT(11)									 // Buffer almost-empty
#define	MMC_STAT_OCR_busy					BIT(12)									 // OCR is busy (following CMD1 or ACMD41)
#define	MMC_STAT_Card_IRQ					BIT(13)									 // Card IRQ was received (following CMD40)
#define	MMC_STAT_Card_Err					BIT(14)									 // Card-status error exists in response

/* MMC system interrupt enable */
#define	MMC_IE								MMIO32(MMC_BASE + 0x14)
#define	MMC_IE_End_of_Cmd_IE				BIT(0)									 // End-of-command interrupt enable
#define	MMC_IE_Card_Busy_IE					BIT(2)									 // Card enter busy state interrupt enable
#define	MMC_IE_Block_RS_IE					BIT(3)									 // Block received/sent interrupt enable
#define	MMC_IE_EOF_Busy_IE					BIT(4)									 // Card exit busy state interrupt enable
#define	MMC_IE_Data_timeout_IE				BIT(5)									 // Data response time-out interrupt enable
#define	MMC_IE_Data_CRC_IE					BIT(6)									 // Data CRC-error interrupt enable
#define	MMC_IE_Cmd_timeout_IE				BIT(7)									 // Command response time-out interrupt enable
#define	MMC_IE_Cmd_CRC_IE					BIT(8)									 // Command CRC-error interrupt enable
#define	MMC_IE_A_Full_IE					BIT(10)									 // Buffer almost-full interrupt enable
#define	MMC_IE_A_Empty_IE					BIT(11)									 // Buffer almost-empty interrupt enable
#define	MMC_IE_OCR_busy_IE					BIT(12)									 // OCR busy interrupt enable
#define	MMC_IE_Card_IRQ_IE					BIT(13)									 // Card IRQ interrupt enable
#define	MMC_IE_Card_Err_IE					BIT(14)									 // Card status error interrupt enable

/* MMC command time-out */
#define	MMC_CTO								MMIO32(MMC_BASE + 0x18)
#define	MMC_CTO_CTO							GENMASK(7, 0)							 // Command time-out in clock cycles; 0xFE and 0xFF cannot be used
#define	MMC_CTO_CTO_SHIFT					0
#define	MMC_CTO_CTO_DISABLED				0x0

/* MMC data time-out: clock cycles, x1024 with SDIO.DTO_PS_En; 0 disables */
#define	MMC_DTO								MMIO32(MMC_BASE + 0x1C)

/* MMC TX/RX FIFO data (32 x 16 bits) */
#define	MMC_DATA							MMIO32(MMC_BASE + 0x20)

/* MMC block length */
#define	MMC_BLEN							MMIO32(MMC_BASE + 0x24)
#define	MMC_BLEN_BLEN						GENMASK(10, 0)							 // Block length in bytes minus 1; reads the remaining count
#define	MMC_BLEN_BLEN_SHIFT					0

/* MMC number of blocks */
#define	MMC_NBLK							MMIO32(MMC_BASE + 0x28)
#define	MMC_NBLK_NBLK						GENMASK(10, 0)							 // Number of blocks minus 1; reads the remaining count
#define	MMC_NBLK_NBLK_SHIFT					0

/* MMC buffer configuration */
#define	MMC_BUF								MMIO32(MMC_BASE + 0x2C)
#define	MMC_BUF_AE_Level					GENMASK(4, 0)							 // Buffer almost-empty level in words
#define	MMC_BUF_AE_Level_SHIFT				0
#define	MMC_BUF_TX_DMA_En					BIT(7)									 // Transmit DMA-channel enable
#define	MMC_BUF_AF_Level					GENMASK(12, 8)							 // Buffer almost-full level: words in the buffer minus 1
#define	MMC_BUF_AF_Level_SHIFT				8
#define	MMC_BUF_RX_DMA_En					BIT(15)									 // Receive DMA-channel enable

/* MMC serial port interface */
#define	MMC_SPI								MMIO32(MMC_BASE + 0x30)
#define	MMC_SPI_POL							BIT(0)									 // Clock polarity
#define	MMC_SPI_POL_RISING					0x0
#define	MMC_SPI_POL_FALLING					0x1
#define	MMC_SPI_PHA							BIT(1)									 // Clock phase
#define	MMC_SPI_CSD							BIT(2)									 // Chip-select disable: forces the selected CS inactive (high)
#define	MMC_SPI_CSM							BIT(3)									 // Chip-select mode
#define	MMC_SPI_CSM_AUTO					0x0
#define	MMC_SPI_CSM_MANUAL					0x8
#define	MMC_SPI_CS							GENMASK(5, 4)							 // Chip-select control
#define	MMC_SPI_CS_SHIFT					4
#define	MMC_SPI_CS_NONE						0x0
#define	MMC_SPI_CS_CS1						0x10
#define	MMC_SPI_CS_CS2						0x20
#define	MMC_SPI_CS_CS3						0x30
#define	MMC_SPI_TCSS						GENMASK(9, 8)							 // Chip-select setup time
#define	MMC_SPI_TCSS_SHIFT					8
#define	MMC_SPI_TCSS_CYCLES_1				0x0
#define	MMC_SPI_TCSS_CYCLES_2				0x100
#define	MMC_SPI_TCSS_CYCLES_3				0x200
#define	MMC_SPI_TCSS_CYCLES_4				0x300
#define	MMC_SPI_TCSH						GENMASK(11, 10)							 // Chip-select hold time
#define	MMC_SPI_TCSH_SHIFT					10
#define	MMC_SPI_TCSH_CYCLES_0_5				0x0
#define	MMC_SPI_TCSH_CYCLES_1_5				0x400
#define	MMC_SPI_TCSH_CYCLES_2_5				0x800
#define	MMC_SPI_TCSH_CYCLES_3_5				0xC00
#define	MMC_SPI_WnR							BIT(14)									 // Write/not read: BLEN decrements on a byte sent (1) or received (0)
#define	MMC_SPI_Start						BIT(15)									 // Start SPI transfer; reads as 0

/* MMC SDIO mode configuration */
#define	MMC_SDIO							MMIO32(MMC_BASE + 0x34)
#define	MMC_SDIO_DTO_PS_En					BIT(5)									 // Data-time-out prescaler enable
#define	MMC_SDIO_DTO_PS_En_X1				0x0
#define	MMC_SDIO_DTO_PS_En_X1024			0x20
#define	MMC_SDIO_CER1_3_En					BIT(13)									 // Card-status error on bit 3 of response R1 enable

/* MMC system test */
#define	MMC_SYST							MMIO32(MMC_BASE + 0x38)
#define	MMC_SYST_CS1_dat					BIT(1)									 // C/S1 output signal data value
#define	MMC_SYST_CS2_dat					BIT(2)									 // C/S2 output signal data value
#define	MMC_SYST_CS3_dat					BIT(3)									 // C/S3 output signal data value
#define	MMC_SYST_SPI_CK_dat					BIT(4)									 // SPI clock output signal data value
#define	MMC_SYST_MMC_CK_dat					BIT(5)									 // MMC clock output signal data value
#define	MMC_SYST_CMD_dat					BIT(6)									 // CMD/SO input/output signal data value
#define	MMC_SYST_CMD_dir					BIT(7)									 // CMD/SO signal direction
#define	MMC_SYST_CMD_dir_INPUT				0x0
#define	MMC_SYST_CMD_dir_OUTPUT				0x80
#define	MMC_SYST_DAT0_dat					BIT(8)									 // DAT0/SI input/output signal data value
#define	MMC_SYST_DAT1_dat					BIT(9)									 // DAT1 input/output signal data value
#define	MMC_SYST_DAT2_dat					BIT(10)									 // DAT2 input/output signal data value
#define	MMC_SYST_DAT3_dat					BIT(11)									 // DAT3 input/output signal data value
#define	MMC_SYST_DAT_dir					BIT(12)									 // DAT3-DAT0 signals direction
#define	MMC_SYST_DAT_dir_INPUT				0x0
#define	MMC_SYST_DAT_dir_OUTPUT				0x1000
#define	MMC_SYST_RDY_dat					BIT(13)									 // Ready/busy input signal data value

/* MMC module version */
#define	MMC_REV								MMIO32(MMC_BASE + 0x3C)
#define	MMC_REV_REV							GENMASK(7, 0)							 // Module-version number: major in bits 7-4, minor in bits 3-0
#define	MMC_REV_REV_SHIFT					0

/* MMC command response (MMC_RSP0..MMC_RSP7) */
#define	MMC_RSP(n)							MMIO32(MMC_BASE + 0x40 + ((n) * 0x4))


// TIMER32K
// 32-kHz OS timer (SPRU682A section 3)
#define	TIMER32K_BASE						0xFFFB9000
/* Tick value */
#define	TIMER32K_TVR						MMIO32(TIMER32K_BASE + 0x00)
#define	TIMER32K_TVR_TICK_VALUE_REG			GENMASK(23, 0)					 // Value loaded when the timer passes through 0 or starts
#define	TIMER32K_TVR_TICK_VALUE_REG_SHIFT	0

/* Tick counter */
#define	TIMER32K_TCR						MMIO32(TIMER32K_BASE + 0x04)
#define	TIMER32K_TCR_TICK_COUNTER_REG		GENMASK(23, 0)					 // Value of the timer
#define	TIMER32K_TCR_TICK_COUNTER_REG_SHIFT	0

/* Timer control */
#define	TIMER32K_CR							MMIO32(TIMER32K_BASE + 0x08)
#define	TIMER32K_CR_TSS						BIT(0)							 // Timer start/stop; cleared by hardware at 0 in one-shot mode
#define	TIMER32K_CR_TSS_STOP				0x0
#define	TIMER32K_CR_TSS_START				0x1
#define	TIMER32K_CR_TRB						BIT(1)							 // Timer reload; cleared by hardware after the reload
#define	TIMER32K_CR_IT_ENA					BIT(2)							 // Interrupt enable
#define	TIMER32K_CR_ARL						BIT(3)							 // Autoreload/start
#define	TIMER32K_CR_ARL_ONE_SHOT			0x0
#define	TIMER32K_CR_ARL_AUTORELOAD			0x8


// USB_HOST
// USB host controller, OHCI (SPRU677 section 3, Table 1)
#define	USB_HOST_BASE							0xFFFBA000
/* OHCI revision number */
#define	USB_HOST_HcRevision						MMIO32(USB_HOST_BASE + 0x00)
#define	USB_HOST_HcRevision_REV					GENMASK(7, 0)								 // OHCI specification revision the controller is based on
#define	USB_HOST_HcRevision_REV_SHIFT			0

/* HC operating mode */
#define	USB_HOST_HcControl						MMIO32(USB_HOST_BASE + 0x04)
#define	USB_HOST_HcControl_CBSR					GENMASK(1, 0)								 // Control/bulk service ratio
#define	USB_HOST_HcControl_CBSR_SHIFT			0
#define	USB_HOST_HcControl_CBSR_RATIO_1_1		0x0
#define	USB_HOST_HcControl_CBSR_RATIO_2_1		0x1
#define	USB_HOST_HcControl_CBSR_RATIO_3_1		0x2
#define	USB_HOST_HcControl_CBSR_RATIO_4_1		0x3
#define	USB_HOST_HcControl_PLE					BIT(2)										 // Periodic list enable
#define	USB_HOST_HcControl_IE					BIT(3)										 // Isochronous enable
#define	USB_HOST_HcControl_CLE					BIT(4)										 // Control list enable
#define	USB_HOST_HcControl_BLE					BIT(5)										 // Bulk list enable
#define	USB_HOST_HcControl_HCFS					GENMASK(7, 6)								 // Host controller functional state
#define	USB_HOST_HcControl_HCFS_SHIFT			6
#define	USB_HOST_HcControl_HCFS_USBRESET		0x0
#define	USB_HOST_HcControl_HCFS_USBRESUME		0x40
#define	USB_HOST_HcControl_HCFS_USBOPERATIONAL	0x80
#define	USB_HOST_HcControl_HCFS_USBSUSPEND		0xC0
#define	USB_HOST_HcControl_IR					BIT(8)										 // Interrupt routing: must be 0 to route the interrupt to the MPU level 2 handler
#define	USB_HOST_HcControl_RWC					BIT(9)										 // Remote wake-up connected: no effect on OMAP5910
#define	USB_HOST_HcControl_RWE					BIT(10)										 // Remote wake-up enable: no effect on OMAP5910

/* HC command and status */
#define	USB_HOST_HcCommandStatus				MMIO32(USB_HOST_BASE + 0x08)
#define	USB_HOST_HcCommandStatus_HCR			BIT(0)										 // Host controller reset: write 1 for a software reset
#define	USB_HOST_HcCommandStatus_CLF			BIT(1)										 // Control list filled
#define	USB_HOST_HcCommandStatus_BLF			BIT(2)										 // Bulk list filled
#define	USB_HOST_HcCommandStatus_OCR			BIT(3)										 // Ownership change request
#define	USB_HOST_HcCommandStatus_SOC			GENMASK(17, 16)								 // Scheduling overrun count
#define	USB_HOST_HcCommandStatus_SOC_SHIFT		16

/* HC interrupt status; write 1 to clear */
#define	USB_HOST_HcInterruptStatus				MMIO32(USB_HOST_BASE + 0x0C)
#define	USB_HOST_HcInterruptStatus_SO			BIT(0)										 // Scheduling overrun
#define	USB_HOST_HcInterruptStatus_WDH			BIT(1)										 // Write done head
#define	USB_HOST_HcInterruptStatus_SF			BIT(2)										 // Start of frame
#define	USB_HOST_HcInterruptStatus_RD			BIT(3)										 // Resume detected
#define	USB_HOST_HcInterruptStatus_UE			BIT(4)										 // Unrecoverable error
#define	USB_HOST_HcInterruptStatus_FNO			BIT(5)										 // Frame number overflow
#define	USB_HOST_HcInterruptStatus_RHSC			BIT(6)										 // Root hub status change
#define	USB_HOST_HcInterruptStatus_OC			BIT(30)										 // Ownership change: not implemented

/* HC interrupt enable; write 1 to set */
#define	USB_HOST_HcInterruptEnable				MMIO32(USB_HOST_BASE + 0x10)
#define	USB_HOST_HcInterruptEnable_SO			BIT(0)										 // Scheduling overrun
#define	USB_HOST_HcInterruptEnable_WDH			BIT(1)										 // Write done head
#define	USB_HOST_HcInterruptEnable_SF			BIT(2)										 // Start of frame
#define	USB_HOST_HcInterruptEnable_RD			BIT(3)										 // Resume detected
#define	USB_HOST_HcInterruptEnable_UE			BIT(4)										 // Unrecoverable error
#define	USB_HOST_HcInterruptEnable_FNO			BIT(5)										 // Frame number overflow
#define	USB_HOST_HcInterruptEnable_RHSC			BIT(6)										 // Root hub status change
#define	USB_HOST_HcInterruptEnable_OC			BIT(30)										 // Ownership change: no effect on OMAP5910
#define	USB_HOST_HcInterruptEnable_MIE			BIT(31)										 // Master interrupt enable

/* HC interrupt disable; write 1 to clear the HcInterruptEnable bit */
#define	USB_HOST_HcInterruptDisable				MMIO32(USB_HOST_BASE + 0x14)
#define	USB_HOST_HcInterruptDisable_SO			BIT(0)										 // Scheduling overrun
#define	USB_HOST_HcInterruptDisable_WDH			BIT(1)										 // Write done head
#define	USB_HOST_HcInterruptDisable_SF			BIT(2)										 // Start of frame
#define	USB_HOST_HcInterruptDisable_RD			BIT(3)										 // Resume detected
#define	USB_HOST_HcInterruptDisable_UE			BIT(4)										 // Unrecoverable error
#define	USB_HOST_HcInterruptDisable_FNO			BIT(5)										 // Frame number overflow
#define	USB_HOST_HcInterruptDisable_RHSC		BIT(6)										 // Root hub status change
#define	USB_HOST_HcInterruptDisable_OC			BIT(30)										 // Ownership change: no effect on OMAP5910
#define	USB_HOST_HcInterruptDisable_MIE			BIT(31)										 // Master interrupt enable

/* Local bus virtual address of the HCCA */
#define	USB_HOST_HcHCCA							MMIO32(USB_HOST_BASE + 0x18)
#define	USB_HOST_HcHCCA_HCCA					GENMASK(31, 8)								 // HCCA address bits 31-8
#define	USB_HOST_HcHCCA_HCCA_SHIFT				8

/* Local bus virtual address of the current periodic ED */
#define	USB_HOST_HcPeriodCurrentED				MMIO32(USB_HOST_BASE + 0x1C)
#define	USB_HOST_HcPeriodCurrentED_PCED			GENMASK(31, 4)								 // Current periodic ED address bits 31-4
#define	USB_HOST_HcPeriodCurrentED_PCED_SHIFT	4

/* Local bus virtual address of the head of the control ED list */
#define	USB_HOST_HcControlHeadED				MMIO32(USB_HOST_BASE + 0x20)
#define	USB_HOST_HcControlHeadED_CHED			GENMASK(31, 4)								 // Head control ED address bits 31-4
#define	USB_HOST_HcControlHeadED_CHED_SHIFT		4

/* Local bus virtual address of the current control ED */
#define	USB_HOST_HcControlCurrentED				MMIO32(USB_HOST_BASE + 0x24)
#define	USB_HOST_HcControlCurrentED_CCED		GENMASK(31, 4)								 // Current control ED address bits 31-4
#define	USB_HOST_HcControlCurrentED_CCED_SHIFT	4

/* Local bus virtual address of the head of the bulk ED list */
#define	USB_HOST_HcBulkHeadED					MMIO32(USB_HOST_BASE + 0x28)
#define	USB_HOST_HcBulkHeadED_BHED				GENMASK(31, 4)								 // Head bulk ED address bits 31-4
#define	USB_HOST_HcBulkHeadED_BHED_SHIFT		4

/* Local bus virtual address of the current bulk ED */
#define	USB_HOST_HcBulkCurrentED				MMIO32(USB_HOST_BASE + 0x2C)
#define	USB_HOST_HcBulkCurrentED_BCED			GENMASK(31, 4)								 // Current bulk ED address bits 31-4
#define	USB_HOST_HcBulkCurrentED_BCED_SHIFT		4

/* Local bus virtual address of the head of the done TD queue */
#define	USB_HOST_HcDoneHead						MMIO32(USB_HOST_BASE + 0x30)
#define	USB_HOST_HcDoneHead_DH					GENMASK(31, 4)								 // Last TD added to the done queue, address bits 31-4
#define	USB_HOST_HcDoneHead_DH_SHIFT			4

/* HC frame interval */
#define	USB_HOST_HcFmInterval					MMIO32(USB_HOST_BASE + 0x34)
#define	USB_HOST_HcFmInterval_FI				GENMASK(13, 0)								 // Frame interval in 12-MHz clocks, nominally 11999
#define	USB_HOST_HcFmInterval_FI_SHIFT			0
#define	USB_HOST_HcFmInterval_FSMPS				GENMASK(30, 16)								 // Largest full-speed data packet in bit times
#define	USB_HOST_HcFmInterval_FSMPS_SHIFT		16
#define	USB_HOST_HcFmInterval_FIT				BIT(31)										 // Frame interval toggle: toggled by the driver on every FI change

/* HC frame remaining */
#define	USB_HOST_HcFmRemaining					MMIO32(USB_HOST_BASE + 0x38)
#define	USB_HOST_HcFmRemaining_FR				GENMASK(13, 0)								 // Full-speed bit times remaining in the current frame
#define	USB_HOST_HcFmRemaining_FR_SHIFT			0
#define	USB_HOST_HcFmRemaining_FRT				BIT(31)										 // Frame remaining toggle: loaded from FIT

/* HC frame number */
#define	USB_HOST_HcFmNumber						MMIO32(USB_HOST_BASE + 0x3C)
#define	USB_HOST_HcFmNumber_FN					GENMASK(15, 0)								 // Current USB frame number
#define	USB_HOST_HcFmNumber_FN_SHIFT			0

/* HC periodic start */
#define	USB_HOST_HcPeriodicStart				MMIO32(USB_HOST_BASE + 0x40)
#define	USB_HOST_HcPeriodicStart_PS				GENMASK(13, 0)								 // Periodic start: frame position where periodic EDs get priority
#define	USB_HOST_HcPeriodicStart_PS_SHIFT		0

/* HC low-speed threshold */
#define	USB_HOST_HcLSThreshold					MMIO32(USB_HOST_BASE + 0x44)
#define	USB_HOST_HcLSThreshold_LST				GENMASK(13, 0)								 // Low-speed threshold in full-speed bit times
#define	USB_HOST_HcLSThreshold_LST_SHIFT		0

/* HC root hub A */
#define	USB_HOST_HcRhDescriptorA				MMIO32(USB_HOST_BASE + 0x48)
#define	USB_HOST_HcRhDescriptorA_NDP			GENMASK(7, 0)								 // Number of downstream ports: always 3
#define	USB_HOST_HcRhDescriptorA_NDP_SHIFT		0
#define	USB_HOST_HcRhDescriptorA_PSM			BIT(8)										 // Power switching mode
#define	USB_HOST_HcRhDescriptorA_PSM_GLOBAL		0x0
#define	USB_HOST_HcRhDescriptorA_PSM_PER_PORT	0x100
#define	USB_HOST_HcRhDescriptorA_NPS			BIT(9)										 // No power switching
#define	USB_HOST_HcRhDescriptorA_NPS_SWITCHED	0x0
#define	USB_HOST_HcRhDescriptorA_NPS_ALWAYS_ON	0x200
#define	USB_HOST_HcRhDescriptorA_DT				BIT(10)										 // Device type: always 0, not a compound device
#define	USB_HOST_HcRhDescriptorA_OCPM			BIT(11)										 // Overcurrent protection mode: no effect on OMAP5910
#define	USB_HOST_HcRhDescriptorA_NOCP			BIT(12)										 // No overcurrent protection
#define	USB_HOST_HcRhDescriptorA_POTPG			GENMASK(31, 24)								 // Power-on to power-good time in 2-ms units
#define	USB_HOST_HcRhDescriptorA_POTPG_SHIFT	24

/* HC root hub B */
#define	USB_HOST_HcRhDescriptorB				MMIO32(USB_HOST_BASE + 0x4C)
#define	USB_HOST_HcRhDescriptorB_DR				GENMASK(15, 0)								 // Device removable: bit n for port n (1-3)
#define	USB_HOST_HcRhDescriptorB_DR_SHIFT		0
#define	USB_HOST_HcRhDescriptorB_PPCM			GENMASK(31, 16)								 // Port power control mask: bit n for port n (1-3)
#define	USB_HOST_HcRhDescriptorB_PPCM_SHIFT		16

/* HC root hub status */
#define	USB_HOST_HcRhStatus						MMIO32(USB_HOST_BASE + 0x50)
#define	USB_HOST_HcRhStatus_LPS					BIT(0)										 // Local power status; write 1: clear global power
#define	USB_HOST_HcRhStatus_OCI					BIT(1)										 // Overcurrent indicator: always 0
#define	USB_HOST_HcRhStatus_DRWE				BIT(15)										 // Device remote wake-up enable; write 1: set remote wake-up enable
#define	USB_HOST_HcRhStatus_LPSC				BIT(16)										 // Local power status change; write 1: set global power
#define	USB_HOST_HcRhStatus_OCIC				BIT(17)										 // Overcurrent indication change; write 1 to clear
#define	USB_HOST_HcRhStatus_CRWE				BIT(31)										 // Write 1: clear remote wake-up enable

/* HC port control and status (HcRhPortStatus1..HcRhPortStatus3) */
#define	USB_HOST_HcRhPortStatus(n)				MMIO32(USB_HOST_BASE + 0x54 + ((n) * 0x4))
#define	USB_HOST_HcRhPortStatus_CCS_CPE			BIT(0)										 // Current connection status; write 1: clear port enable
#define	USB_HOST_HcRhPortStatus_PES_SPE			BIT(1)										 // Port enable status; write 1: set port enable
#define	USB_HOST_HcRhPortStatus_PSS_SPS			BIT(2)										 // Port suspend status; write 1: set port suspend
#define	USB_HOST_HcRhPortStatus_POCI_CSS		BIT(3)										 // Port overcurrent indicator; write 1: clear suspend status
#define	USB_HOST_HcRhPortStatus_PRS_SPR			BIT(4)										 // Port reset status; write 1: set port reset
#define	USB_HOST_HcRhPortStatus_PPS_SPP			BIT(8)										 // Port power status; write 1: set port power
#define	USB_HOST_HcRhPortStatus_LSDA_CPP		BIT(9)										 // Low-speed device attached; write 1: clear port power
#define	USB_HOST_HcRhPortStatus_CSC				BIT(16)										 // Connect status change
#define	USB_HOST_HcRhPortStatus_PESC			BIT(17)										 // Enable status change
#define	USB_HOST_HcRhPortStatus_PSSC			BIT(18)										 // Suspend status change
#define	USB_HOST_HcRhPortStatus_OCIC			BIT(19)										 // Overcurrent indicator change
#define	USB_HOST_HcRhPortStatus_PRSC			BIT(20)										 // Reset status change

/* Local bus virtual address of the last unrecoverable error */
#define	USB_HOST_HostUEAddr						MMIO32(USB_HOST_BASE + 0xE0)

/* Local bus cycle type of the last unrecoverable error */
#define	USB_HOST_HostUEStatus					MMIO32(USB_HOST_BASE + 0xE4)
#define	USB_HOST_HostUEStatus_UEAccess			BIT(0)										 // Access type when the unrecoverable error occurred
#define	USB_HOST_HostUEStatus_UEAccess_READ		0x0
#define	USB_HOST_HostUEStatus_UEAccess_WRITE	0x1

/* Host mastered local bus time-out control */
#define	USB_HOST_HostTimeoutCtrl				MMIO32(USB_HOST_BASE + 0xE8)
#define	USB_HOST_HostTimeoutCtrl_TO_DIS			BIT(0)										 // Local bus time-out disable: 0 = unrecoverable error after 4096 local bus clocks

/* Host controller revision */
#define	USB_HOST_HostRevision					MMIO32(USB_HOST_BASE + 0xEC)
#define	USB_HOST_HostRevision_MinorRev			GENMASK(3, 0)								 // Minor revision number
#define	USB_HOST_HostRevision_MinorRev_SHIFT	0
#define	USB_HOST_HostRevision_MajorRev			GENMASK(7, 4)								 // Major revision number
#define	USB_HOST_HostRevision_MajorRev_SHIFT	4


// FAC
// Frame adjustment counter (SPRU677 FAC section 24, Table 96)
#define	FAC_BASE				0xFFFBA800
/* Frame adjustment reference count: frame-synchronization counts per period; 0 disables counting */
#define	FAC_FARC				MMIO32(FAC_BASE + 0x00)

/* Frame start count: frame-start rising edges in the last FARC period */
#define	FAC_FSC					MMIO32(FAC_BASE + 0x04)

/* Control and configuration */
#define	FAC_CTRL				MMIO32(FAC_BASE + 0x08)
#define	FAC_CTRL_CNT			BIT(0)					 // Counting mode
#define	FAC_CTRL_CNT_HALT		0x0
#define	FAC_CTRL_CNT_CONTINUOUS	0x1
#define	FAC_CTRL_RUN			BIT(1)					 // Counter enable: 0 resets the counters, FSC and the pending interrupt
#define	FAC_CTRL_INT_ENABLE		BIT(2)					 // Interrupt when FSC is updated

/* Status */
#define	FAC_STATUS				MMIO32(FAC_BASE + 0x0C)
#define	FAC_STATUS_FSC_FULL		BIT(0)					 // FSC updated; cleared by an FSC read or RUN = 0

/* Frame synchronization counter */
#define	FAC_SYNC_CNT			MMIO32(FAC_BASE + 0x10)

/* Frame start counter */
#define	FAC_START_CNT			MMIO32(FAC_BASE + 0x14)


// HDQ
// HDQ/1-Wire interface (SPRU688 section 1)
#define	HDQ_BASE				0xFFFBC000
/* TX write data, used in both the HDQ and 1-Wire modes */
#define	HDQ_TXR					MMIO32(HDQ_BASE + 0x00)

/* RX receive buffer: next received character; 1-Wire mode uses only bit 0 */
#define	HDQ_RXR					MMIO32(HDQ_BASE + 0x04)

/* Control and status */
#define	HDQ_CSR					MMIO32(HDQ_BASE + 0x08)
#define	HDQ_CSR_MODE			BIT(0)					 // Protocol
#define	HDQ_CSR_MODE_HDQ		0x0
#define	HDQ_CSR_MODE_ONE_WIRE	0x1
#define	HDQ_CSR_R_W				BIT(1)					 // Direction of the next command
#define	HDQ_CSR_R_W_WRITE		0x0
#define	HDQ_CSR_R_W_READ		0x2
#define	HDQ_CSR_INIT			BIT(2)					 // With GO, send an initialization pulse; returns to 0 after the pulse
#define	HDQ_CSR_PRES			BIT(3)					 // Presence detect received, 1-Wire mode only
#define	HDQ_CSR_GO				BIT(4)					 // Write 1 to send the command; returns to 0 when complete
#define	HDQ_CSR_PD				BIT(5)					 // Power-down mode; while 0 only a write of PD is allowed
#define	HDQ_CSR_PD_CLOCKS_OFF	0x0
#define	HDQ_CSR_PD_CLOCKS_ON	0x20
#define	HDQ_CSR_INTEN			BIT(6)					 // Interrupt enable
#define	HDQ_CSR_SB				BIT(7)					 // Bit mode
#define	HDQ_CSR_SB_BYTE			0x0
#define	HDQ_CSR_SB_SINGLE_BIT	0x80

/* Interrupt status; reading clears it */
#define	HDQ_ISR					MMIO32(HDQ_BASE + 0x0C)
#define	HDQ_ISR_PDT0_INT		BIT(0)					 // Presence detect (1-Wire) or time-out on read (HDQ)
#define	HDQ_ISR_RX_INT			BIT(1)					 // Read complete
#define	HDQ_ISR_TX_INT			BIT(2)					 // TX completed


// UART_TIPB_SWITCH
// UART TIPB switches, MPU side: UART1-3 at index 0-2 (SPRU676 section 2.4)
#define	UART_TIPB_SWITCH_BASE									0xFFFBC800
/* TIPB switch configuration */
#define	UART_TIPB_SWITCH_RHSW_ARM_CNF(n)						MMIO32(UART_TIPB_SWITCH_BASE + 0x00 + ((n) * 0x40))
#define	UART_TIPB_SWITCH_RHSW_ARM_CNF_ARM_PERIPH_LOCK			BIT(0)												 // MPU lock of the UART
#define	UART_TIPB_SWITCH_RHSW_ARM_CNF_ARM_PERIPH_LOCK_NO_LOCK	0x0
#define	UART_TIPB_SWITCH_RHSW_ARM_CNF_ARM_PERIPH_LOCK_LOCK		0x1
#define	UART_TIPB_SWITCH_RHSW_ARM_CNF_DSP_PERIPH_LOCK			BIT(1)												 // DSP lock of the UART
#define	UART_TIPB_SWITCH_RHSW_ARM_CNF_DSP_PERIPH_LOCK_NO_LOCK	0x0
#define	UART_TIPB_SWITCH_RHSW_ARM_CNF_DSP_PERIPH_LOCK_LOCK		0x2

/* TIPB switch status */
#define	UART_TIPB_SWITCH_RHSW_ARM_STA(n)						MMIO32(UART_TIPB_SWITCH_BASE + 0x04 + ((n) * 0x40))
#define	UART_TIPB_SWITCH_RHSW_ARM_STA_RHSW_ERR_NIRQ				BIT(0)												 // Error interrupt line
#define	UART_TIPB_SWITCH_RHSW_ARM_STA_RHSW_ERR_NIRQ_CLEAR		0x0
#define	UART_TIPB_SWITCH_RHSW_ARM_STA_RHSW_ERR_NIRQ_NORMAL		0x1
#define	UART_TIPB_SWITCH_RHSW_ARM_STA_RHSW_DMAREQ_ERR			BIT(1)												 // DMA request error (by name)
#define	UART_TIPB_SWITCH_RHSW_ARM_STA_RHSW_ITPEND_ERR			BIT(2)												 // Interrupt pending error (by name)
#define	UART_TIPB_SWITCH_RHSW_ARM_STA_RHSW_BOTH_LCK_ERR			BIT(3)												 // Lock error


// LPG1
// LED pulse generator (SPRU689 section 3)
#define	LPG1_BASE					0xFFFBD000
#define	LPG1						0xFFFBD000

#define	LPG2_BASE					0xFFFBD800
#define	LPG2						0xFFFBD800

/* LPG control */
#define	LPG_LCR(base)				MMIO32((base) + 0x00)
#define	LPG_LCR_PERCTRL				GENMASK(2, 0)			 // LED blink period, in 256-Hz clock cycles
#define	LPG_LCR_PERCTRL_SHIFT		0
#define	LPG_LCR_PERCTRL_MS_125		0x0
#define	LPG_LCR_PERCTRL_MS_250		0x1
#define	LPG_LCR_PERCTRL_MS_500		0x2
#define	LPG_LCR_PERCTRL_MS_1000		0x3
#define	LPG_LCR_PERCTRL_MS_1500		0x4
#define	LPG_LCR_PERCTRL_MS_2000		0x5
#define	LPG_LCR_PERCTRL_MS_2500		0x6
#define	LPG_LCR_PERCTRL_MS_3000		0x7
#define	LPG_LCR_ONCTRL				GENMASK(5, 3)			 // Time LED is on, in 256-Hz clock cycles
#define	LPG_LCR_ONCTRL_SHIFT		3
#define	LPG_LCR_ONCTRL_CYCLES_1		0x0
#define	LPG_LCR_ONCTRL_CYCLES_2		0x8
#define	LPG_LCR_ONCTRL_CYCLES_4		0x10
#define	LPG_LCR_ONCTRL_CYCLES_8		0x18
#define	LPG_LCR_ONCTRL_CYCLES_12	0x20
#define	LPG_LCR_ONCTRL_CYCLES_16	0x28
#define	LPG_LCR_ONCTRL_CYCLES_20	0x30
#define	LPG_LCR_ONCTRL_CYCLES_24	0x38
#define	LPG_LCR_LPGRES				BIT(6)					 // LPG counter reset, active low: 0 resets the generator and switches off the LED
#define	LPG_LCR_PERM_ON				BIT(7)					 // Force permanent light on

/* Power management */
#define	LPG_PMR(base)				MMIO32((base) + 0x04)
#define	LPG_PMR_CLK_EN				BIT(0)					 // Functional clock enable
#define	LPG_PMR_CLK_EN_DISABLED		0x0
#define	LPG_PMR_CLK_EN_ENABLED		0x1


// GPIO
// MPU/DSP shared GPIO (SPRU679A section 1)
#define	GPIO_BASE					0xFFFCE000
/* Data input */
#define	GPIO_DATA_INPUT_REG			MMIO32(GPIO_BASE + 0x00)

/* Data output */
#define	GPIO_DATA_OUTPUT_REG		MMIO32(GPIO_BASE + 0x04)

/* Direction control: 0 output, 1 input */
#define	GPIO_DIRECTION_CONTROL_REG	MMIO32(GPIO_BASE + 0x08)

/* Interrupt control: 0 high-to-low, 1 low-to-high transition */
#define	GPIO_INTERRUPT_CONTROL_REG	MMIO32(GPIO_BASE + 0x0C)

/* Interrupt mask: 0 enables, 1 disables the interrupt */
#define	GPIO_INTERRUPT_MASK_REG		MMIO32(GPIO_BASE + 0x10)

/* Interrupt status: 1 requests an interrupt; write 1 to clear */
#define	GPIO_INTERRUPT_STATUS_REG	MMIO32(GPIO_BASE + 0x14)

/* MPU GPIO pin control: 0 DSP GPIO pin, 1 MPU GPIO pin */
#define	GPIO_PIN_CONTROL_REG		MMIO32(GPIO_BASE + 0x18)


// MAILBOX
// MPU/DSP shared mailboxes (SPRU683A section 1.1, Table 1)
#define	MAILBOX_BASE			0xFFFCF000
/* MPU to DSP 1 data word; written only by the MPU */
#define	MAILBOX_ARM2DSP1		MMIO32(MAILBOX_BASE + 0x00)

/* MPU to DSP 1 command word; written only by the MPU, raises DSP INT5 */
#define	MAILBOX_ARM2DSP1b		MMIO32(MAILBOX_BASE + 0x04)

/* DSP to MPU 1 data word; written only by the DSP */
#define	MAILBOX_DSP2ARM1		MMIO32(MAILBOX_BASE + 0x08)

/* DSP to MPU 1 command word; written only by the DSP, raises MPU level-1 IRQ 10 */
#define	MAILBOX_DSP2ARM1b		MMIO32(MAILBOX_BASE + 0x0C)

/* DSP to MPU 2 data word; written only by the DSP */
#define	MAILBOX_DSP2ARM2		MMIO32(MAILBOX_BASE + 0x10)

/* DSP to MPU 2 command word; written only by the DSP, raises MPU level-1 IRQ 11 */
#define	MAILBOX_DSP2ARM2b		MMIO32(MAILBOX_BASE + 0x14)

/* ARM2DSP1 interrupt generated; cleared when the DSP reads ARM2DSP1b */
#define	MAILBOX_ARM2DSP1_Flag	MMIO32(MAILBOX_BASE + 0x18)

/* DSP2ARM1 interrupt generated; cleared when the MPU reads DSP2ARM1b */
#define	MAILBOX_DSP2ARM1_Flag	MMIO32(MAILBOX_BASE + 0x1C)

/* DSP2ARM2 interrupt generated; cleared when the MPU reads DSP2ARM2b */
#define	MAILBOX_DSP2ARM2_Flag	MMIO32(MAILBOX_BASE + 0x20)

/* MPU to DSP 2 data word; written only by the MPU */
#define	MAILBOX_ARM2DSP2		MMIO32(MAILBOX_BASE + 0x24)

/* MPU to DSP 2 command word; written only by the MPU, raises DSP INT19 */
#define	MAILBOX_ARM2DSP2b		MMIO32(MAILBOX_BASE + 0x28)

/* ARM2DSP2 interrupt generated; cleared when the DSP reads ARM2DSP2b */
#define	MAILBOX_ARM2DSP2_Flag	MMIO32(MAILBOX_BASE + 0x2C)


// IH2
// MPU level-1 and level-2 interrupt handler (SPRU671 section 13)
#define	IH2_BASE						0xFFFE0000
#define	IH2								0xFFFE0000

#define	IH1_BASE						0xFFFECB00
#define	IH1								0xFFFECB00

/* Interrupt input: bit n is IRQ_n */
#define	IH_ITR(base)					MMIO32((base) + 0x00)

/* Mask interrupt: bit n is IRQ_n_MSK */
#define	IH_MIR(base)					MMIO32((base) + 0x04)

/* Interrupt encoded source (IRQ) */
#define	IH_SIR_IRQ_CODE(base)			MMIO32((base) + 0x10)
#define	IH_SIR_IRQ_CODE_IRQ_NUM			GENMASK(4, 0)						 // IRQ interrupt currently serviced by the MPU
#define	IH_SIR_IRQ_CODE_IRQ_NUM_SHIFT	0

/* Interrupt encoded source (FIQ) */
#define	IH_SIR_FIQ_CODE(base)			MMIO32((base) + 0x14)
#define	IH_SIR_FIQ_CODE_FIQ_NUM			GENMASK(4, 0)						 // FIQ interrupt currently serviced by the MPU
#define	IH_SIR_FIQ_CODE_FIQ_NUM_SHIFT	0

/* Interrupt control */
#define	IH_CONTROL_REG(base)			MMIO32((base) + 0x18)
#define	IH_CONTROL_REG_NEW_IRQ_AGR		BIT(0)								 // New IRQ agreement: reset IRQ output, clear source IRQ register, enable new IRQ generation
#define	IH_CONTROL_REG_NEW_FIQ_AGR		BIT(1)								 // New FIQ agreement: reset FIQ output, clear source FIQ register, enable new FIQ generation

/* Interrupt priority level for IRQ n */
#define	IH_ILR(base, n)					MMIO32(base + 0x1C + ((n) * 0x4))
#define	IH_ILR_FIQ						BIT(0)								 // Route to FIQ
#define	IH_ILR_FIQ_IRQ					0x0
#define	IH_ILR_FIQ_FIQ					0x1
#define	IH_ILR_SENS_EDGE				BIT(1)								 // Trigger type
#define	IH_ILR_SENS_EDGE_FALLING_EDGE	0x0
#define	IH_ILR_SENS_EDGE_LOW_LEVEL		0x2
#define	IH_ILR_PRIORITY					GENMASK(6, 2)						 // Priority level when routed to IRQ or FIQ
#define	IH_ILR_PRIORITY_SHIFT			2

/* Software interrupt set: writing 1 to bit n raises edge-triggered IRQ n; reads 0 */
#define	IH_ISR(base)					MMIO32((base) + 0x9C)


// ULPD
// Ultra low-power device (SPRU678A section 4.1, Table 26)
#define	ULPD_BASE										0xFFFE0800
/* Lower 32-kHz tick count during gauging */
#define	ULPD_COUNTER_32_LSB								MMIO32(ULPD_BASE + 0x00)

/* Upper 32-kHz tick count during gauging */
#define	ULPD_COUNTER_32_MSB								MMIO32(ULPD_BASE + 0x04)

/* Lower high-frequency tick count during gauging */
#define	ULPD_COUNTER_HIGH_FREQ_LSB						MMIO32(ULPD_BASE + 0x08)

/* Upper high-frequency tick count during gauging */
#define	ULPD_COUNTER_HIGH_FREQ_MSB						MMIO32(ULPD_BASE + 0x0C)

/* Gauging control */
#define	ULPD_GAUGING_CTRL_REG							MMIO32(ULPD_BASE + 0x10)
#define	ULPD_GAUGING_CTRL_REG_GAUGING_EN				BIT(0)						 // Enable gauging
#define	ULPD_GAUGING_CTRL_REG_SELECT_HI_FREQ_CLOCK		BIT(1)						 // High-frequency clock; only 0 (12 MHz) is allowed

/* Interrupt status */
#define	ULPD_IT_STATUS_REG								MMIO32(ULPD_BASE + 0x14)
#define	ULPD_IT_STATUS_REG_IT_GAUGING					BIT(0)						 // End of gauging
#define	ULPD_IT_STATUS_REG_OVERFLOW_HI_FREQ				BIT(1)						 // High-frequency counter overflowed during gauging
#define	ULPD_IT_STATUS_REG_OVERFLOW_32					BIT(2)						 // 32-kHz counter overflowed during gauging
#define	ULPD_IT_STATUS_REG_IT_WAKEUP_USB				BIT(3)						 // USB function wake-up interrupt, shared with the gauging interrupt

/* Number of 32-kHz clocks to wake up */
#define	ULPD_SETUP_ANALOG_CELL3_ULPD1_REG				MMIO32(ULPD_BASE + 0x24)

/* Clock output and inactive values */
#define	ULPD_CLOCK_CTRL_REG								MMIO32(ULPD_BASE + 0x30)
#define	ULPD_CLOCK_CTRL_REG_MODEM_32K_EN				BIT(0)						 // Enable the 32-kHz frequency on the UART clock
#define	ULPD_CLOCK_CTRL_REG_COM_MCLK_INV				BIT(1)						 // MCLK is high when inactive
#define	ULPD_CLOCK_CTRL_REG_SDW_MCLK_INV				BIT(2)						 // BCLK is high when inactive
#define	ULPD_CLOCK_CTRL_REG_USB_MCLK_EN					BIT(4)						 // Enable USB.CLKO
#define	ULPD_CLOCK_CTRL_REG_DIS_USB_PVCI_CLK			BIT(5)						 // Disable the USB function clock for the FAC counter

/* Software clock requests */
#define	ULPD_SOFT_REQ_REG								MMIO32(ULPD_BASE + 0x34)
#define	ULPD_SOFT_REQ_REG_SOFT_DPLL_REQ					BIT(0)						 // Software request for the 48-MHz DPLL; not possible with DPLL_CTRL_REG.PLL_ENABLE=0
#define	ULPD_SOFT_REQ_REG_SOFT_COM_REQ					BIT(1)						 // Software request for clocking on MCLK
#define	ULPD_SOFT_REQ_REG_SOFT_SDW_REQ					BIT(2)						 // Software request for clocking on BCLK
#define	ULPD_SOFT_REQ_REG_SOFT_USB_REQ					BIT(3)						 // Software request for clocking on USB.CLK0
#define	ULPD_SOFT_REQ_REG_USB_REQ_EN					BIT(4)						 // Enable the USB function hardware DPLL request

/* 32-kHz clocks from active BFAIL/EXT_FIQ to RST_HOST_OUT */
#define	ULPD_COUNTER_32_FIQ_REG							MMIO32(ULPD_BASE + 0x38)
#define	ULPD_COUNTER_32_FIQ_REG_COUNTER_32_FIQ			GENMASK(7, 0)				 // Delay in 32-kHz clocks
#define	ULPD_COUNTER_32_FIQ_REG_COUNTER_32_FIQ_SHIFT	0

/* 48-MHz DPLL control */
#define	ULPD_DPLL_CTRL_REG								MMIO32(ULPD_BASE + 0x3C)
#define	ULPD_DPLL_CTRL_REG_LOCK							BIT(0)						 // DPLL is in lock mode
#define	ULPD_DPLL_CTRL_REG_BREAKLN						BIT(1)						 // 0: the DPLL has lost the lock
#define	ULPD_DPLL_CTRL_REG_BYPASS_DIV					GENMASK(3, 2)				 // Reserved; write the reset value
#define	ULPD_DPLL_CTRL_REG_BYPASS_DIV_SHIFT				2
#define	ULPD_DPLL_CTRL_REG_PLL_ENABLE					BIT(4)						 // Request lock mode; 0 switches to bypass mode
#define	ULPD_DPLL_CTRL_REG_PLL_DIV						GENMASK(6, 5)				 // Reserved; write the reset value
#define	ULPD_DPLL_CTRL_REG_PLL_DIV_SHIFT				5
#define	ULPD_DPLL_CTRL_REG_PLL_MULT						GENMASK(11, 7)				 // Reserved; write the reset value
#define	ULPD_DPLL_CTRL_REG_PLL_MULT_SHIFT				7
#define	ULPD_DPLL_CTRL_REG_IOB							BIT(13)						 // Initialize on break: return to bypass mode and relock when the lock is lost

/* Hardware request status */
#define	ULPD_STATUS_REQ_REG								MMIO32(ULPD_BASE + 0x40)
#define	ULPD_STATUS_REQ_REG_CHIP_IDLE					BIT(0)						 // Internal CHIP_IDLE
#define	ULPD_STATUS_REQ_REG_WAKEUP_nREQ					BIT(1)						 // Internal WAKEUP_nREQ, active low
#define	ULPD_STATUS_REQ_REG_PERIPH_nREQ					BIT(2)						 // Internal peripheral clock request, active low
#define	ULPD_STATUS_REQ_REG_COM_MCLK_REQ				BIT(3)						 // Clock request from MCLKREQ
#define	ULPD_STATUS_REQ_REG_SDW_MCLK_REQ				BIT(4)						 // Clock request from BCLKREQ
#define	ULPD_STATUS_REQ_REG_USB_MCLK_REQ				BIT(5)						 // Clock request from the USB host
#define	ULPD_STATUS_REQ_REG_USB_DPLL_MCLK_REQ			BIT(6)						 // 48-MHz DPLL wake-up request from the USB interface
#define	ULPD_STATUS_REQ_REG_CAM_DPLL_MCLK_REQ			BIT(7)						 // 48-MHz DPLL wake-up request from the camera interface
#define	ULPD_STATUS_REQ_REG_USB_HOST_DPLL_REQ			BIT(8)						 // DPLL wake-up request from the USB host
#define	ULPD_STATUS_REQ_REG_UART1_DPLL_REQ				BIT(9)						 // DPLL wake-up request from UART1
#define	ULPD_STATUS_REQ_REG_UART2_DPLL_REQ				BIT(10)						 // DPLL wake-up request from UART2
#define	ULPD_STATUS_REQ_REG_UART3_DPLL_REQ				BIT(11)						 // DPLL wake-up request from UART3
#define	ULPD_STATUS_REQ_REG_MMC_DPLL_REQ				BIT(12)						 // DPLL wake-up request from the MMC
#define	ULPD_STATUS_REQ_REG_MODEM_NSHUTDOWN				BIT(13)						 // State of the RST_HOST_OUT pin

/* APLL lock time in CLK (12/13 MHz) periods */
#define	ULPD_LOCK_TIME_REGISTER							MMIO32(ULPD_BASE + 0x48)

/* APLL control and APLL/DPLL selection */
#define	ULPD_APLL_CTRL_REG								MMIO32(ULPD_BASE + 0x4C)
#define	ULPD_APLL_CTRL_REG_APLL_NDPLL_SWITCH			BIT(0)						 // 48-MHz source
#define	ULPD_APLL_CTRL_REG_APLL_NDPLL_SWITCH_DPLL		0x0
#define	ULPD_APLL_CTRL_REG_APLL_NDPLL_SWITCH_APLL		0x1
#define	ULPD_APLL_CTRL_REG_SEL							BIT(3)						 // Reference divider for 48-MHz APLL generation
#define	ULPD_APLL_CTRL_REG_SEL_DIV13					0x0
#define	ULPD_APLL_CTRL_REG_SEL_DIV12					0x8

/* Power control */
#define	ULPD_POWER_CTRL_REG								MMIO32(ULPD_BASE + 0x50)
#define	ULPD_POWER_CTRL_REG_LOW_PWR_EN					BIT(0)						 // Enable the LOW_PWR output pin
#define	ULPD_POWER_CTRL_REG_LOW_PWR_REQ					BIT(1)						 // Low-power software request; drives LOW_PWR high with LOW_PWR_EN
#define	ULPD_POWER_CTRL_REG_SW_RST						BIT(2)						 // RST_HOST_OUT follows SW_NSHUTDOWN instead of BFAIL/EXT_FIQ and the 32k counter
#define	ULPD_POWER_CTRL_REG_SW_NSHUTDOWN				BIT(3)						 // RST_HOST_OUT level when SW_RST=1; 0 is active low


// CONFIG
// OMAP5910 configuration registers (SPRU671 section 15)
#define	CONFIG_BASE															0xFFFE1000
/* Functional multiplexing control 0 */
#define	CONFIG_FUNC_MUX_CTRL_0												MMIO32(CONFIG_BASE + 0x00)
#define	CONFIG_FUNC_MUX_CTRL_0_BVLZ_MASK_OUT								BIT(10)						 // Allow AND gating of outputs with the BFAIL/EXT_FIQ pin
#define	CONFIG_FUNC_MUX_CTRL_0_BVLZ_MASK_IN									BIT(11)						 // Allow AND gating of inputs with the BFAIL/EXT_FIQ pin
#define	CONFIG_FUNC_MUX_CTRL_0_PWR_MASK_OUT									BIT(12)						 // Allow AND gating of outputs with COM_PWR_REQ (GPIO9) and COM_STS (MPUIO3)
#define	CONFIG_FUNC_MUX_CTRL_0_PWR_MASK_IN									BIT(13)						 // Allow AND gating of inputs with COM_PWR_REQ (GPIO9) and COM_STS (MPUIO3)
#define	CONFIG_FUNC_MUX_CTRL_0_NRESET_ENABLE								BIT(14)						 // Allow AND gating of outputs with CHIP_NRESET_OUT
#define	CONFIG_FUNC_MUX_CTRL_0_VBUS_MODE									BIT(18)						 // USB vbus_ctrl input source
#define	CONFIG_FUNC_MUX_CTRL_0_VBUS_MODE_HARDWARE							0x0
#define	CONFIG_FUNC_MUX_CTRL_0_VBUS_MODE_VBUS_CTRL							0x40000
#define	CONFIG_FUNC_MUX_CTRL_0_VBUS_CTRL									BIT(19)						 // USB insertion/disconnection indication
#define	CONFIG_FUNC_MUX_CTRL_0_VBUS_CTRL_DISCONNECTED						0x0
#define	CONFIG_FUNC_MUX_CTRL_0_VBUS_CTRL_INSERTED							0x80000
#define	CONFIG_FUNC_MUX_CTRL_0_LRU_SEL										BIT(20)						 // Traffic controller arbitration algorithm; change only while the DSP is in reset
#define	CONFIG_FUNC_MUX_CTRL_0_LRU_SEL_LRU									0x0
#define	CONFIG_FUNC_MUX_CTRL_0_LRU_SEL_DYNAMIC								0x100000
#define	CONFIG_FUNC_MUX_CTRL_0_LB_RESET_DISABLE								BIT(22)						 // Local bus reset from USB_HHC; set when using USB_HHC
#define	CONFIG_FUNC_MUX_CTRL_0_CTRL_288_1									BIT(31)						 // chip_nwakeup control
#define	CONFIG_FUNC_MUX_CTRL_0_CTRL_288_1_ULPD								0x0
#define	CONFIG_FUNC_MUX_CTRL_0_CTRL_288_1_STATIC_VALID						0x80000000

/* Functional multiplexing control 1 */
#define	CONFIG_FUNC_MUX_CTRL_1												MMIO32(CONFIG_BASE + 0x04)

/* Functional multiplexing control 2 */
#define	CONFIG_FUNC_MUX_CTRL_2												MMIO32(CONFIG_BASE + 0x08)
#define	CONFIG_FUNC_MUX_CTRL_2_IT_OBS										GENMASK(12, 6)				 // Interrupt observed on UART3.TX: 0 functional, 1..101 observability
#define	CONFIG_FUNC_MUX_CTRL_2_IT_OBS_SHIFT									6
#define	CONFIG_FUNC_MUX_CTRL_2_DMAREQ_OBS									GENMASK(18, 13)				 // DMA request observed on UART3.RX: 0 functional, 1..50 observability
#define	CONFIG_FUNC_MUX_CTRL_2_DMAREQ_OBS_SHIFT								13

/* Compatibility mode control 0 */
#define	CONFIG_COMP_MODE_CTRL_0												MMIO32(CONFIG_BASE + 0x0C)
#define	CONFIG_COMP_MODE_CTRL_0_CONF_COMPATIBILITY_R						GENMASK(15, 0)				 // Write 0xEAEF to enable the configuration bits at offset 0x10 and above
#define	CONFIG_COMP_MODE_CTRL_0_CONF_COMPATIBILITY_R_SHIFT					0
#define	CONFIG_COMP_MODE_CTRL_0_CONF_COMPATIBILITY_R_NATIVE_MODE			0xEAEF

/* Functional multiplexing control 3 */
#define	CONFIG_FUNC_MUX_CTRL_3												MMIO32(CONFIG_BASE + 0x10)

/* Functional multiplexing control 4 */
#define	CONFIG_FUNC_MUX_CTRL_4												MMIO32(CONFIG_BASE + 0x14)
#define	CONFIG_FUNC_MUX_CTRL_4_CONF_MCBSP1_SYNC_R							GENMASK(14, 12)				 // Multiplexing of the I/O that defaults to MCBSP1.FSX
#define	CONFIG_FUNC_MUX_CTRL_4_CONF_MCBSP1_SYNC_R_SHIFT						12
#define	CONFIG_FUNC_MUX_CTRL_4_CONF_MCBSP1_DOUT_R							GENMASK(17, 15)				 // Multiplexing of the I/O that defaults to MCBSP1.DX
#define	CONFIG_FUNC_MUX_CTRL_4_CONF_MCBSP1_DOUT_R_SHIFT						15
#define	CONFIG_FUNC_MUX_CTRL_4_CONF_CAM_EXCLK_R								GENMASK(23, 21)				 // Multiplexing of the I/O that defaults to CAM.EXCLK
#define	CONFIG_FUNC_MUX_CTRL_4_CONF_CAM_EXCLK_R_SHIFT						21
#define	CONFIG_FUNC_MUX_CTRL_4_CONF_CAM_LCLK_R								GENMASK(26, 24)				 // Multiplexing of the I/O that defaults to CAM.LCLK
#define	CONFIG_FUNC_MUX_CTRL_4_CONF_CAM_LCLK_R_SHIFT						24
#define	CONFIG_FUNC_MUX_CTRL_4_CONF_CAM_D_7_R								GENMASK(29, 27)				 // Multiplexing of the I/O that defaults to CAM.D[7]
#define	CONFIG_FUNC_MUX_CTRL_4_CONF_CAM_D_7_R_SHIFT							27

/* Functional multiplexing control 5 */
#define	CONFIG_FUNC_MUX_CTRL_5												MMIO32(CONFIG_BASE + 0x18)
#define	CONFIG_FUNC_MUX_CTRL_5_CONF_CAM_D_6_R								GENMASK(2, 0)				 // Multiplexing of the I/O that defaults to CAM.D[6]
#define	CONFIG_FUNC_MUX_CTRL_5_CONF_CAM_D_6_R_SHIFT							0
#define	CONFIG_FUNC_MUX_CTRL_5_CONF_CAM_D_5_R								GENMASK(5, 3)				 // Multiplexing of the I/O that defaults to CAM.D[5]
#define	CONFIG_FUNC_MUX_CTRL_5_CONF_CAM_D_5_R_SHIFT							3
#define	CONFIG_FUNC_MUX_CTRL_5_CONF_CAM_D_4_R								GENMASK(8, 6)				 // Multiplexing of the I/O that defaults to CAM.D[4]
#define	CONFIG_FUNC_MUX_CTRL_5_CONF_CAM_D_4_R_SHIFT							6
#define	CONFIG_FUNC_MUX_CTRL_5_CONF_CAM_D_3_R								GENMASK(11, 9)				 // Multiplexing of the I/O that defaults to CAM.D[3]
#define	CONFIG_FUNC_MUX_CTRL_5_CONF_CAM_D_3_R_SHIFT							9
#define	CONFIG_FUNC_MUX_CTRL_5_CONF_CAM_D_2_R								GENMASK(14, 12)				 // Multiplexing of the I/O that defaults to CAM.D[2]
#define	CONFIG_FUNC_MUX_CTRL_5_CONF_CAM_D_2_R_SHIFT							12
#define	CONFIG_FUNC_MUX_CTRL_5_CONF_CAM_D_1_R								GENMASK(17, 15)				 // Multiplexing of the I/O that defaults to CAM.D[1]
#define	CONFIG_FUNC_MUX_CTRL_5_CONF_CAM_D_1_R_SHIFT							15
#define	CONFIG_FUNC_MUX_CTRL_5_CONF_CAM_D_0_R								GENMASK(20, 18)				 // Multiplexing of the I/O that defaults to CAM.D[0]
#define	CONFIG_FUNC_MUX_CTRL_5_CONF_CAM_D_0_R_SHIFT							18
#define	CONFIG_FUNC_MUX_CTRL_5_CONF_CAM_VS_R								GENMASK(23, 21)				 // Multiplexing of the I/O that defaults to CAM.VS
#define	CONFIG_FUNC_MUX_CTRL_5_CONF_CAM_VS_R_SHIFT							21
#define	CONFIG_FUNC_MUX_CTRL_5_CONF_CAM_HS_R								GENMASK(26, 24)				 // Multiplexing of the I/O that defaults to CAM.HS
#define	CONFIG_FUNC_MUX_CTRL_5_CONF_CAM_HS_R_SHIFT							24
#define	CONFIG_FUNC_MUX_CTRL_5_CONF_CAM_RSTZ_R								GENMASK(29, 27)				 // Multiplexing of the I/O that defaults to CAM.RSTZ
#define	CONFIG_FUNC_MUX_CTRL_5_CONF_CAM_RSTZ_R_SHIFT						27

/* Functional multiplexing control 6 */
#define	CONFIG_FUNC_MUX_CTRL_6												MMIO32(CONFIG_BASE + 0x1C)
#define	CONFIG_FUNC_MUX_CTRL_6_CONF_TX3_R									GENMASK(2, 0)				 // Multiplexing of the I/O that defaults to UART3.TX
#define	CONFIG_FUNC_MUX_CTRL_6_CONF_TX3_R_SHIFT								0
#define	CONFIG_FUNC_MUX_CTRL_6_CONF_RX3_R									GENMASK(5, 3)				 // Multiplexing of the I/O that defaults to UART3.RX
#define	CONFIG_FUNC_MUX_CTRL_6_CONF_RX3_R_SHIFT								3
#define	CONFIG_FUNC_MUX_CTRL_6_CONF_GPIO_15_R								GENMASK(8, 6)				 // Multiplexing of the I/O that defaults to GPIO15
#define	CONFIG_FUNC_MUX_CTRL_6_CONF_GPIO_15_R_SHIFT							6
#define	CONFIG_FUNC_MUX_CTRL_6_CONF_GPIO_14_R								GENMASK(11, 9)				 // Multiplexing of the I/O that defaults to GPIO14
#define	CONFIG_FUNC_MUX_CTRL_6_CONF_GPIO_14_R_SHIFT							9
#define	CONFIG_FUNC_MUX_CTRL_6_CONF_GPIO_13_R								GENMASK(14, 12)				 // Multiplexing of the I/O that defaults to GPIO13
#define	CONFIG_FUNC_MUX_CTRL_6_CONF_GPIO_13_R_SHIFT							12
#define	CONFIG_FUNC_MUX_CTRL_6_CONF_GPIO_12_R								GENMASK(17, 15)				 // Multiplexing of the I/O that defaults to GPIO12
#define	CONFIG_FUNC_MUX_CTRL_6_CONF_GPIO_12_R_SHIFT							15
#define	CONFIG_FUNC_MUX_CTRL_6_CONF_GPIO_11_R								GENMASK(20, 18)				 // Multiplexing of the I/O that defaults to GPIO11
#define	CONFIG_FUNC_MUX_CTRL_6_CONF_GPIO_11_R_SHIFT							18
#define	CONFIG_FUNC_MUX_CTRL_6_CONF_GPIO_7_R								GENMASK(23, 21)				 // Multiplexing of the I/O that defaults to GPIO7
#define	CONFIG_FUNC_MUX_CTRL_6_CONF_GPIO_7_R_SHIFT							21
#define	CONFIG_FUNC_MUX_CTRL_6_CONF_GPIO_6_R								GENMASK(26, 24)				 // Multiplexing of the I/O that defaults to GPIO6
#define	CONFIG_FUNC_MUX_CTRL_6_CONF_GPIO_6_R_SHIFT							24
#define	CONFIG_FUNC_MUX_CTRL_6_CONF_GPIO_4_R								GENMASK(29, 27)				 // Multiplexing of the I/O that defaults to GPIO4
#define	CONFIG_FUNC_MUX_CTRL_6_CONF_GPIO_4_R_SHIFT							27

/* Functional multiplexing control 7 */
#define	CONFIG_FUNC_MUX_CTRL_7												MMIO32(CONFIG_BASE + 0x20)
#define	CONFIG_FUNC_MUX_CTRL_7_CONF_GPIO_3_R								GENMASK(2, 0)				 // Multiplexing of the I/O that defaults to GPIO3
#define	CONFIG_FUNC_MUX_CTRL_7_CONF_GPIO_3_R_SHIFT							0
#define	CONFIG_FUNC_MUX_CTRL_7_CONF_GPIO_2_R								GENMASK(5, 3)				 // Multiplexing of the I/O that defaults to GPIO2
#define	CONFIG_FUNC_MUX_CTRL_7_CONF_GPIO_2_R_SHIFT							3
#define	CONFIG_FUNC_MUX_CTRL_7_CONF_GPIO_1_R								GENMASK(8, 6)				 // Multiplexing of the I/O that defaults to GPIO1
#define	CONFIG_FUNC_MUX_CTRL_7_CONF_GPIO_1_R_SHIFT							6
#define	CONFIG_FUNC_MUX_CTRL_7_CONF_GPIO_0_R								GENMASK(11, 9)				 // Multiplexing of the I/O that defaults to GPIO0
#define	CONFIG_FUNC_MUX_CTRL_7_CONF_GPIO_0_R_SHIFT							9
#define	CONFIG_FUNC_MUX_CTRL_7_CONF_ARMIO_5_R								GENMASK(14, 12)				 // Multiplexing of the I/O that defaults to MPUIO5
#define	CONFIG_FUNC_MUX_CTRL_7_CONF_ARMIO_5_R_SHIFT							12
#define	CONFIG_FUNC_MUX_CTRL_7_CONF_ARMIO_4_R								GENMASK(17, 15)				 // Multiplexing of the I/O that defaults to MPUIO4
#define	CONFIG_FUNC_MUX_CTRL_7_CONF_ARMIO_4_R_SHIFT							15
#define	CONFIG_FUNC_MUX_CTRL_7_CONF_ARMIO_2_R								GENMASK(20, 18)				 // Multiplexing of the I/O that defaults to MPUIO2
#define	CONFIG_FUNC_MUX_CTRL_7_CONF_ARMIO_2_R_SHIFT							18

/* Functional multiplexing control 8 */
#define	CONFIG_FUNC_MUX_CTRL_8												MMIO32(CONFIG_BASE + 0x24)
#define	CONFIG_FUNC_MUX_CTRL_8_CONF_WIRE_SDI_R								GENMASK(2, 0)				 // Multiplexing of the I/O that defaults to UWIRE.SDI
#define	CONFIG_FUNC_MUX_CTRL_8_CONF_WIRE_SDI_R_SHIFT						0
#define	CONFIG_FUNC_MUX_CTRL_8_CONF_WIRE_SDO_R								GENMASK(5, 3)				 // Multiplexing of the I/O that defaults to UWIRE.SDO
#define	CONFIG_FUNC_MUX_CTRL_8_CONF_WIRE_SDO_R_SHIFT						3
#define	CONFIG_FUNC_MUX_CTRL_8_CONF_WIRE_SCLK_R								GENMASK(8, 6)				 // Multiplexing of the I/O that defaults to UWIRE.SCLK
#define	CONFIG_FUNC_MUX_CTRL_8_CONF_WIRE_SCLK_R_SHIFT						6
#define	CONFIG_FUNC_MUX_CTRL_8_CONF_WIRE_NSCS0_R							GENMASK(11, 9)				 // Multiplexing of the I/O that defaults to UWIRE.CS0
#define	CONFIG_FUNC_MUX_CTRL_8_CONF_WIRE_NSCS0_R_SHIFT						9
#define	CONFIG_FUNC_MUX_CTRL_8_CONF_WIRE_NSCS3_R							GENMASK(14, 12)				 // Multiplexing of the I/O that defaults to UWIRE.CS3
#define	CONFIG_FUNC_MUX_CTRL_8_CONF_WIRE_NSCS3_R_SHIFT						12
#define	CONFIG_FUNC_MUX_CTRL_8_CONF_ARM_BOOT_R								GENMASK(29, 27)				 // Multiplexing of the I/O that defaults to MPU_BOOT
#define	CONFIG_FUNC_MUX_CTRL_8_CONF_ARM_BOOT_R_SHIFT						27

/* Functional multiplexing control 9 */
#define	CONFIG_FUNC_MUX_CTRL_9												MMIO32(CONFIG_BASE + 0x28)
#define	CONFIG_FUNC_MUX_CTRL_9_CONF_COM_SHUTDOWN_R							GENMASK(2, 0)				 // Multiplexing of the I/O that defaults to RST_HOST_OUT
#define	CONFIG_FUNC_MUX_CTRL_9_CONF_COM_SHUTDOWN_R_SHIFT					0
#define	CONFIG_FUNC_MUX_CTRL_9_CONF_MCBSP3_CLK_R							GENMASK(5, 3)				 // Multiplexing of the I/O that defaults to MCBSP3.CLKX
#define	CONFIG_FUNC_MUX_CTRL_9_CONF_MCBSP3_CLK_R_SHIFT						3
#define	CONFIG_FUNC_MUX_CTRL_9_CONF_RTS1_R									GENMASK(14, 12)				 // Multiplexing of the I/O that defaults to UART1.RTS
#define	CONFIG_FUNC_MUX_CTRL_9_CONF_RTS1_R_SHIFT							12
#define	CONFIG_FUNC_MUX_CTRL_9_CONF_TX1_R									GENMASK(23, 21)				 // Multiplexing of the I/O that defaults to UART1.TX
#define	CONFIG_FUNC_MUX_CTRL_9_CONF_TX1_R_SHIFT								21
#define	CONFIG_FUNC_MUX_CTRL_9_CONF_MCSI1_DOUT_R							GENMASK(26, 24)				 // Multiplexing of the I/O that defaults to MCSI1.DOUT
#define	CONFIG_FUNC_MUX_CTRL_9_CONF_MCSI1_DOUT_R_SHIFT						24
#define	CONFIG_FUNC_MUX_CTRL_9_CONF_UARTS_CLKREQ_R							GENMASK(29, 27)				 // Multiplexing of the I/O that defaults to UART3.CLKREQ
#define	CONFIG_FUNC_MUX_CTRL_9_CONF_UARTS_CLKREQ_R_SHIFT					27

/* Functional multiplexing control A */
#define	CONFIG_FUNC_MUX_CTRL_A												MMIO32(CONFIG_BASE + 0x2C)
#define	CONFIG_FUNC_MUX_CTRL_A_CONF_UARTS_CLKIO_R							GENMASK(2, 0)				 // Multiplexing of the I/O that defaults to BCLK
#define	CONFIG_FUNC_MUX_CTRL_A_CONF_UARTS_CLKIO_R_SHIFT						0
#define	CONFIG_FUNC_MUX_CTRL_A_CONF_MCSI1_SYNC_R							GENMASK(5, 3)				 // Multiplexing of the I/O that defaults to MCSI1.SYNC
#define	CONFIG_FUNC_MUX_CTRL_A_CONF_MCSI1_SYNC_R_SHIFT						3
#define	CONFIG_FUNC_MUX_CTRL_A_CONF_MCSI1_BCLK_R							GENMASK(8, 6)				 // Multiplexing of the I/O that defaults to MCSI1.CLK
#define	CONFIG_FUNC_MUX_CTRL_A_CONF_MCSI1_BCLK_R_SHIFT						6
#define	CONFIG_FUNC_MUX_CTRL_A_CONF_MCSI1_DIN_R								GENMASK(11, 9)				 // Multiplexing of the I/O that defaults to MCSI1.DIN
#define	CONFIG_FUNC_MUX_CTRL_A_CONF_MCSI1_DIN_R_SHIFT						9
#define	CONFIG_FUNC_MUX_CTRL_A_CONF_CLK32K_OUT_R							GENMASK(14, 12)				 // Multiplexing of the I/O that defaults to CLK32K_OUT
#define	CONFIG_FUNC_MUX_CTRL_A_CONF_CLK32K_OUT_R_SHIFT						12
#define	CONFIG_FUNC_MUX_CTRL_A_CONF_MMC_DAT2_R								GENMASK(20, 18)				 // Multiplexing of the I/O that defaults to MMC.DAT2
#define	CONFIG_FUNC_MUX_CTRL_A_CONF_MMC_DAT2_R_SHIFT						18
#define	CONFIG_FUNC_MUX_CTRL_A_CONF_MMC_DAT1_R								GENMASK(26, 24)				 // Multiplexing of the I/O that defaults to MMC.DAT1
#define	CONFIG_FUNC_MUX_CTRL_A_CONF_MMC_DAT1_R_SHIFT						24

/* Functional multiplexing control B */
#define	CONFIG_FUNC_MUX_CTRL_B												MMIO32(CONFIG_BASE + 0x30)
#define	CONFIG_FUNC_MUX_CTRL_B_CONF_MCSI2_CLK_R								GENMASK(5, 3)				 // Multiplexing of the I/O that defaults to MCSI2.CLK
#define	CONFIG_FUNC_MUX_CTRL_B_CONF_MCSI2_CLK_R_SHIFT						3
#define	CONFIG_FUNC_MUX_CTRL_B_CONF_MCSI2_DIN_R								GENMASK(8, 6)				 // Multiplexing of the I/O that defaults to MCSI2.DIN
#define	CONFIG_FUNC_MUX_CTRL_B_CONF_MCSI2_DIN_R_SHIFT						6
#define	CONFIG_FUNC_MUX_CTRL_B_CONF_MCSI2_DOUT_R							GENMASK(11, 9)				 // Multiplexing of the I/O that defaults to MCSI2.DOUT
#define	CONFIG_FUNC_MUX_CTRL_B_CONF_MCSI2_DOUT_R_SHIFT						9
#define	CONFIG_FUNC_MUX_CTRL_B_CONF_MCSI2_SYNC_R							GENMASK(14, 12)				 // Multiplexing of the I/O that defaults to MCSI2.SYNC
#define	CONFIG_FUNC_MUX_CTRL_B_CONF_MCSI2_SYNC_R_SHIFT						12
#define	CONFIG_FUNC_MUX_CTRL_B_CONF_COM_MCLK_REQ_R							GENMASK(20, 18)				 // Multiplexing of the I/O that defaults to UART2.CLKREQ
#define	CONFIG_FUNC_MUX_CTRL_B_CONF_COM_MCLK_REQ_R_SHIFT					18

/* Functional multiplexing control C */
#define	CONFIG_FUNC_MUX_CTRL_C												MMIO32(CONFIG_BASE + 0x34)
#define	CONFIG_FUNC_MUX_CTRL_C_CONF_MCBSP2_DIN_R							GENMASK(2, 0)				 // Multiplexing of the I/O that defaults to MCBSP2.DR
#define	CONFIG_FUNC_MUX_CTRL_C_CONF_MCBSP2_DIN_R_SHIFT						0
#define	CONFIG_FUNC_MUX_CTRL_C_CONF_MCBSP2_CLKR_R							GENMASK(8, 6)				 // Multiplexing of the I/O that defaults to MCBSP2.CLKR
#define	CONFIG_FUNC_MUX_CTRL_C_CONF_MCBSP2_CLKR_R_SHIFT						6
#define	CONFIG_FUNC_MUX_CTRL_C_CONF_MCBSP2_RSYNC_R							GENMASK(14, 12)				 // Multiplexing of the I/O that defaults to MCBSP2.FSR
#define	CONFIG_FUNC_MUX_CTRL_C_CONF_MCBSP2_RSYNC_R_SHIFT					12
#define	CONFIG_FUNC_MUX_CTRL_C_CONF_MCBSP2_DOUT_R							GENMASK(17, 15)				 // Multiplexing of the I/O that defaults to MCBSP2.DOUT
#define	CONFIG_FUNC_MUX_CTRL_C_CONF_MCBSP2_DOUT_R_SHIFT						15
#define	CONFIG_FUNC_MUX_CTRL_C_CONF_RX2_R									GENMASK(20, 18)				 // Multiplexing of the I/O that defaults to UART2.RX
#define	CONFIG_FUNC_MUX_CTRL_C_CONF_RX2_R_SHIFT								18
#define	CONFIG_FUNC_MUX_CTRL_C_CONF_CTS2_R									GENMASK(23, 21)				 // Multiplexing of the I/O that defaults to UART2.CTS
#define	CONFIG_FUNC_MUX_CTRL_C_CONF_CTS2_R_SHIFT							21
#define	CONFIG_FUNC_MUX_CTRL_C_CONF_RTS2_R									GENMASK(26, 24)				 // Multiplexing of the I/O that defaults to UART2.RTS
#define	CONFIG_FUNC_MUX_CTRL_C_CONF_RTS2_R_SHIFT							24
#define	CONFIG_FUNC_MUX_CTRL_C_CONF_TX2_R									GENMASK(29, 27)				 // Multiplexing of the I/O that defaults to UART2.TX
#define	CONFIG_FUNC_MUX_CTRL_C_CONF_TX2_R_SHIFT								27

/* Functional multiplexing control D */
#define	CONFIG_FUNC_MUX_CTRL_D												MMIO32(CONFIG_BASE + 0x38)
#define	CONFIG_FUNC_MUX_CTRL_D_CONF_NFCS2_R									GENMASK(8, 6)				 // Multiplexing of the I/O that defaults to FLASH.CS2
#define	CONFIG_FUNC_MUX_CTRL_D_CONF_NFCS2_R_SHIFT							6
#define	CONFIG_FUNC_MUX_CTRL_D_CONF_MMC_DAT3_R								GENMASK(14, 12)				 // Multiplexing of the I/O that defaults to MMC.DAT3
#define	CONFIG_FUNC_MUX_CTRL_D_CONF_MMC_DAT3_R_SHIFT						12

/* Pulldown control 0 */
#define	CONFIG_PULL_DWN_CTRL_0												MMIO32(CONFIG_BASE + 0x40)
#define	CONFIG_PULL_DWN_CTRL_0_CONF_PDEN_MCBSP1_DIN_R						BIT(16)						 // Pulldown enable of the I/O that defaults to MCBSP1.DR
#define	CONFIG_PULL_DWN_CTRL_0_CONF_PDEN_MCBSP1_DIN_R_ENABLED				0x0
#define	CONFIG_PULL_DWN_CTRL_0_CONF_PDEN_MCBSP1_DIN_R_DISABLED				0x10000
#define	CONFIG_PULL_DWN_CTRL_0_CONF_PDEN_CAM_D_5_R							BIT(21)						 // Pulldown enable of the I/O that defaults to CAM.D[5]
#define	CONFIG_PULL_DWN_CTRL_0_CONF_PDEN_CAM_D_5_R_ENABLED					0x0
#define	CONFIG_PULL_DWN_CTRL_0_CONF_PDEN_CAM_D_5_R_DISABLED					0x200000
#define	CONFIG_PULL_DWN_CTRL_0_CONF_PDEN_CAM_D_3_R							BIT(23)						 // Pulldown enable of the I/O that defaults to CAM.D[3]
#define	CONFIG_PULL_DWN_CTRL_0_CONF_PDEN_CAM_D_3_R_ENABLED					0x0
#define	CONFIG_PULL_DWN_CTRL_0_CONF_PDEN_CAM_D_3_R_DISABLED					0x800000
#define	CONFIG_PULL_DWN_CTRL_0_CONF_PDEN_CAM_D_2_R							BIT(24)						 // Pulldown enable of the I/O that defaults to CAM.D[2]
#define	CONFIG_PULL_DWN_CTRL_0_CONF_PDEN_CAM_D_2_R_ENABLED					0x0
#define	CONFIG_PULL_DWN_CTRL_0_CONF_PDEN_CAM_D_2_R_DISABLED					0x1000000
#define	CONFIG_PULL_DWN_CTRL_0_CONF_PDEN_CAM_HS_R							BIT(28)						 // Pulldown enable of the I/O that defaults to CAM.HS
#define	CONFIG_PULL_DWN_CTRL_0_CONF_PDEN_CAM_HS_R_ENABLED					0x0
#define	CONFIG_PULL_DWN_CTRL_0_CONF_PDEN_CAM_HS_R_DISABLED					0x10000000

/* Pulldown control 1 */
#define	CONFIG_PULL_DWN_CTRL_1												MMIO32(CONFIG_BASE + 0x44)
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_GPIO_15_R							BIT(0)						 // Pulldown enable of the I/O that defaults to GPIO15
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_GPIO_15_R_ENABLED					0x0
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_GPIO_15_R_DISABLED					0x1
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_GPIO_14_R							BIT(1)						 // Pulldown enable of the I/O that defaults to GPIO14
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_GPIO_14_R_ENABLED					0x0
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_GPIO_14_R_DISABLED					0x2
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_GPIO_13_R							BIT(2)						 // Pulldown enable of the I/O that defaults to GPIO13
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_GPIO_13_R_ENABLED					0x0
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_GPIO_13_R_DISABLED					0x4
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_GPIO_12_R							BIT(3)						 // Pulldown enable of the I/O that defaults to GPIO12
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_GPIO_12_R_ENABLED					0x0
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_GPIO_12_R_DISABLED					0x8
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_GPIO_11_R							BIT(4)						 // Pulldown enable of the I/O that defaults to GPIO11
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_GPIO_11_R_ENABLED					0x0
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_GPIO_11_R_DISABLED					0x10
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_GPIO_7_R							BIT(5)						 // Pulldown enable of the I/O that defaults to GPIO7
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_GPIO_7_R_ENABLED					0x0
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_GPIO_7_R_DISABLED					0x20
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_GPIO_6_R							BIT(6)						 // Pulldown enable of the I/O that defaults to GPIO6
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_GPIO_6_R_ENABLED					0x0
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_GPIO_6_R_DISABLED					0x40
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_GPIO_4_R							BIT(7)						 // Pulldown enable of the I/O that defaults to GPIO4
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_GPIO_4_R_ENABLED					0x0
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_GPIO_4_R_DISABLED					0x80
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_GPIO_3_R							BIT(8)						 // Pulldown enable of the I/O that defaults to GPIO3
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_GPIO_3_R_ENABLED					0x0
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_GPIO_3_R_DISABLED					0x100
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_GPIO_2_R							BIT(9)						 // Pulldown enable of the I/O that defaults to GPIO2
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_GPIO_2_R_ENABLED					0x0
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_GPIO_2_R_DISABLED					0x200
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_GPIO_1_R							BIT(10)						 // Pulldown enable of the I/O that defaults to GPIO1
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_GPIO_1_R_ENABLED					0x0
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_GPIO_1_R_DISABLED					0x400
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_GPIO_0_R							BIT(11)						 // Pulldown enable of the I/O that defaults to GPIO0
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_GPIO_0_R_ENABLED					0x0
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_GPIO_0_R_DISABLED					0x800
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_ARMIO_5_R							BIT(12)						 // Pulldown enable of the I/O that defaults to MPUIO5
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_ARMIO_5_R_ENABLED					0x0
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_ARMIO_5_R_DISABLED					0x1000
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_ARMIO_4_R							BIT(13)						 // Pulldown enable of the I/O that defaults to MPUIO4
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_ARMIO_4_R_ENABLED					0x0
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_ARMIO_4_R_DISABLED					0x2000
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_ARMIO_2_R							BIT(14)						 // Pulldown enable of the I/O that defaults to MPUIO2
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_ARMIO_2_R_ENABLED					0x0
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_ARMIO_2_R_DISABLED					0x4000
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_WIRE_SDI_R							BIT(18)						 // Pulldown enable of the I/O that defaults to UWIRE.SDI
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_WIRE_SDI_R_ENABLED					0x0
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_WIRE_SDI_R_DISABLED				0x40000
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_NEMU0_R							BIT(25)						 // Pullup enable of the I/O that defaults to EMU0
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_NEMU0_R_ENABLED					0x0
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_NEMU0_R_DISABLED					0x2000000
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_NEMU1_R							BIT(26)						 // Pullup enable of the I/O that defaults to EMU1
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_NEMU1_R_ENABLED					0x0
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_NEMU1_R_DISABLED					0x4000000
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_ARM_BOOT_R							BIT(27)						 // Pulldown enable of the I/O that defaults to MPU_BOOT
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_ARM_BOOT_R_ENABLED					0x0
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_ARM_BOOT_R_DISABLED				0x8000000
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_MCBSP3_CLK_R						BIT(29)						 // Pulldown enable of the I/O that defaults to MCBSP3.CLKX
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_MCBSP3_CLK_R_ENABLED				0x0
#define	CONFIG_PULL_DWN_CTRL_1_CONF_PDEN_MCBSP3_CLK_R_DISABLED				0x20000000

/* Pulldown control 2 */
#define	CONFIG_PULL_DWN_CTRL_2												MMIO32(CONFIG_BASE + 0x48)
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_R_R								BIT(1)						 // Pulldown enable of the I/O that defaults to UART1.CTS
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_R_R_ENABLED						0x0
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_R_R_DISABLED						0x2
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_RX1_R								BIT(2)						 // Pulldown enable of the I/O that defaults to UART1.RX
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_RX1_R_ENABLED						0x0
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_RX1_R_DISABLED						0x4
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_UARTS_CLKREQ_R						BIT(5)						 // Pulldown enable of the I/O that defaults to UART3.CLKREQ
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_UARTS_CLKREQ_R_ENABLED				0x0
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_UARTS_CLKREQ_R_DISABLED			0x20
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_UARTS_CLKIO_R						BIT(6)						 // Reserved; must be written as 0 (SPRU671 Table 97)
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MCSI1_SYNC_R						BIT(7)						 // Pulldown enable of the I/O that defaults to MCSI1.SYNC
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MCSI1_SYNC_R_ENABLED				0x0
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MCSI1_SYNC_R_DISABLED				0x80
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MCSI1_BCLK_R						BIT(8)						 // Pulldown enable of the I/O that defaults to MCSI1.CLK
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MCSI1_BCLK_R_ENABLED				0x0
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MCSI1_BCLK_R_DISABLED				0x100
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MCSI1_DIN_R						BIT(9)						 // Pulldown enable of the I/O that defaults to MCSI1.DIN
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MCSI1_DIN_R_ENABLED				0x0
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MCSI1_DIN_R_DISABLED				0x200
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MMC_DAT2_R							BIT(12)						 // Pulldown enable of the I/O that defaults to MMC.DAT2
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MMC_DAT2_R_ENABLED					0x0
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MMC_DAT2_R_DISABLED				0x1000
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MMC_DAT1_R							BIT(14)						 // Pullup enable of the I/O that defaults to MMC.DAT1
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MMC_DAT1_R_ENABLED					0x0
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MMC_DAT1_R_DISABLED				0x4000
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MMC_CMD_R							BIT(15)						 // Pullup enable of the I/O that defaults to MMC.CMD_SPI.DO
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MMC_CMD_R_ENABLED					0x0
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MMC_CMD_R_DISABLED					0x8000
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MMC_DAT0_R							BIT(16)						 // Pullup enable of the I/O that defaults to MMC.DAT0
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MMC_DAT0_R_ENABLED					0x0
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MMC_DAT0_R_DISABLED				0x10000
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MCSI2_CLK_R						BIT(17)						 // Pulldown enable of the I/O that defaults to MCSI2.CLK
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MCSI2_CLK_R_ENABLED				0x0
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MCSI2_CLK_R_DISABLED				0x20000
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MCSI2_DIN_R						BIT(18)						 // Pulldown enable of the I/O that defaults to MCSI2.DIN
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MCSI2_DIN_R_ENABLED				0x0
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MCSI2_DIN_R_DISABLED				0x40000
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MCSI2_SYNC_R						BIT(20)						 // Pulldown enable of the I/O that defaults to MCSI2.SYNC
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MCSI2_SYNC_R_ENABLED				0x0
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MCSI2_SYNC_R_DISABLED				0x100000
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_COM_MCLK_REQ_R						BIT(22)						 // Pulldown enable of the I/O that defaults to UART2.CLKREQ
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_COM_MCLK_REQ_R_ENABLED				0x0
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_COM_MCLK_REQ_R_DISABLED			0x400000
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_GPIO_9_R							BIT(23)						 // Pulldown enable of the I/O that defaults to GPIO.9
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_GPIO_9_R_ENABLED					0x0
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_GPIO_9_R_DISABLED					0x800000
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_GPIO_8_R							BIT(24)						 // Pulldown enable of the I/O that defaults to GPIO.8
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_GPIO_8_R_ENABLED					0x0
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_GPIO_8_R_DISABLED					0x1000000
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_ARMIO_3_R							BIT(25)						 // Pulldown enable of the I/O that defaults to MPUIO3
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_ARMIO_3_R_ENABLED					0x0
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_ARMIO_3_R_DISABLED					0x2000000
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MCBSP2_DIN_R						BIT(26)						 // Pulldown enable of the I/O that defaults to MCBSP2.DR
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MCBSP2_DIN_R_ENABLED				0x0
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MCBSP2_DIN_R_DISABLED				0x4000000
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MCBSP2_XSYNC_R						BIT(27)						 // Pulldown enable of the I/O that defaults to MCBSP2.FSX
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MCBSP2_XSYNC_R_ENABLED				0x0
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MCBSP2_XSYNC_R_DISABLED			0x8000000
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MCBSP2_CLKR_R						BIT(28)						 // Pulldown enable of the I/O that defaults to MCBSP2.CLKR
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MCBSP2_CLKR_R_ENABLED				0x0
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MCBSP2_CLKR_R_DISABLED				0x10000000
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MCBSP2_CLKX_R						BIT(29)						 // Pulldown enable of the I/O that defaults to MCBSP2.CLKX
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MCBSP2_CLKX_R_ENABLED				0x0
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MCBSP2_CLKX_R_DISABLED				0x20000000
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MCBSP2_RSYNC_R						BIT(30)						 // Pulldown enable of the I/O that defaults to MCBSP2.FSR
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MCBSP2_RSYNC_R_ENABLED				0x0
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MCBSP2_RSYNC_R_DISABLED			0x40000000
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MCBSP2_DOUT_R						BIT(31)						 // Pulldown enable of the I/O that defaults to MCBSP2.DX
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MCBSP2_DOUT_R_ENABLED				0x0
#define	CONFIG_PULL_DWN_CTRL_2_CONF_PDEN_MCBSP2_DOUT_R_DISABLED				0x80000000

/* Pulldown control 3 */
#define	CONFIG_PULL_DWN_CTRL_3												MMIO32(CONFIG_BASE + 0x4C)
#define	CONFIG_PULL_DWN_CTRL_3_CONF_PDEN_RX2_R								BIT(0)						 // Pulldown enable of the I/O that defaults to UART2.RX
#define	CONFIG_PULL_DWN_CTRL_3_CONF_PDEN_RX2_R_ENABLED						0x0
#define	CONFIG_PULL_DWN_CTRL_3_CONF_PDEN_RX2_R_DISABLED						0x1
#define	CONFIG_PULL_DWN_CTRL_3_CONF_PDEN_CTS2_R								BIT(1)						 // Pulldown enable of the I/O that defaults to UART2.CTS
#define	CONFIG_PULL_DWN_CTRL_3_CONF_PDEN_CTS2_R_ENABLED						0x0
#define	CONFIG_PULL_DWN_CTRL_3_CONF_PDEN_CTS2_R_DISABLED					0x2
#define	CONFIG_PULL_DWN_CTRL_3_CONF_PDEN_MMC_DAT3_R							BIT(8)						 // Pullup enable of the I/O that defaults to MMC.DAT3
#define	CONFIG_PULL_DWN_CTRL_3_CONF_PDEN_MMC_DAT3_R_ENABLED					0x0
#define	CONFIG_PULL_DWN_CTRL_3_CONF_PDEN_MMC_DAT3_R_DISABLED				0x100
#define	CONFIG_PULL_DWN_CTRL_3_CONF_PDEN_CONF_R								BIT(9)						 // Pulldown enable of the I/O that defaults to CONF
#define	CONFIG_PULL_DWN_CTRL_3_CONF_PDEN_CONF_R_ENABLED						0x0
#define	CONFIG_PULL_DWN_CTRL_3_CONF_PDEN_CONF_R_DISABLED					0x200
#define	CONFIG_PULL_DWN_CTRL_3_CONF_PDEN_TDI_R								BIT(10)						 // Pulldown enable of the I/O that defaults to TDI
#define	CONFIG_PULL_DWN_CTRL_3_CONF_PDEN_TDI_R_ENABLED						0x0
#define	CONFIG_PULL_DWN_CTRL_3_CONF_PDEN_TDI_R_DISABLED						0x400
#define	CONFIG_PULL_DWN_CTRL_3_CONF_PDEN_TMS_R								BIT(11)						 // Pulldown enable of the I/O that defaults to TMS
#define	CONFIG_PULL_DWN_CTRL_3_CONF_PDEN_TMS_R_ENABLED						0x0
#define	CONFIG_PULL_DWN_CTRL_3_CONF_PDEN_TMS_R_DISABLED						0x800
#define	CONFIG_PULL_DWN_CTRL_3_CONF_PDEN_TCK_R								BIT(12)						 // Pulldown enable of the I/O that defaults to TCK
#define	CONFIG_PULL_DWN_CTRL_3_CONF_PDEN_TCK_R_ENABLED						0x0
#define	CONFIG_PULL_DWN_CTRL_3_CONF_PDEN_TCK_R_DISABLED						0x1000
#define	CONFIG_PULL_DWN_CTRL_3_CONF_PDEN_NTRST_R							BIT(13)						 // Pulldown enable of the I/O that defaults to TRST
#define	CONFIG_PULL_DWN_CTRL_3_CONF_PDEN_NTRST_R_ENABLED					0x0
#define	CONFIG_PULL_DWN_CTRL_3_CONF_PDEN_NTRST_R_DISABLED					0x2000

/* Gate and inhibit control 0 */
#define	CONFIG_GATE_INH_CTRL_0												MMIO32(CONFIG_BASE + 0x50)
#define	CONFIG_GATE_INH_CTRL_0_CONF_SOFTWARE_GATE_ENA_R						BIT(0)						 // Software controls the gating and inhibiting instead of the device pins
#define	CONFIG_GATE_INH_CTRL_0_CONF_SOFTWARE_BVLZ_R							BIT(1)						 // Software BFAIL/EXT_FIQ gating and inhibiting
#define	CONFIG_GATE_INH_CTRL_0_CONF_SOFTWARE_PWR_R							BIT(2)						 // Software COM_PWR gating and inhibiting
#define	CONFIG_GATE_INH_CTRL_0_CONF_HIGH_IMP3								BIT(3)						 // High impedance on MCSI1.DOUT
#define	CONFIG_GATE_INH_CTRL_0_CONF_HIGH_IMP3_NORMAL						0x0
#define	CONFIG_GATE_INH_CTRL_0_CONF_HIGH_IMP3_HI_Z							0x8

/* Voltage control 0 */
#define	CONFIG_VOLTAGE_CTRL_0												MMIO32(CONFIG_BASE + 0x60)
#define	CONFIG_VOLTAGE_CTRL_0_CONF_VOLTAGE_FLASH_R							BIT(0)						 // Flash interface drive strength
#define	CONFIG_VOLTAGE_CTRL_0_CONF_VOLTAGE_FLASH_R_V1_80					0x0
#define	CONFIG_VOLTAGE_CTRL_0_CONF_VOLTAGE_FLASH_R_V2_75					0x1
#define	CONFIG_VOLTAGE_CTRL_0_CONF_VOLTAGE_SDRAM_R							BIT(1)						 // SDRAM interface drive strength
#define	CONFIG_VOLTAGE_CTRL_0_CONF_VOLTAGE_SDRAM_R_V1_80					0x0
#define	CONFIG_VOLTAGE_CTRL_0_CONF_VOLTAGE_SDRAM_R_V2_75					0x2
#define	CONFIG_VOLTAGE_CTRL_0_CONF_VOLTAGE_COMIF_R							BIT(2)						 // Communication processor interface drive strength
#define	CONFIG_VOLTAGE_CTRL_0_CONF_VOLTAGE_COMIF_R_V1_80					0x0
#define	CONFIG_VOLTAGE_CTRL_0_CONF_VOLTAGE_COMIF_R_V2_75					0x4

/* Test debug control 0 */
#define	CONFIG_TEST_DBG_CTRL_0												MMIO32(CONFIG_BASE + 0x70)

/* Module configuration control 0 */
#define	CONFIG_MOD_CONF_CTRL_0												MMIO32(CONFIG_BASE + 0x80)
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_USB_HOST_HMC_MODE_R					GENMASK(6, 1)				 // USB_HHC port multiplexing control (SPRU677)
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_USB_HOST_HMC_MODE_R_SHIFT			1
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_USB_HOST_HMC_TLL_ATTACH_R			BIT(7)						 // TLL USB attach control
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_USB_HOST_HMC_TLL_ATTACH_R_DETACHED	0x0
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_USB_HOST_HMC_TLL_ATTACH_R_ATTACHED	0x80
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_USB_HOST_HMC_TLL_SPEED_R			BIT(8)						 // TLL USB speed control
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_USB_HOST_HMC_TLL_SPEED_R_LOW_SPEED	0x0
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_USB_HOST_HMC_TLL_SPEED_R_FULL_SPEED	0x100
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_USB_HOST_HHC_UHOST_EN_R				BIT(9)						 // Enable the USB_HHC functional 48-MHz and 12-MHz clocks
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_USB_HOST_UART_SELECT_R				BIT(11)						 // UART1.TX, UART1.RX and UART1.CTS source
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_USB_HOST_UART_SELECT_R_STANDARD		0x0
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_USB_HOST_UART_SELECT_R_USB_HMC		0x800
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_COM_MCLK_12_48_SEL_R				BIT(12)						 // MCLK frequency when UART2.CLKREQ is low
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_COM_MCLK_12_48_SEL_R_CLK_12MHZ		0x0
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_COM_MCLK_12_48_SEL_R_CLK_48MHZ		0x1000
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_SDRAM_EMRS_BA1_CTRL					BIT(13)						 // Force SDRAM.BA[1] high
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_I2C_SELECT_R						BIT(16)						 // I2C module mode
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_I2C_SELECT_R_STANDARD				0x0
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_I2C_SELECT_R_COMPATIBILITY			0x10000
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_USB_W2FC_VBUS_MODE_R				BIT(17)						 // USB.VBUS detection method
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_USB_W2FC_VBUS_MODE_R_GPIO0			0x0
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_USB_W2FC_VBUS_MODE_R_VBUS_CELL		0x20000
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_MCBSP1_AUXON						BIT(18)						 // Gate the McBSP1 functional clock
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_MCBSP1_AUXON_ACTIVE					0x0
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_MCBSP1_AUXON_GATED					0x40000
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_MCBSP2_AUXON						BIT(19)						 // Gate the McBSP2 functional clock
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_MCBSP2_AUXON_ACTIVE					0x0
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_MCBSP2_AUXON_GATED					0x80000
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_MCBSP3_AUXON						BIT(20)						 // Gate the McBSP3 functional clock
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_MCBSP3_AUXON_ACTIVE					0x0
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_MCBSP3_AUXON_GATED					0x100000
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_MSMMC_VSS_HIZ_OVERRIDE				BIT(21)						 // Disable the forced Hi-Z on MMC.DAT2; required to use the pin
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_DPRAM_ENABLE_R						BIT(22)						 // DPRAM interface on the flash interface
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_DPRAM_ENABLE_R_NORMAL				0x0
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_DPRAM_ENABLE_R_CS2_DELAYED			0x400000
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_MMC_SD_CLK_REQ_R					BIT(23)						 // Request the MMC/SD functional 48-MHz clock
#define	CONFIG_MOD_CONF_CTRL_0_MOD_32KOSC_SW_R								GENMASK(27, 24)				 // 32-kHz oscillator configuration
#define	CONFIG_MOD_CONF_CTRL_0_MOD_32KOSC_SW_R_SHIFT						24
#define	CONFIG_MOD_CONF_CTRL_0_MOD_32KOSC_SW_R_LOWEST_POWER					0x8000000
#define	CONFIG_MOD_CONF_CTRL_0_MOD_32KOSC_SW_R_FAST_STARTUP					0xB000000
#define	CONFIG_MOD_CONF_CTRL_0_MOD_MCBSP3_MODE_R							BIT(28)						 // McBSP3 frame synchronization wrap-around
#define	CONFIG_MOD_CONF_CTRL_0_MOD_MCBSP3_MODE_R_EXTERNAL					0x0
#define	CONFIG_MOD_CONF_CTRL_0_MOD_MCBSP3_MODE_R_DISABLED					0x10000000
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_UART1_CLK_MODE_R					BIT(29)						 // UART1 clock source
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_UART1_CLK_MODE_R_CLK_12MHZ			0x0
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_UART1_CLK_MODE_R_CLK_48MHZ			0x20000000
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_UART2_CLK_MODE_R					BIT(30)						 // UART2 clock source
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_UART2_CLK_MODE_R_CLK_32KHZ_12MHZ	0x0
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_UART2_CLK_MODE_R_CLK_48MHZ			0x40000000
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_UART3_CLK_MODE_R					BIT(31)						 // UART3 clock source
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_UART3_CLK_MODE_R_CLK_12MHZ			0x0
#define	CONFIG_MOD_CONF_CTRL_0_CONF_MOD_UART3_CLK_MODE_R_CLK_48MHZ			0x80000000


// DIE_ID
// Die identification (SPRU671 section 16.2, SPRS197 Table 3-50)
#define	DIE_ID_BASE	0xFFFE1800
/* Device die identification (LSB) */
#define	DIE_ID_LSB	MMIO32(DIE_ID_BASE + 0x00)

/* Device die identification (MSB) */
#define	DIE_ID_MSB	MMIO32(DIE_ID_BASE + 0x04)


// LCDC
// LCD controller (SPRU675 section 8, Table 10)
#define	LCDC_BASE								0xFFFEC000
/* LCD control */
#define	LCDC_LcdControl							MMIO32(LCDC_BASE + 0x00)
#define	LCDC_LcdControl_LCDEN					BIT(0)						 // LCD controller enable
#define	LCDC_LcdControl_LCDBW					BIT(1)						 // LCD monochrome
#define	LCDC_LcdControl_LCDBW_COLOR				0x0
#define	LCDC_LcdControl_LCDBW_MONOCHROME		0x2
#define	LCDC_LcdControl_DoneMask				BIT(3)						 // Done mask: 0 masks the frame done interrupt
#define	LCDC_LcdControl_LoadMask				BIT(4)						 // Load mask: 0 masks the loaded palette interrupt
#define	LCDC_LcdControl_LCDTFT					BIT(7)						 // LCD TFT
#define	LCDC_LcdControl_LCDTFT_PASSIVE			0x0
#define	LCDC_LcdControl_LCDTFT_ACTIVE			0x80
#define	LCDC_LcdControl_LCDCB0					BIT(8)						 // LCD control bit 0: maps pixel data to LCD.P[15:0] (SPRU675 Table 16)
#define	LCDC_LcdControl_M8B						BIT(9)						 // Mono 8-bit mode
#define	LCDC_LcdControl_M8B_PIXEL_4				0x0
#define	LCDC_LcdControl_M8B_PIXEL_8				0x200
#define	LCDC_LcdControl_FDD						GENMASK(19, 12)				 // FIFO DMA request delay in memory controller clocks; 0 disables
#define	LCDC_LcdControl_FDD_SHIFT				12
#define	LCDC_LcdControl_PLM						GENMASK(21, 20)				 // Palette loading mode
#define	LCDC_LcdControl_PLM_SHIFT				20
#define	LCDC_LcdControl_PLM_PALETTE_AND_DATA	0x0
#define	LCDC_LcdControl_PLM_PALETTE				0x100000
#define	LCDC_LcdControl_PLM_DATA				0x200000
#define	LCDC_LcdControl_LCDCB1					BIT(22)						 // LCD control bit 1 (SPRU675 Table 16)
#define	LCDC_LcdControl_TFT_MAP					BIT(23)						 // TFT alternate signal mapping
#define	LCDC_LcdControl_TFT_MAP_RIGHT_ALIGNED	0x0
#define	LCDC_LcdControl_TFT_MAP_RGB565			0x800000
#define	LCDC_LcdControl_STN_565					BIT(24)						 // 16 BPP (5-6-5) STN mode

/* LCD timing 0 */
#define	LCDC_LcdTiming0							MMIO32(LCDC_BASE + 0x04)
#define	LCDC_LcdTiming0_PPL						GENMASK(9, 0)				 // Pixels per line, minus one
#define	LCDC_LcdTiming0_PPL_SHIFT				0
#define	LCDC_LcdTiming0_HSW						GENMASK(15, 10)				 // Horizontal synchronization pulse width, minus one
#define	LCDC_LcdTiming0_HSW_SHIFT				10
#define	LCDC_LcdTiming0_HFP						GENMASK(23, 16)				 // Horizontal front porch, minus one
#define	LCDC_LcdTiming0_HFP_SHIFT				16
#define	LCDC_LcdTiming0_HBP						GENMASK(31, 24)				 // Horizontal back porch, minus one
#define	LCDC_LcdTiming0_HBP_SHIFT				24

/* LCD timing 1 */
#define	LCDC_LcdTiming1							MMIO32(LCDC_BASE + 0x08)
#define	LCDC_LcdTiming1_LPP						GENMASK(9, 0)				 // Lines per panel, minus one
#define	LCDC_LcdTiming1_LPP_SHIFT				0
#define	LCDC_LcdTiming1_VSW						GENMASK(15, 10)				 // Vertical synchronization pulse width, minus one
#define	LCDC_LcdTiming1_VSW_SHIFT				10
#define	LCDC_LcdTiming1_VFP						GENMASK(23, 16)				 // Vertical front porch
#define	LCDC_LcdTiming1_VFP_SHIFT				16
#define	LCDC_LcdTiming1_VBP						GENMASK(31, 24)				 // Vertical back porch
#define	LCDC_LcdTiming1_VBP_SHIFT				24

/* LCD timing 2 */
#define	LCDC_LcdTiming2							MMIO32(LCDC_BASE + 0x0C)
#define	LCDC_LcdTiming2_PCD						GENMASK(7, 0)				 // Pixel clock divider: pixel clock = LCD_CK / PCD
#define	LCDC_LcdTiming2_PCD_SHIFT				0
#define	LCDC_LcdTiming2_ACB						GENMASK(15, 8)				 // ac-bias pin frequency: line clocks per LCD.AC toggle
#define	LCDC_LcdTiming2_ACB_SHIFT				8
#define	LCDC_LcdTiming2_ACBI					GENMASK(19, 16)				 // ac-bias line transitions per interrupt; 0 disables
#define	LCDC_LcdTiming2_ACBI_SHIFT				16
#define	LCDC_LcdTiming2_IVS						BIT(20)						 // Invert VSYNC: LCD.VS active low
#define	LCDC_LcdTiming2_IHS						BIT(21)						 // Invert HSYNC: LCD.HS active low
#define	LCDC_LcdTiming2_IPC						BIT(22)						 // Invert pixel clock: data driven on the falling edge of LCD.PCLK
#define	LCDC_LcdTiming2_IEO						BIT(23)						 // Invert output enable: LCD.AC active low in active mode
#define	LCDC_LcdTiming2_PHSVS_RISE_FALL			BIT(24)						 // HSYNC/VSYNC edge when PHSVS_ON_OFF = 1
#define	LCDC_LcdTiming2_PHSVS_RISE_FALL_FALLING	0x0
#define	LCDC_LcdTiming2_PHSVS_RISE_FALL_RISING	0x1000000
#define	LCDC_LcdTiming2_PHSVS_ON_OFF			BIT(25)						 // HSYNC/VSYNC pixel clock edge control (TFT mode only)
#define	LCDC_LcdTiming2_PHSVS_ON_OFF_OPPOSITE	0x0
#define	LCDC_LcdTiming2_PHSVS_ON_OFF_SELECTED	0x2000000

/* LCD status */
#define	LCDC_LcdStatus							MMIO32(LCDC_BASE + 0x10)
#define	LCDC_LcdStatus_Done						BIT(0)						 // Frame done: LCD disabled and the active frame has completed
#define	LCDC_LcdStatus_Sync						BIT(2)						 // Frame synchronization lost; cleared by LCDEN = 0
#define	LCDC_LcdStatus_ABC						BIT(3)						 // ac-bias count reached zero; cleared by software
#define	LCDC_LcdStatus_FUF						BIT(5)						 // FIFO underflow; cleared by LCDEN = 0
#define	LCDC_LcdStatus_PL						BIT(6)						 // Palette loaded

/* LCD subpanel display */
#define	LCDC_LcdSubpanel						MMIO32(LCDC_BASE + 0x14)
#define	LCDC_LcdSubpanel_DPD					GENMASK(15, 0)				 // Default pixel data for lines outside the subpanel
#define	LCDC_LcdSubpanel_DPD_SHIFT				0
#define	LCDC_LcdSubpanel_LPPT					GENMASK(25, 16)				 // Line per panel threshold, minus one
#define	LCDC_LcdSubpanel_LPPT_SHIFT				16
#define	LCDC_LcdSubpanel_HOLS					BIT(29)						 // Position of the subpanel compared to LPPT
#define	LCDC_LcdSubpanel_SPEN					BIT(31)						 // Subpanel enable


// LB
// Local bus control (SPRU677 section 7)
#define	LB_BASE									0xFFFEC100
/* LB MPU time-out */
#define	LB_MPU_TIMEOUT							MMIO32(LB_BASE + 0x00)
#define	LB_MPU_TIMEOUT_TIMEOUT					GENMASK(7, 0)			 // Local bus clocks to wait for an MPU, DSP or DMA local bus cycle before a local bus abort
#define	LB_MPU_TIMEOUT_TIMEOUT_SHIFT			0

/* LB hold timer */
#define	LB_HOLD_TIMER							MMIO32(LB_BASE + 0x04)
#define	LB_HOLD_TIMER_HOLD_TIMER				GENMASK(7, 0)			 // Local bus hold timer value
#define	LB_HOLD_TIMER_HOLD_TIMER_SHIFT			0
#define	LB_HOLD_TIMER_HOLD_TIMER_EN				BIT(8)					 // Local bus hold timer enable
#define	LB_HOLD_TIMER_BREQ_TIMER_EN				BIT(9)					 // Local bus request timer enable

/* LB priority */
#define	LB_PRIORITY_REG							MMIO32(LB_BASE + 0x08)

/* LB clock divider */
#define	LB_CLOCK_DIV							MMIO32(LB_BASE + 0x0C)
#define	LB_CLOCK_DIV_LB_CLK_DIV					GENMASK(2, 0)			 // Local bus clock divisor of the traffic controller clock; the local bus clock must not exceed 50 MHz
#define	LB_CLOCK_DIV_LB_CLK_DIV_SHIFT			0
#define	LB_CLOCK_DIV_LB_CLK_DIV_DIV2			0x2
#define	LB_CLOCK_DIV_LB_CLK_DIV_DIV4			0x4
#define	LB_CLOCK_DIV_LB_CLK_DIV_DIV6			0x6
#define	LB_CLOCK_DIV_LB_IRQ_IN_MASK				GENMASK(6, 3)			 // Local bus interrupt input mask: 1 disables an input
#define	LB_CLOCK_DIV_LB_IRQ_IN_MASK_SHIFT		3
#define	LB_CLOCK_DIV_LB_ABORT_MASK				BIT(7)					 // Local bus abort interrupt mask
#define	LB_CLOCK_DIV_LB_ABORT_MASK_ENABLED		0x0
#define	LB_CLOCK_DIV_LB_ABORT_MASK_DISABLED		0x80

/* LB abort address: local bus address of the last aborted local bus cycle */
#define	LB_ABORT_ADD							MMIO32(LB_BASE + 0x10)

/* LB abort data: data for the aborted local bus access attempt */
#define	LB_ABORT_DATA							MMIO32(LB_BASE + 0x14)

/* LB abort status */
#define	LB_ABORT_STATUS							MMIO32(LB_BASE + 0x18)
#define	LB_ABORT_STATUS_LB_MPU					BIT(0)					 // MPU sourced aborted local bus access
#define	LB_ABORT_STATUS_LB_DSP					BIT(1)					 // DSP sourced aborted local bus access
#define	LB_ABORT_STATUS_LB_DMA					BIT(2)					 // DMA sourced aborted local bus access
#define	LB_ABORT_STATUS_LB_RD					BIT(3)					 // Cycle type from aborted local bus access
#define	LB_ABORT_STATUS_LB_RD_WRITE				0x0
#define	LB_ABORT_STATUS_LB_RD_READ				0x8
#define	LB_ABORT_STATUS_LB_BE					GENMASK(7, 4)			 // Active-low byte enables from aborted local bus access
#define	LB_ABORT_STATUS_LB_BE_SHIFT				4

/* LB IRQ output */
#define	LB_IRQ_OUTPUT							MMIO32(LB_BASE + 0x1C)

/* LB IRQ input */
#define	LB_IRQ_INPUT							MMIO32(LB_BASE + 0x20)
#define	LB_IRQ_INPUT_IRQ_IN_STAT				GENMASK(3, 0)			 // Reserved for future expansion
#define	LB_IRQ_INPUT_IRQ_IN_STAT_SHIFT			0
#define	LB_IRQ_INPUT_ABORT_STAT					BIT(4)					 // Local bus abort status; reading sets it to 1
#define	LB_IRQ_INPUT_ABORT_STAT_OCCURRED		0x0
#define	LB_IRQ_INPUT_ABORT_STAT_NOT_OCCURRED	0x10


// LB_MMU
// Local bus MMU (SPRU677 section 8)
#define	LB_MMU_BASE								0xFFFEC200
/* LB MMU walking status */
#define	LB_MMU_WALKING_ST_REG					MMIO32(LB_MMU_BASE + 0x04)
#define	LB_MMU_WALKING_ST_REG_Wtl_working		BIT(1)						 // Walking table active

/* LB MMU control */
#define	LB_MMU_CNTL_REG							MMIO32(LB_MMU_BASE + 0x08)
#define	LB_MMU_CNTL_REG_Reset_sw				BIT(0)						 // 0 holds the local bus MMU in reset
#define	LB_MMU_CNTL_REG_MMU_en					BIT(1)						 // Local bus MMU enable
#define	LB_MMU_CNTL_REG_Wtl_en					BIT(2)						 // Walking table logic enable
#define	LB_MMU_CNTL_REG_Burst_16_mngt_en		BIT(5)						 // 16-bit burst access management enable

/* LB MMU fault address high: bits 31-16 of the faulting local bus address */
#define	LB_MMU_FAULT_AD_H_REG					MMIO32(LB_MMU_BASE + 0x0C)

/* LB MMU fault address low: bits 15-0 of the faulting local bus address */
#define	LB_MMU_FAULT_AD_L_REG					MMIO32(LB_MMU_BASE + 0x10)

/* LB MMU fault status */
#define	LB_MMU_FAULT_ST_REG						MMIO32(LB_MMU_BASE + 0x14)
#define	LB_MMU_FAULT_ST_REG_Trans_fault			BIT(0)						 // Translation fault (invalid descriptor)
#define	LB_MMU_FAULT_ST_REG_Tlb_miss			BIT(1)						 // TLB miss (walking table disabled)
#define	LB_MMU_FAULT_ST_REG_Perm_fault			BIT(2)						 // Permission fault

/* LB MMU interrupt acknowledge */
#define	LB_MMU_IT_ACK_REG						MMIO32(LB_MMU_BASE + 0x18)
#define	LB_MMU_IT_ACK_REG_It_ack				BIT(0)						 // Write 1 to acknowledge the interrupt

/* LB MMU TTB high: bits 31-16 of the translation table base physical address */
#define	LB_MMU_TTB_H_REG						MMIO32(LB_MMU_BASE + 0x1C)

/* LB MMU TTB low: bits 15-0 of the translation table base physical address; bits 9-0 must be 0 */
#define	LB_MMU_TTB_L_REG						MMIO32(LB_MMU_BASE + 0x20)

/* LB MMU lock counter */
#define	LB_MMU_LOCK_REG							MMIO32(LB_MMU_BASE + 0x24)
#define	LB_MMU_LOCK_REG_Current_victim			GENMASK(9, 4)				 // TLB entry pointed to by the walking table logic: Base_value to 31
#define	LB_MMU_LOCK_REG_Current_victim_SHIFT	4
#define	LB_MMU_LOCK_REG_Base_value				GENMASK(15, 10)				 // Locked entries base value
#define	LB_MMU_LOCK_REG_Base_value_SHIFT		10

/* LB MMU TLB load/read */
#define	LB_MMU_LD_TLB_REG						MMIO32(LB_MMU_BASE + 0x28)
#define	LB_MMU_LD_TLB_REG_Ld_tlb_item			BIT(0)						 // Write the TLB entry pointed to by the lock counter
#define	LB_MMU_LD_TLB_REG_Rd_tlb_item			BIT(1)						 // Read the TLB entry pointed to by the lock counter

/* LB MMU CAM high */
#define	LB_MMU_CAM_H_REG						MMIO32(LB_MMU_BASE + 0x2C)
#define	LB_MMU_CAM_H_REG_VA_tag_l1_H			GENMASK(5, 0)				 // Level 1 table index: local bus virtual address bits 27-22
#define	LB_MMU_CAM_H_REG_VA_tag_l1_H_SHIFT		0

/* LB MMU CAM low */
#define	LB_MMU_CAM_L_REG						MMIO32(LB_MMU_BASE + 0x30)
#define	LB_MMU_CAM_L_REG_SLST					GENMASK(1, 0)				 // Page size
#define	LB_MMU_CAM_L_REG_SLST_SHIFT				0
#define	LB_MMU_CAM_L_REG_SLST_SECTION			0x0
#define	LB_MMU_CAM_L_REG_SLST_LARGE_PAGE		0x1
#define	LB_MMU_CAM_L_REG_SLST_SMALL_PAGE		0x2
#define	LB_MMU_CAM_L_REG_SLST_TINY_PAGE			0x3
#define	LB_MMU_CAM_L_REG_V						BIT(2)						 // Valid
#define	LB_MMU_CAM_L_REG_P						BIT(3)						 // Preserved: the entry survives a global flush
#define	LB_MMU_CAM_L_REG_VA_tag_l2				GENMASK(13, 4)				 // Level 2 table index: virtual address bits 19-10, 19-12 or 19-16 by page size
#define	LB_MMU_CAM_L_REG_VA_tag_l2_SHIFT		4
#define	LB_MMU_CAM_L_REG_VA_tag_l1_L			GENMASK(15, 14)				 // Level 1 table index: local bus virtual address bits 21-20
#define	LB_MMU_CAM_L_REG_VA_tag_l1_L_SHIFT		14

/* LB MMU RAM high: bits 31-16 of the physical address of the entry */
#define	LB_MMU_RAM_H_REG						MMIO32(LB_MMU_BASE + 0x34)

/* LB MMU RAM low */
#define	LB_MMU_RAM_L_REG						MMIO32(LB_MMU_BASE + 0x38)
#define	LB_MMU_RAM_L_REG_AP						GENMASK(9, 8)				 // Access permission
#define	LB_MMU_RAM_L_REG_AP_SHIFT				8
#define	LB_MMU_RAM_L_REG_AP_NO_ACCESS			0x0
#define	LB_MMU_RAM_L_REG_AP_READ_ONLY			0x200
#define	LB_MMU_RAM_L_REG_AP_FULL_ACCESS			0x300
#define	LB_MMU_RAM_L_REG_Ram_LSB				GENMASK(15, 10)				 // Bits 15-10 of the physical address of the entry
#define	LB_MMU_RAM_L_REG_Ram_LSB_SHIFT			10

/* LB MMU global flush */
#define	LB_MMU_GFLUSH_REG						MMIO32(LB_MMU_BASE + 0x3C)
#define	LB_MMU_GFLUSH_REG_Global_flush			BIT(0)						 // Write 1 to flush all non-protected TLB entries

/* LB MMU flush entry */
#define	LB_MMU_FLUSH_ENTRY_REG					MMIO32(LB_MMU_BASE + 0x40)
#define	LB_MMU_FLUSH_ENTRY_REG_flush_entry		BIT(0)						 // Write 1 to flush the entry addressed by CAM_H_REG and CAM_L_REG, even if protected

/* LB MMU CAM read high */
#define	LB_MMU_READ_CAM_H_REG					MMIO32(LB_MMU_BASE + 0x44)
#define	LB_MMU_READ_CAM_H_REG_VA_tag_l1_H		GENMASK(5, 0)				 // Level 1 table index: local bus virtual address bits 27-22
#define	LB_MMU_READ_CAM_H_REG_VA_tag_l1_H_SHIFT	0

/* LB MMU CAM read low */
#define	LB_MMU_READ_CAM_L_REG					MMIO32(LB_MMU_BASE + 0x48)
#define	LB_MMU_READ_CAM_L_REG_SLST				GENMASK(1, 0)				 // Page size
#define	LB_MMU_READ_CAM_L_REG_SLST_SHIFT		0
#define	LB_MMU_READ_CAM_L_REG_SLST_SECTION		0x0
#define	LB_MMU_READ_CAM_L_REG_SLST_LARGE_PAGE	0x1
#define	LB_MMU_READ_CAM_L_REG_SLST_SMALL_PAGE	0x2
#define	LB_MMU_READ_CAM_L_REG_SLST_TINY_PAGE	0x3
#define	LB_MMU_READ_CAM_L_REG_V					BIT(2)						 // Valid
#define	LB_MMU_READ_CAM_L_REG_P					BIT(3)						 // Preserved
#define	LB_MMU_READ_CAM_L_REG_VA_tag_l2			GENMASK(13, 4)				 // Level 2 table index
#define	LB_MMU_READ_CAM_L_REG_VA_tag_l2_SHIFT	4
#define	LB_MMU_READ_CAM_L_REG_VA_tag_l1_L		GENMASK(15, 14)				 // Level 1 table index: local bus virtual address bits 21-20
#define	LB_MMU_READ_CAM_L_REG_VA_tag_l1_L_SHIFT	14

/* LB MMU RAM read high: bits 31-16 of the physical address of the entry */
#define	LB_MMU_READ_RAM_H_REG					MMIO32(LB_MMU_BASE + 0x4C)

/* LB MMU RAM read low */
#define	LB_MMU_READ_RAM_L_REG					MMIO32(LB_MMU_BASE + 0x50)
#define	LB_MMU_READ_RAM_L_REG_AP				GENMASK(9, 8)				 // Access permission
#define	LB_MMU_READ_RAM_L_REG_AP_SHIFT			8
#define	LB_MMU_READ_RAM_L_REG_AP_NO_ACCESS		0x0
#define	LB_MMU_READ_RAM_L_REG_AP_READ_ONLY		0x200
#define	LB_MMU_READ_RAM_L_REG_AP_FULL_ACCESS	0x300
#define	LB_MMU_READ_RAM_L_REG_Ram_LSB			GENMASK(15, 10)				 // Bits 15-10 of the physical address of the entry
#define	LB_MMU_READ_RAM_L_REG_Ram_LSB_SHIFT		10


// TIMER1
// MPU 32-bit OS/general-purpose timer (SPRU682A section 1)
#define	TIMER1_BASE						0xFFFEC500
#define	TIMER1							0xFFFEC500

#define	TIMER2_BASE						0xFFFEC600
#define	TIMER2							0xFFFEC600

#define	TIMER3_BASE						0xFFFEC700
#define	TIMER3							0xFFFEC700

/* Control timer */
#define	TIMER_CNTL_TIMER(base)			MMIO32((base) + 0x00)
#define	TIMER_CNTL_TIMER_ST				BIT(0)					 // Start/stop timer
#define	TIMER_CNTL_TIMER_ST_STOP		0x0
#define	TIMER_CNTL_TIMER_ST_START		0x1
#define	TIMER_CNTL_TIMER_AR				BIT(1)					 // Autoreload/one-shot timer
#define	TIMER_CNTL_TIMER_AR_ONE_SHOT	0x0
#define	TIMER_CNTL_TIMER_AR_AUTORELOAD	0x2
#define	TIMER_CNTL_TIMER_PTV			GENMASK(4, 2)			 // Prescale clock timer value: divisor 2 << PTV
#define	TIMER_CNTL_TIMER_PTV_SHIFT		2
#define	TIMER_CNTL_TIMER_PTV_DIV2		0x0
#define	TIMER_CNTL_TIMER_PTV_DIV4		0x4
#define	TIMER_CNTL_TIMER_PTV_DIV8		0x8
#define	TIMER_CNTL_TIMER_PTV_DIV16		0xC
#define	TIMER_CNTL_TIMER_PTV_DIV32		0x10
#define	TIMER_CNTL_TIMER_PTV_DIV64		0x14
#define	TIMER_CNTL_TIMER_PTV_DIV128		0x18
#define	TIMER_CNTL_TIMER_PTV_DIV256		0x1C
#define	TIMER_CNTL_TIMER_CLOCK_ENABLE	BIT(5)					 // External timer clock enable (not supported on 5910)
#define	TIMER_CNTL_TIMER_FREE			BIT(6)					 // Timer continues counting in suspend mode

/* Load timer */
#define	TIMER_LOAD_TIM(base)			MMIO32((base) + 0x04)

/* Read timer */
#define	TIMER_READ_TIM(base)			MMIO32((base) + 0x08)


// WDT
// MPU watchdog timer (SPRU682A section 2)
#define	WDT_BASE							0xFFFEC800
/* Control timer */
#define	WDT_CNTL_TIMER						MMIO16(WDT_BASE + 0x00)
#define	WDT_CNTL_TIMER_FREE					BIT(1)					 // Timer runs free, regardless of the suspend value
#define	WDT_CNTL_TIMER_ST					BIT(7)					 // Start/stop timer
#define	WDT_CNTL_TIMER_ST_STOP				0x0
#define	WDT_CNTL_TIMER_ST_START				0x80
#define	WDT_CNTL_TIMER_AR					BIT(8)					 // Autoreload/one-shot timer
#define	WDT_CNTL_TIMER_AR_ONE_SHOT			0x0
#define	WDT_CNTL_TIMER_AR_AUTORELOAD		0x100
#define	WDT_CNTL_TIMER_PTV					GENMASK(11, 9)			 // Prescale clock timer value
#define	WDT_CNTL_TIMER_PTV_SHIFT			9

/* Load timer */
#define	WDT_LOAD_TIM						MMIO16(WDT_BASE + 0x04)

/* Read timer */
#define	WDT_READ_TIM						MMIO16(WDT_BASE + 0x04)

/* Timer mode */
#define	WDT_TIMER_MODE						MMIO16(WDT_BASE + 0x08)
#define	WDT_TIMER_MODE_WATCHDOG_DIS			GENMASK(7, 0)			 // Write 0xF5 then 0xA0 to disable the watchdog; any other second write resets the MPU
#define	WDT_TIMER_MODE_WATCHDOG_DIS_SHIFT	0
#define	WDT_TIMER_MODE_WATCHDOG				BIT(15)					 // Write 1 to switch back to watchdog mode


// MPUI
// MPU interface (SPRU671 section 9, Tables 48-56)
#define	MPUI_BASE										0xFFFEC900
/* Control */
#define	MPUI_CTRL_REG									MMIO32(MPUI_BASE + 0x00)
#define	MPUI_CTRL_REG_BYTE_SWAP							GENMASK(17, 16)				 // Byte swap on the MPUI/DSP interface
#define	MPUI_CTRL_REG_BYTE_SWAP_SHIFT					16
#define	MPUI_CTRL_REG_BYTE_SWAP_NONE					0x0
#define	MPUI_CTRL_REG_BYTE_SWAP_NON_MPUIMEM				0x10000
#define	MPUI_CTRL_REG_BYTE_SWAP_ALL						0x20000
#define	MPUI_CTRL_REG_BYTE_SWAP_MPUIMEM					0x30000
#define	MPUI_CTRL_REG_WORD_SWAP							GENMASK(22, 21)				 // Word swap on the MPUI/DSP interface for a 32-bit access
#define	MPUI_CTRL_REG_WORD_SWAP_SHIFT					21
#define	MPUI_CTRL_REG_WORD_SWAP_ALL						0x0
#define	MPUI_CTRL_REG_WORD_SWAP_NON_MPUIMEM				0x200000
#define	MPUI_CTRL_REG_WORD_SWAP_MPUIMEM					0x400000
#define	MPUI_CTRL_REG_WORD_SWAP_NONE					0x600000

/* Debug address: bits 23-0 hold the MPU/DMA address saved on abort or access size mismatch */
#define	MPUI_DEBUG_ADDR									MMIO32(MPUI_BASE + 0x04)

/* Debug data: data of the last aborted or size-mismatched access */
#define	MPUI_DEBUG_DATA									MMIO32(MPUI_BASE + 0x08)

/* Debug flag: state of the access that caused IRQ_ABORT */
#define	MPUI_DEBUG_FLAG									MMIO32(MPUI_BASE + 0x0C)

/* MPUIF status */
#define	MPUI_STATUS_REG									MMIO32(MPUI_BASE + 0x10)

/* Current DSP status */
#define	MPUI_DSP_STATUS_REG								MMIO32(MPUI_BASE + 0x14)

/* DSP boot configuration */
#define	MPUI_DSP_BOOT_CONFIG							MMIO32(MPUI_BASE + 0x18)
#define	MPUI_DSP_BOOT_CONFIG_BOOT_MODE					GENMASK(3, 0)				 // DSP bootloader mode; values 6-15 branch to internal byte address 0x024000
#define	MPUI_DSP_BOOT_CONFIG_BOOT_MODE_SHIFT			0
#define	MPUI_DSP_BOOT_CONFIG_BOOT_MODE_DIRECT			0x0
#define	MPUI_DSP_BOOT_CONFIG_BOOT_MODE_EXTERNAL_MEMORY	0x1
#define	MPUI_DSP_BOOT_CONFIG_BOOT_MODE_IDLE				0x2
#define	MPUI_DSP_BOOT_CONFIG_BOOT_MODE_INTERNAL_MEMORY	0x5

/* MPUI size information */
#define	MPUI_DSP_API_CONFIG								MMIO32(MPUI_BASE + 0x1C)
#define	MPUI_DSP_API_CONFIG_APISIZE						GENMASK(15, 0)				 // SARAM blocks accessible by the MPUI in HOM: (APISIZE / 2) * 8 KB from SARAM0
#define	MPUI_DSP_API_CONFIG_APISIZE_SHIFT				0


// TIPB_PRIVATE
// MPU private (bridge 1) and public (bridge 2) TI peripheral bus bridges (SPRU671 section 10)
#define	TIPB_PRIVATE_BASE				0xFFFECA00
#define	TIPB_PRIVATE					0xFFFECA00

#define	TIPB_PUBLIC_BASE				0xFFFED300
#define	TIPB_PUBLIC						0xFFFED300

/* TIPB control */
#define	TIPB_CNTL(base)					MMIO32((base) + 0x00)

/* TIPB bus allocation */
#define	TIPB_BUS_ALLOC(base)			MMIO32((base) + 0x04)

/* MPU TIPB control */
#define	TIPB_MPU_TIPB_CNTL(base)		MMIO32((base) + 0x08)

/* Enhanced TIPB control */
#define	TIPB_ENHANCED_TIPB_CNTL(base)	MMIO32((base) + 0x0C)

/* Debug address: MPU address saved on abort or access size mismatch */
#define	TIPB_ADDRESS_DBG(base)			MMIO32((base) + 0x10)

/* Debug data LSB: bits 15-0 of the MPU data bus */
#define	TIPB_DATA_DEBUG_LOW(base)		MMIO32((base) + 0x14)

/* Debug data MSB: bits 31-16 of the MPU data bus */
#define	TIPB_DATA_DEBUG_HIGH(base)		MMIO32((base) + 0x18)

/* Debug control signals */
#define	TIPB_DEBUG_CNTR_SIG(base)		MMIO32((base) + 0x1C)


// TC
// Traffic controller: IMIF, EMIFS, EMIFF (SPRU673 section 4)
#define	TC_BASE											0xFFFECC00
/* IMIF priority */
#define	TC_IMIF_PRIO									MMIO32(TC_BASE + 0x00)

/* EMIF slow priority */
#define	TC_EMIFS_PRIO									MMIO32(TC_BASE + 0x04)

/* EMIF fast priority */
#define	TC_EMIFF_PRIO									MMIO32(TC_BASE + 0x08)

/* EMIF slow interface configuration */
#define	TC_EMIFS_CONFIG_REG								MMIO32(TC_BASE + 0x0C)
#define	TC_EMIFS_CONFIG_REG_WP							BIT(0)									 // Write protect: level of the FLASH.WP pin
#define	TC_EMIFS_CONFIG_REG_BM							BIT(1)									 // MPU boot mode, sampled from the MPU_BOOT pin at reset; swaps CS0 and CS3 decode
#define	TC_EMIFS_CONFIG_REG_BM_CS0_AT_0					0x0
#define	TC_EMIFS_CONFIG_REG_BM_CS3_AT_0					0x2
#define	TC_EMIFS_CONFIG_REG_PWD_EN						BIT(2)									 // IMIF power-down enable
#define	TC_EMIFS_CONFIG_REG_PDE							BIT(3)									 // Global power-down enable for EMIFS, EMIFF and IMIF
#define	TC_EMIFS_CONFIG_REG_FR							BIT(4)									 // Copy of the FLASH.RDY pin

/* EMIF slow chip-select configuration (EMIFS_CS0_CONFIG..EMIFS_CS3_CONFIG) */
#define	TC_EMIFS_CS_CONFIG(n)							MMIO32(TC_BASE + 0x10 + ((n) * 0x4))
#define	TC_EMIFS_CS_CONFIG_FCLKDIV						GENMASK(1, 0)							 // EMIFS internal reference clock divider
#define	TC_EMIFS_CS_CONFIG_FCLKDIV_SHIFT				0
#define	TC_EMIFS_CS_CONFIG_FCLKDIV_DIV1					0x0
#define	TC_EMIFS_CS_CONFIG_FCLKDIV_DIV2					0x1
#define	TC_EMIFS_CS_CONFIG_FCLKDIV_DIV4					0x2
#define	TC_EMIFS_CS_CONFIG_FCLKDIV_DIV6					0x3
#define	TC_EMIFS_CS_CONFIG_RT							BIT(2)									 // Retime data from the external bus with the clock
#define	TC_EMIFS_CS_CONFIG_RDWST						GENMASK(7, 4)							 // Wait states for asynchronous read: RDWST + 2 cycles inserted
#define	TC_EMIFS_CS_CONFIG_RDWST_SHIFT					4
#define	TC_EMIFS_CS_CONFIG_WRWST						GENMASK(11, 8)							 // Wait states for write
#define	TC_EMIFS_CS_CONFIG_WRWST_SHIFT					8
#define	TC_EMIFS_CS_CONFIG_PGWST_WELEN					GENMASK(15, 12)							 // Reads: wait states for page mode ROM reads within a page; writes: WE pulse length
#define	TC_EMIFS_CS_CONFIG_PGWST_WELEN_SHIFT			12
#define	TC_EMIFS_CS_CONFIG_RDMODE						GENMASK(18, 16)							 // Read mode
#define	TC_EMIFS_CS_CONFIG_RDMODE_SHIFT					16
#define	TC_EMIFS_CS_CONFIG_RDMODE_ASYNC					0x0
#define	TC_EMIFS_CS_CONFIG_RDMODE_PAGE_ROM_4			0x10000
#define	TC_EMIFS_CS_CONFIG_RDMODE_PAGE_ROM_8			0x20000
#define	TC_EMIFS_CS_CONFIG_RDMODE_PAGE_ROM_16			0x30000
#define	TC_EMIFS_CS_CONFIG_RDMODE_SYNC_BURST			0x40000
#define	TC_EMIFS_CS_CONFIG_BW							BIT(20)									 // Data bus width: 0 = 16-bit, the only setting for OMAP5910
#define	TC_EMIFS_CS_CONFIG_FL							BIT(21)									 // Address handling of 32-bit writes on the 16-bit bus
#define	TC_EMIFS_CS_CONFIG_FL_INCREMENT					0x0
#define	TC_EMIFS_CS_CONFIG_FL_NO_INCREMENT				0x200000

/* EMIF fast interface SDRAM configuration 1 */
#define	TC_EMIFF_SDRAM_CONFIG							MMIO32(TC_BASE + 0x20)
#define	TC_EMIFF_SDRAM_CONFIG_SLRF						BIT(0)									 // Place the SDRAM in self-refresh mode; exited on any SDRAM access
#define	TC_EMIFF_SDRAM_CONFIG_SD_RET					BIT(1)									 // SDRAM retiming: double-buffer data from the SDRAM
#define	TC_EMIFF_SDRAM_CONFIG_ARE						GENMASK(3, 2)							 // Autorefresh enable
#define	TC_EMIFF_SDRAM_CONFIG_ARE_SHIFT					2
#define	TC_EMIFF_SDRAM_CONFIG_ARE_DISABLE				0x0
#define	TC_EMIFF_SDRAM_CONFIG_ARE_ENABLE				0x4
#define	TC_EMIFF_SDRAM_CONFIG_ARE_BURST4				0x8
#define	TC_EMIFF_SDRAM_CONFIG_ARE_BURST8				0xC
#define	TC_EMIFF_SDRAM_CONFIG_SDRAM_TYPE				GENMASK(7, 4)							 // SDRAM internal organization: size, data bus width, banks
#define	TC_EMIFF_SDRAM_CONFIG_SDRAM_TYPE_SHIFT			4
#define	TC_EMIFF_SDRAM_CONFIG_SDRAM_TYPE_16M_X8_2BANK	0x0
#define	TC_EMIFF_SDRAM_CONFIG_SDRAM_TYPE_16M_X16_2BANK	0x20
#define	TC_EMIFF_SDRAM_CONFIG_SDRAM_TYPE_64M_X8_2BANK	0x40
#define	TC_EMIFF_SDRAM_CONFIG_SDRAM_TYPE_64M_X8_4BANK	0x50
#define	TC_EMIFF_SDRAM_CONFIG_SDRAM_TYPE_64M_X16_2BANK	0x60
#define	TC_EMIFF_SDRAM_CONFIG_SDRAM_TYPE_64M_X16_4BANK	0x70
#define	TC_EMIFF_SDRAM_CONFIG_SDRAM_TYPE_128M_X8_4BANK	0x90
#define	TC_EMIFF_SDRAM_CONFIG_SDRAM_TYPE_128M_X16_4BANK	0xB0
#define	TC_EMIFF_SDRAM_CONFIG_SDRAM_TYPE_256M_X8_4BANK	0xD0
#define	TC_EMIFF_SDRAM_CONFIG_SDRAM_TYPE_256M_X16_4BANK	0xF0
#define	TC_EMIFF_SDRAM_CONFIG_ARCV						GENMASK(23, 8)							 // Autorefresh counter value: interval between refresh requests
#define	TC_EMIFF_SDRAM_CONFIG_ARCV_SHIFT				8
#define	TC_EMIFF_SDRAM_CONFIG_SDRAM_FREQUENCY			GENMASK(25, 24)							 // SDRAM frequency range: timing configuration
#define	TC_EMIFF_SDRAM_CONFIG_SDRAM_FREQUENCY_SHIFT		24
#define	TC_EMIFF_SDRAM_CONFIG_SDRAM_FREQUENCY_SDF0		0x0
#define	TC_EMIFF_SDRAM_CONFIG_SDRAM_FREQUENCY_SDF1		0x1000000
#define	TC_EMIFF_SDRAM_CONFIG_SDRAM_FREQUENCY_SDF2		0x2000000
#define	TC_EMIFF_SDRAM_CONFIG_SDRAM_FREQUENCY_SDF3		0x3000000
#define	TC_EMIFF_SDRAM_CONFIG_PWD						BIT(26)									 // SDRAM interface power-down
#define	TC_EMIFF_SDRAM_CONFIG_CLK						BIT(27)									 // SDRAM clock disable

/* EMIF fast interface SDRAM MRS */
#define	TC_EMIFF_MRS									MMIO32(TC_BASE + 0x24)
#define	TC_EMIFF_MRS_PASR								GENMASK(2, 0)							 // EMRS partial array self-refresh coverage
#define	TC_EMIFF_MRS_PASR_SHIFT							0
#define	TC_EMIFF_MRS_PASR_ALL_BANKS						0x0
#define	TC_EMIFF_MRS_PASR_HALF_ARRAY					0x1
#define	TC_EMIFF_MRS_PASR_QUARTER_ARRAY					0x2
#define	TC_EMIFF_MRS_PGBL								GENMASK(2, 0)							 // Burst length: must be 7, full page
#define	TC_EMIFF_MRS_PGBL_SHIFT							0
#define	TC_EMIFF_MRS_S_I								BIT(3)									 // Burst type: must be 0, interleave not supported
#define	TC_EMIFF_MRS_TCSR								GENMASK(4, 3)							 // EMRS temperature compensated self-refresh: maximum case temperature
#define	TC_EMIFF_MRS_TCSR_SHIFT							3
#define	TC_EMIFF_MRS_TCSR_70C							0x0
#define	TC_EMIFF_MRS_TCSR_45C							0x8
#define	TC_EMIFF_MRS_TCSR_15C							0x10
#define	TC_EMIFF_MRS_TCSR_85C							0x18
#define	TC_EMIFF_MRS_CASL								GENMASK(6, 4)							 // CAS latency
#define	TC_EMIFF_MRS_CASL_SHIFT							4
#define	TC_EMIFF_MRS_CASL_CL1							0x10
#define	TC_EMIFF_MRS_CASL_CL2							0x20
#define	TC_EMIFF_MRS_CASL_CL3							0x30
#define	TC_EMIFF_MRS_WBST								BIT(9)									 // Must be 0, single location access not supported

/* Time-out 1: cycles before a request becomes high priority */
#define	TC_TIMEOUT1										MMIO32(TC_BASE + 0x28)
#define	TC_TIMEOUT1_DMA									GENMASK(7, 0)							 // DMA
#define	TC_TIMEOUT1_DMA_SHIFT							0
#define	TC_TIMEOUT1_Local_bus							GENMASK(23, 16)							 // Local bus
#define	TC_TIMEOUT1_Local_bus_SHIFT						16

/* Time-out 2: cycles before a request becomes high priority */
#define	TC_TIMEOUT2										MMIO32(TC_BASE + 0x2C)
#define	TC_TIMEOUT2_LCD									GENMASK(7, 0)							 // LCD
#define	TC_TIMEOUT2_LCD_SHIFT							0
#define	TC_TIMEOUT2_DSP									GENMASK(23, 16)							 // DSP
#define	TC_TIMEOUT2_DSP_SHIFT							16

/* Time-out 3 */
#define	TC_TIMEOUT3										MMIO32(TC_BASE + 0x30)

/* Endian conversion in the DSP MMU */
#define	TC_ENDIANISM									MMIO32(TC_BASE + 0x34)
#define	TC_ENDIANISM_EN									BIT(0)									 // Endian conversion enable
#define	TC_ENDIANISM_SWAP								BIT(1)									 // Swap size
#define	TC_ENDIANISM_SWAP_BYTE							0x0
#define	TC_ENDIANISM_SWAP_WORD							0x2

/* EMIF fast interface SDRAM configuration 2 */
#define	TC_EMIFF_SDRAM_CONFIG_2							MMIO32(TC_BASE + 0x3C)
#define	TC_EMIFF_SDRAM_CONFIG_2_RFRSH_STBY				BIT(0)									 // Enter SDRAM self-refresh before acknowledging an idle request
#define	TC_EMIFF_SDRAM_CONFIG_2_RFRSH_RST				BIT(1)									 // Enter SDRAM self-refresh on warm reset

/* EMIF slow wait-state configuration */
#define	TC_EMIFS_CFG_DYN_WAIT							MMIO32(TC_BASE + 0x40)
#define	TC_EMIFS_CFG_DYN_WAIT_DYNW_CS0					BIT(0)									 // FLASH.RDY function for CS0: 0 = classic, 1 = dynamic not-ready
#define	TC_EMIFS_CFG_DYN_WAIT_DYNW_CS1					BIT(1)									 // FLASH.RDY function for CS1: 0 = classic, 1 = dynamic not-ready
#define	TC_EMIFS_CFG_DYN_WAIT_DYNW_CS2					BIT(2)									 // FLASH.RDY function for CS2: 0 = classic, 1 = dynamic not-ready
#define	TC_EMIFS_CFG_DYN_WAIT_DYNW_CS3					BIT(3)									 // FLASH.RDY function for CS3: 0 = classic, 1 = dynamic not-ready


// CLKM
// MPU clock/reset/power mode control registers (SPRU678A section 4, Table 5)
#define	CLKM_BASE											0xFFFECE00
/* MPU clock control: frequency of the MPU, LCD, LCLB, MPUPER clocks */
#define	CLKM_ARM_CKCTL										MMIO32(CLKM_BASE + 0x00)
#define	CLKM_ARM_CKCTL_PERDIV								GENMASK(1, 0)				 // Prescaler from CK_GEN1 to MPUPER_CK
#define	CLKM_ARM_CKCTL_PERDIV_SHIFT							0
#define	CLKM_ARM_CKCTL_PERDIV_DIV1							0x0
#define	CLKM_ARM_CKCTL_PERDIV_DIV2							0x1
#define	CLKM_ARM_CKCTL_PERDIV_DIV4							0x2
#define	CLKM_ARM_CKCTL_PERDIV_DIV8							0x3
#define	CLKM_ARM_CKCTL_LCDDIV								GENMASK(3, 2)				 // Prescaler from CK_GEN3 to LCD_CK
#define	CLKM_ARM_CKCTL_LCDDIV_SHIFT							2
#define	CLKM_ARM_CKCTL_LCDDIV_DIV1							0x0
#define	CLKM_ARM_CKCTL_LCDDIV_DIV2							0x4
#define	CLKM_ARM_CKCTL_LCDDIV_DIV4							0x8
#define	CLKM_ARM_CKCTL_LCDDIV_DIV8							0xC
#define	CLKM_ARM_CKCTL_ARMDIV								GENMASK(5, 4)				 // Prescaler from CK_GEN1 to ARM_CK
#define	CLKM_ARM_CKCTL_ARMDIV_SHIFT							4
#define	CLKM_ARM_CKCTL_ARMDIV_DIV1							0x0
#define	CLKM_ARM_CKCTL_ARMDIV_DIV2							0x10
#define	CLKM_ARM_CKCTL_ARMDIV_DIV4							0x20
#define	CLKM_ARM_CKCTL_ARMDIV_DIV8							0x30
#define	CLKM_ARM_CKCTL_DSPDIV								GENMASK(7, 6)				 // Prescaler from CK_GEN2 to DSP_CK
#define	CLKM_ARM_CKCTL_DSPDIV_SHIFT							6
#define	CLKM_ARM_CKCTL_DSPDIV_DIV1							0x0
#define	CLKM_ARM_CKCTL_DSPDIV_DIV2							0x40
#define	CLKM_ARM_CKCTL_DSPDIV_DIV4							0x80
#define	CLKM_ARM_CKCTL_DSPDIV_DIV8							0xC0
#define	CLKM_ARM_CKCTL_TCDIV								GENMASK(9, 8)				 // Prescaler from CK_GEN3 to TC_CK
#define	CLKM_ARM_CKCTL_TCDIV_SHIFT							8
#define	CLKM_ARM_CKCTL_TCDIV_DIV1							0x0
#define	CLKM_ARM_CKCTL_TCDIV_DIV2							0x100
#define	CLKM_ARM_CKCTL_TCDIV_DIV4							0x200
#define	CLKM_ARM_CKCTL_TCDIV_DIV8							0x300
#define	CLKM_ARM_CKCTL_DSPMMUDIV							GENMASK(11, 10)				 // Prescaler from CK_GEN2 to DSPMMU_CK
#define	CLKM_ARM_CKCTL_DSPMMUDIV_SHIFT						10
#define	CLKM_ARM_CKCTL_ARM_TIMXO							BIT(12)						 // Clock of the internal MPU timers (ARMTIM_CK)
#define	CLKM_ARM_CKCTL_ARM_TIMXO_CLKIN						0x0
#define	CLKM_ARM_CKCTL_ARM_TIMXO_CK_GEN1					0x1000
#define	CLKM_ARM_CKCTL_EN_DSPCK								BIT(13)						 // Turn on DSP_CK while the DSP is in reset
#define	CLKM_ARM_CKCTL_ARM_INTHCK_SEL						BIT(14)						 // Clock used for ARM_INTH_CK; must stay TC_CK
#define	CLKM_ARM_CKCTL_ARM_INTHCK_SEL_TC_CK					0x0

/* MPU idle mode entry 1: idle-mode entry of each clock domain */
#define	CLKM_ARM_IDLECT1									MMIO32(CLKM_BASE + 0x04)
#define	CLKM_ARM_IDLECT1_IDLWDT_ARM							BIT(0)						 // Stop the timer/watchdog clock in MPU idle mode
#define	CLKM_ARM_IDLECT1_IDLXORP_ARM						BIT(1)						 // Stop the OS timer and MPUXOR_CK in MPU idle mode
#define	CLKM_ARM_IDLECT1_IDLPER_ARM							BIT(2)						 // Stop MPUPER_CK in MPU idle mode
#define	CLKM_ARM_IDLECT1_IDLIF_ARM							BIT(6)						 // Stop TIPB_CK, DMA_CK and TC_CK in MPU idle mode
#define	CLKM_ARM_IDLECT1_IDLDPLL_ARM						BIT(7)						 // Let DPLL1 enter idle mode
#define	CLKM_ARM_IDLECT1_IDLTIM_ARM							BIT(9)						 // Stop the MPU timer clock in MPU idle mode
#define	CLKM_ARM_IDLECT1_WKUP_MODE							BIT(10)						 // Idle exit on MPU interrupt regardless of CHIP_nWAKEUP
#define	CLKM_ARM_IDLECT1_SETARM_IDLE						BIT(11)						 // Write 1 to enter MPU idle mode; cleared by reset or interrupt

/* MPU idle mode entry 2: clock domain enables */
#define	CLKM_ARM_IDLECT2									MMIO32(CLKM_BASE + 0x08)
#define	CLKM_ARM_IDLECT2_EN_WDTCK							BIT(0)						 // Enable the timer/watchdog clock
#define	CLKM_ARM_IDLECT2_EN_XORPCK							BIT(1)						 // Enable the OS timer clock and XORP_CK
#define	CLKM_ARM_IDLECT2_EN_PERCK							BIT(2)						 // Enable MPUPER_CK
#define	CLKM_ARM_IDLECT2_EN_LCDCK							BIT(3)						 // Enable the LCD controller clock
#define	CLKM_ARM_IDLECT2_EN_LBCK							BIT(4)						 // Enable the local bus clock
#define	CLKM_ARM_IDLECT2_EN_APICK							BIT(6)						 // Enable the MPUI clock
#define	CLKM_ARM_IDLECT2_EN_TIMCK							BIT(7)						 // Enable the MPU timer clock
#define	CLKM_ARM_IDLECT2_DMACK_REQ							BIT(8)						 // DMA clock on request only
#define	CLKM_ARM_IDLECT2_EN_GPIOCK							BIT(9)						 // Enable the MPU GPIO clock

/* MPU external wake-up: delay of an external device to restore power */
#define	CLKM_ARM_EWUPCT										MMIO32(CLKM_BASE + 0x0C)
#define	CLKM_ARM_EWUPCT_EXTPW								GENMASK(4, 0)				 // Delay from PWRON_RESET high to the clock restart: (EXTPW +/- 1) CLKIN periods
#define	CLKM_ARM_EWUPCT_EXTPW_SHIFT							0
#define	CLKM_ARM_EWUPCT_REPWR_EN							BIT(5)						 // External power control: FLASH.RP not driven low in TC idle mode

/* MPU reset control 1: software reset of the MPU and DSP */
#define	CLKM_ARM_RSTCT1										MMIO32(CLKM_BASE + 0x10)
#define	CLKM_ARM_RSTCT1_ARM_RST								BIT(0)						 // Reset the MPU; DSP_EN=0 with ARM_RST=1 is a global software reset
#define	CLKM_ARM_RSTCT1_DSP_EN								BIT(1)						 // Enable the DSP; 0 holds it in reset
#define	CLKM_ARM_RSTCT1_DSP_RST								BIT(2)						 // Release the DSP priority, EMIF configuration and MPUI reset
#define	CLKM_ARM_RSTCT1_SW_RST								BIT(3)						 // Reset the DSP, MPU and peripherals

/* MPU reset control 2 */
#define	CLKM_ARM_RSTCT2										MMIO32(CLKM_BASE + 0x14)
#define	CLKM_ARM_RSTCT2_PER_EN								BIT(0)						 // Release MPUPER_nRST of the MPU TIPB peripherals

/* MPU system status: reset flags, processor state */
#define	CLKM_ARM_SYSST										MMIO32(CLKM_BASE + 0x18)
#define	CLKM_ARM_SYSST_DSP_WDRST							BIT(0)						 // DSP timer/watchdog underflow reset; write 0 to clear
#define	CLKM_ARM_SYSST_GLOB_SWRST							BIT(1)						 // Global software reset requested; write 0 to clear
#define	CLKM_ARM_SYSST_ARM_WDRST							BIT(2)						 // MPU timer/watchdog underflow reset; write 0 to clear
#define	CLKM_ARM_SYSST_ARM_MCRST							BIT(3)						 // MPU reset occurred; write 0 to clear
#define	CLKM_ARM_SYSST_EXT_RST								BIT(4)						 // External reset asserted; write 0 to clear
#define	CLKM_ARM_SYSST_POR									BIT(5)						 // Power-on reset occurred; write 0 to clear
#define	CLKM_ARM_SYSST_IDLE_DSP								BIT(6)						 // DSP is in global idle
#define	CLKM_ARM_SYSST_CLOCK_SELECT							GENMASK(13, 11)				 // Clocking scheme
#define	CLKM_ARM_SYSST_CLOCK_SELECT_SHIFT					11
#define	CLKM_ARM_SYSST_CLOCK_SELECT_FULLY_SYNCHRONOUS		0x0
#define	CLKM_ARM_SYSST_CLOCK_SELECT_SYNCHRONOUS_SCALABLE	0x1000


// DPLL1
// DPLL control (SPRU678A section 4.1, Table 24)
#define	DPLL1_BASE						0xFFFECF00
/* DPLL control */
#define	DPLL1_CTL_REG					MMIO16(DPLL1_BASE + 0x00)
#define	DPLL1_CTL_REG_LOCK				BIT(0)						 // DPLL is in lock mode
#define	DPLL1_CTL_REG_BREAKLN			BIT(1)						 // 0: the DPLL has lost the lock
#define	DPLL1_CTL_REG_BYPASS_DIV		GENMASK(3, 2)				 // CLKOUT divider in bypass mode
#define	DPLL1_CTL_REG_BYPASS_DIV_SHIFT	2
#define	DPLL1_CTL_REG_BYPASS_DIV_DIV1	0x0
#define	DPLL1_CTL_REG_BYPASS_DIV_DIV2	0x4
#define	DPLL1_CTL_REG_BYPASS_DIV_DIV4	0x8
#define	DPLL1_CTL_REG_PLL_ENABLE		BIT(4)						 // Request lock mode; 0 switches to bypass mode
#define	DPLL1_CTL_REG_PLL_DIV			GENMASK(6, 5)				 // Divide value
#define	DPLL1_CTL_REG_PLL_DIV_SHIFT		5
#define	DPLL1_CTL_REG_PLL_DIV_DIV1		0x0
#define	DPLL1_CTL_REG_PLL_DIV_DIV2		0x20
#define	DPLL1_CTL_REG_PLL_DIV_DIV3		0x40
#define	DPLL1_CTL_REG_PLL_DIV_DIV4		0x60
#define	DPLL1_CTL_REG_PLL_MULT			GENMASK(11, 7)				 // Multiply value; 0 or 1 gives a divided CLKREF without synthesis
#define	DPLL1_CTL_REG_PLL_MULT_SHIFT	7
#define	DPLL1_CTL_REG_IOB				BIT(13)						 // Initialize on break: return to bypass mode and relock when the lock is lost


// DSP_MMU
// DSP memory management unit (SPRU671 section 8, Tables 26-47)
#define	DSP_MMU_BASE									0xFFFED200
/* Prefetch: virtual address tag of a TLB entry to fetch */
#define	DSP_MMU_PREFETCH_REG							MMIO32(DSP_MMU_BASE + 0x00)
#define	DSP_MMU_PREFETCH_REG_PREFETCH_ADDR				GENMASK(13, 0)				 // Virtual address tag of the TLB entry to be prefetched
#define	DSP_MMU_PREFETCH_REG_PREFETCH_ADDR_SHIFT		0

/* Prefetch status */
#define	DSP_MMU_WALKING_ST_REG							MMIO32(DSP_MMU_BASE + 0x04)
#define	DSP_MMU_WALKING_ST_REG_PREFETCH_ON				BIT(0)						 // Prefetch in progress: set by a PREFETCH_REG write, cleared when it completes
#define	DSP_MMU_WALKING_ST_REG_WALK_WORKING				BIT(1)						 // Table walking logic is translating after a TLB miss

/* Control */
#define	DSP_MMU_CNTL_REG								MMIO32(DSP_MMU_BASE + 0x08)
#define	DSP_MMU_CNTL_REG_MMU_RESET						BIT(0)						 // 0 resets the MMU; must be 1 before the MMU is enabled
#define	DSP_MMU_CNTL_REG_MMU_EN							BIT(1)						 // MMU enable
#define	DSP_MMU_CNTL_REG_TWL_EN							BIT(2)						 // Table walking logic enable; the TLB cannot be written manually while set

/* Fault address MSB */
#define	DSP_MMU_FAULT_AD_H_REG							MMIO32(DSP_MMU_BASE + 0x0C)
#define	DSP_MMU_FAULT_AD_H_REG_FAULT_ADDRESS_MSB		GENMASK(7, 0)				 // Bits 23-16 of the DSP virtual address that caused the fault
#define	DSP_MMU_FAULT_AD_H_REG_FAULT_ADDRESS_MSB_SHIFT	0

/* Fault address LSB: bits 15-0 of the DSP virtual address that caused the fault */
#define	DSP_MMU_FAULT_AD_L_REG							MMIO32(DSP_MMU_BASE + 0x10)

/* Fault status */
#define	DSP_MMU_F_ST_REG								MMIO32(DSP_MMU_BASE + 0x14)
#define	DSP_MMU_F_ST_REG_TRANS_FAULT					BIT(0)						 // Translation fault: no valid section/page table entry for the TLB miss
#define	DSP_MMU_F_ST_REG_TLB_MISS						BIT(1)						 // TLB miss with the table walking logic disabled
#define	DSP_MMU_F_ST_REG_PERM_FAULT						BIT(2)						 // Permission fault
#define	DSP_MMU_F_ST_REG_PREFETCH_ERR					BIT(3)						 // Error during a prefetch

/* Interrupt acknowledge */
#define	DSP_MMU_IT_ACK_REG								MMIO32(DSP_MMU_BASE + 0x18)
#define	DSP_MMU_IT_ACK_REG_IT_ACK						BIT(0)						 // Write 1 to acknowledge the DSP MMU interrupt

/* TTB MSB: bits 31-16 of the first-level translation table base address */
#define	DSP_MMU_TTB_H_REG								MMIO32(DSP_MMU_BASE + 0x1C)

/* TTB LSB */
#define	DSP_MMU_TTB_L_REG								MMIO32(DSP_MMU_BASE + 0x20)
#define	DSP_MMU_TTB_L_REG_TTB_L							GENMASK(15, 7)				 // Bits 15-7 of the first-level translation table base address
#define	DSP_MMU_TTB_L_REG_TTB_L_SHIFT					7

/* Lock counter */
#define	DSP_MMU_LOCK_REG								MMIO32(DSP_MMU_BASE + 0x24)
#define	DSP_MMU_LOCK_REG_CURRENT_VICTIM					GENMASK(9, 4)				 // TLB victim pointer: entry next overwritten by the walking table logic, also used to read or write entries
#define	DSP_MMU_LOCK_REG_CURRENT_VICTIM_SHIFT			4
#define	DSP_MMU_LOCK_REG_BASE_VALUE						GENMASK(15, 10)				 // TLB lock base: entries 0 to BASE_VALUE - 1 are not evicted
#define	DSP_MMU_LOCK_REG_BASE_VALUE_SHIFT				10

/* Load entry in TLB */
#define	DSP_MMU_LD_TLB_REG								MMIO32(DSP_MMU_BASE + 0x28)
#define	DSP_MMU_LD_TLB_REG_WRITE_ENTRY					BIT(0)						 // Write CAM/RAM entry registers to the TLB entry selected by the victim pointer
#define	DSP_MMU_LD_TLB_REG_READ_ENTRY					BIT(1)						 // Read the TLB entry selected by the victim pointer into the read CAM/RAM registers

/* CAM entry MSB */
#define	DSP_MMU_CAM_H_REG								MMIO32(DSP_MMU_BASE + 0x2C)
#define	DSP_MMU_CAM_H_REG_VA_TAG_H						GENMASK(1, 0)				 // Bits 23-22 of the DSP virtual address
#define	DSP_MMU_CAM_H_REG_VA_TAG_H_SHIFT				0

/* CAM entry LSB */
#define	DSP_MMU_CAM_L_REG								MMIO32(DSP_MMU_BASE + 0x30)
#define	DSP_MMU_CAM_L_REG_SLST							GENMASK(1, 0)				 // Page size
#define	DSP_MMU_CAM_L_REG_SLST_SHIFT					0
#define	DSP_MMU_CAM_L_REG_SLST_SECTION					0x0
#define	DSP_MMU_CAM_L_REG_SLST_LARGE_PAGE				0x1
#define	DSP_MMU_CAM_L_REG_SLST_SMALL_PAGE				0x2
#define	DSP_MMU_CAM_L_REG_SLST_TINY_PAGE				0x3
#define	DSP_MMU_CAM_L_REG_VALID							BIT(2)						 // Valid
#define	DSP_MMU_CAM_L_REG_PRESERVED						BIT(3)						 // Preserved: the entry survives a global flush
#define	DSP_MMU_CAM_L_REG_VA_TAG_L						GENMASK(15, 4)				 // Bits 21-10 of the DSP virtual address; unused bits for the page size must be 0
#define	DSP_MMU_CAM_L_REG_VA_TAG_L_SHIFT				4

/* RAM entry MSB: bits 31-16 of the physical address */
#define	DSP_MMU_RAM_H_REG								MMIO32(DSP_MMU_BASE + 0x34)

/* RAM entry LSB */
#define	DSP_MMU_RAM_L_REG								MMIO32(DSP_MMU_BASE + 0x38)
#define	DSP_MMU_RAM_L_REG_AP							GENMASK(9, 8)				 // Access permission
#define	DSP_MMU_RAM_L_REG_AP_SHIFT						8
#define	DSP_MMU_RAM_L_REG_AP_NO_ACCESS					0x0
#define	DSP_MMU_RAM_L_REG_AP_READ_ONLY					0x200
#define	DSP_MMU_RAM_L_REG_AP_FULL_ACCESS				0x300
#define	DSP_MMU_RAM_L_REG_PHYS_TAG_L					GENMASK(15, 10)				 // Bits 15-10 of the physical address
#define	DSP_MMU_RAM_L_REG_PHYS_TAG_L_SHIFT				10

/* Global flush */
#define	DSP_MMU_GFLUSH_REG								MMIO32(DSP_MMU_BASE + 0x3C)
#define	DSP_MMU_GFLUSH_REG_GLOBAL_FLUSH					BIT(0)						 // Write 1 to flush all non-preserved TLB entries; cleared when done

/* Individual flush */
#define	DSP_MMU_FLUSH_ENTRY_REG							MMIO32(DSP_MMU_BASE + 0x40)
#define	DSP_MMU_FLUSH_ENTRY_REG_FLUSH_ENTRY				BIT(0)						 // Write 1 to flush one TLB entry; cleared when done

/* Read CAM MSB */
#define	DSP_MMU_READ_CAM_H_REG							MMIO32(DSP_MMU_BASE + 0x44)
#define	DSP_MMU_READ_CAM_H_REG_VA_TAG_H					GENMASK(1, 0)				 // Bits 23-22 of the DSP virtual address
#define	DSP_MMU_READ_CAM_H_REG_VA_TAG_H_SHIFT			0

/* Read CAM LSB */
#define	DSP_MMU_READ_CAM_L_REG							MMIO32(DSP_MMU_BASE + 0x48)
#define	DSP_MMU_READ_CAM_L_REG_SLST						GENMASK(1, 0)				 // Page size
#define	DSP_MMU_READ_CAM_L_REG_SLST_SHIFT				0
#define	DSP_MMU_READ_CAM_L_REG_SLST_SECTION				0x0
#define	DSP_MMU_READ_CAM_L_REG_SLST_LARGE_PAGE			0x1
#define	DSP_MMU_READ_CAM_L_REG_SLST_SMALL_PAGE			0x2
#define	DSP_MMU_READ_CAM_L_REG_SLST_TINY_PAGE			0x3
#define	DSP_MMU_READ_CAM_L_REG_VALID					BIT(2)						 // Valid
#define	DSP_MMU_READ_CAM_L_REG_PRESERVED				BIT(3)						 // Preserved
#define	DSP_MMU_READ_CAM_L_REG_VA_TAG_L					GENMASK(15, 4)				 // Bits 21-10 of the DSP virtual address
#define	DSP_MMU_READ_CAM_L_REG_VA_TAG_L_SHIFT			4

/* Read RAM MSB: bits 31-16 of the physical address */
#define	DSP_MMU_READ_RAM_H_REG							MMIO32(DSP_MMU_BASE + 0x4C)

/* Read RAM LSB */
#define	DSP_MMU_READ_RAM_L_REG							MMIO32(DSP_MMU_BASE + 0x50)
#define	DSP_MMU_READ_RAM_L_REG_AP						GENMASK(9, 8)				 // Access permission
#define	DSP_MMU_READ_RAM_L_REG_AP_SHIFT					8
#define	DSP_MMU_READ_RAM_L_REG_AP_NO_ACCESS				0x0
#define	DSP_MMU_READ_RAM_L_REG_AP_READ_ONLY				0x200
#define	DSP_MMU_READ_RAM_L_REG_AP_FULL_ACCESS			0x300
#define	DSP_MMU_READ_RAM_L_REG_PHYS_TAG_L				GENMASK(15, 10)				 // Bits 15-10 of the physical address
#define	DSP_MMU_READ_RAM_L_REG_PHYS_TAG_L_SHIFT			10


// JTAG
// JTAG identification code (SPRU671 section 16.1, SPRS197 Table 3-51)
#define	JTAG_BASE								0xFFFED400
/* Chip identification */
#define	JTAG_OMAP32_ID_0						MMIO32(JTAG_BASE + 0x00)

/* ID code */
#define	JTAG_IDCODE								MMIO32(JTAG_BASE + 0x04)
#define	JTAG_IDCODE_FIXED_LSB					BIT(0)						 // Fixed LSB
#define	JTAG_IDCODE_MANUFACTURER_IDENTITY		GENMASK(11, 1)				 // Manufacturer identity
#define	JTAG_IDCODE_MANUFACTURER_IDENTITY_SHIFT	1
#define	JTAG_IDCODE_MANUFACTURER_IDENTITY_TI	0x2E
#define	JTAG_IDCODE_PART_NUMBER					GENMASK(27, 12)				 // Part number
#define	JTAG_IDCODE_PART_NUMBER_SHIFT			12
#define	JTAG_IDCODE_PART_NUMBER_OMAP5910		0xB470000
#define	JTAG_IDCODE_PART_NUMBER_OMAP310			0xB574000
#define	JTAG_IDCODE_VERSION_NUMBER				GENMASK(31, 28)				 // Version number
#define	JTAG_IDCODE_VERSION_NUMBER_SHIFT		28


// DMA
// System DMA controller: 9 generic channels and the LCD channel (SPRU674 section 6)
#define	DMA_BASE							0xFFFED800
/* Channel source destination parameters */
#define	DMA_CSDP(n)							MMIO16(DMA_BASE + 0x00 + ((n) * 0x40))
#define	DMA_CSDP_DATA_TYPE					GENMASK(1, 0)							 // Type of the data moved in the channel
#define	DMA_CSDP_DATA_TYPE_SHIFT			0
#define	DMA_CSDP_DATA_TYPE_S8				0x0
#define	DMA_CSDP_DATA_TYPE_S16				0x1
#define	DMA_CSDP_DATA_TYPE_S32				0x2
#define	DMA_CSDP_SRC						GENMASK(5, 2)							 // Transfer source port
#define	DMA_CSDP_SRC_SHIFT					2
#define	DMA_CSDP_SRC_EMIFF					0x0
#define	DMA_CSDP_SRC_EMIFS					0x4
#define	DMA_CSDP_SRC_IMIF					0x8
#define	DMA_CSDP_SRC_TIPB					0xC
#define	DMA_CSDP_SRC_LOCAL					0x10
#define	DMA_CSDP_SRC_TIPB_MPUI				0x14
#define	DMA_CSDP_SRC_PACK					BIT(6)									 // Source packing
#define	DMA_CSDP_SRC_BURST_EN				GENMASK(8, 7)							 // Source burst enable
#define	DMA_CSDP_SRC_BURST_EN_SHIFT			7
#define	DMA_CSDP_SRC_BURST_EN_SINGLE		0x0
#define	DMA_CSDP_SRC_BURST_EN_BURST_4		0x100
#define	DMA_CSDP_DST						GENMASK(12, 9)							 // Transfer destination port
#define	DMA_CSDP_DST_SHIFT					9
#define	DMA_CSDP_DST_EMIFF					0x0
#define	DMA_CSDP_DST_EMIFS					0x200
#define	DMA_CSDP_DST_IMIF					0x400
#define	DMA_CSDP_DST_TIPB					0x600
#define	DMA_CSDP_DST_LOCAL					0x800
#define	DMA_CSDP_DST_TIPB_MPUI				0xA00
#define	DMA_CSDP_DST_PACK					BIT(13)									 // Destination packing
#define	DMA_CSDP_DST_BURST_EN				GENMASK(15, 14)							 // Destination burst enable
#define	DMA_CSDP_DST_BURST_EN_SHIFT			14
#define	DMA_CSDP_DST_BURST_EN_SINGLE		0x0
#define	DMA_CSDP_DST_BURST_EN_BURST_4		0x8000

/* Channel control */
#define	DMA_CCR(n)							MMIO16(DMA_BASE + 0x02 + ((n) * 0x40))
#define	DMA_CCR_SYNC						GENMASK(4, 0)							 // DMA request that triggers the transfer (SPRU674 Table 9)
#define	DMA_CCR_SYNC_SHIFT					0
#define	DMA_CCR_SYNC_NONE					0x0
#define	DMA_CCR_SYNC_MCSI1_TX				0x1
#define	DMA_CCR_SYNC_MCSI1_RX				0x2
#define	DMA_CCR_SYNC_I2C_RX					0x3
#define	DMA_CCR_SYNC_I2C_TX					0x4
#define	DMA_CCR_SYNC_EXT_DMA_REQ0			0x5
#define	DMA_CCR_SYNC_EXT_DMA_REQ1			0x6
#define	DMA_CCR_SYNC_MICROWIRE_TX			0x7
#define	DMA_CCR_SYNC_MCBSP1_TX				0x8
#define	DMA_CCR_SYNC_MCBSP1_RX				0x9
#define	DMA_CCR_SYNC_MCBSP3_TX				0xA
#define	DMA_CCR_SYNC_MCBSP3_RX				0xB
#define	DMA_CCR_SYNC_UART1_TX				0xC
#define	DMA_CCR_SYNC_UART1_RX				0xD
#define	DMA_CCR_SYNC_UART2_TX				0xE
#define	DMA_CCR_SYNC_UART2_RX				0xF
#define	DMA_CCR_SYNC_MCBSP2_TX				0x10
#define	DMA_CCR_SYNC_MCBSP2_RX				0x11
#define	DMA_CCR_SYNC_UART3_TX				0x12
#define	DMA_CCR_SYNC_UART3_RX				0x13
#define	DMA_CCR_SYNC_CAMERA_RX				0x14
#define	DMA_CCR_SYNC_MMC_TX					0x15
#define	DMA_CCR_SYNC_MMC_RX					0x16
#define	DMA_CCR_SYNC_USB_FUNC_RX0			0x1A
#define	DMA_CCR_SYNC_USB_FUNC_RX1			0x1B
#define	DMA_CCR_SYNC_USB_FUNC_RX2			0x1C
#define	DMA_CCR_SYNC_USB_FUNC_TX0			0x1D
#define	DMA_CCR_SYNC_USB_FUNC_TX1			0x1E
#define	DMA_CCR_SYNC_USB_FUNC_TX2			0x1F
#define	DMA_CCR_FS							BIT(5)									 // Frame synchronization
#define	DMA_CCR_FS_ELEMENT					0x0
#define	DMA_CCR_FS_FRAME					0x20
#define	DMA_CCR_PRIO						BIT(6)									 // Channel priority
#define	DMA_CCR_PRIO_LOW					0x0
#define	DMA_CCR_PRIO_HIGH					0x40
#define	DMA_CCR_EN							BIT(7)									 // Enable; cleared by the DMA when the transfer is accomplished
#define	DMA_CCR_AUTO_INIT					BIT(8)									 // Autoinitialization at the end of the transfer
#define	DMA_CCR_REPEAT						BIT(9)									 // Repetitive operations: reinitialize disregarding END_PROG
#define	DMA_CCR_END_PROG					BIT(11)									 // End of programming: allows autoinitialization when REPEAT = 0
#define	DMA_CCR_SRC_AMODE					GENMASK(13, 12)							 // Source addressing mode
#define	DMA_CCR_SRC_AMODE_SHIFT				12
#define	DMA_CCR_SRC_AMODE_CONSTANT			0x0
#define	DMA_CCR_SRC_AMODE_POST_INC			0x1000
#define	DMA_CCR_SRC_AMODE_SINGLE_INDEX		0x2000
#define	DMA_CCR_SRC_AMODE_DOUBLE_INDEX		0x3000
#define	DMA_CCR_DST_AMODE					GENMASK(15, 14)							 // Destination addressing mode
#define	DMA_CCR_DST_AMODE_SHIFT				14
#define	DMA_CCR_DST_AMODE_CONSTANT			0x0
#define	DMA_CCR_DST_AMODE_POST_INC			0x4000
#define	DMA_CCR_DST_AMODE_SINGLE_INDEX		0x8000
#define	DMA_CCR_DST_AMODE_DOUBLE_INDEX		0xC000

/* Channel interrupt control */
#define	DMA_CICR(n)							MMIO16(DMA_BASE + 0x04 + ((n) * 0x40))
#define	DMA_CICR_TOUT_IE					BIT(0)									 // Time-out interrupt enable
#define	DMA_CICR_DROP_IE					BIT(1)									 // Synchronization event drop interrupt enable
#define	DMA_CICR_HALF_IE					BIT(2)									 // Half frame interrupt enable
#define	DMA_CICR_FRAME_IE					BIT(3)									 // Frame interrupt enable
#define	DMA_CICR_LAST_IE					BIT(4)									 // Last frame interrupt enable
#define	DMA_CICR_BLOCK_IE					BIT(5)									 // End block interrupt enable

/* Channel status; cleared by an MPU read */
#define	DMA_CSR(n)							MMIO16(DMA_BASE + 0x06 + ((n) * 0x40))
#define	DMA_CSR_TOUT						BIT(0)									 // Time-out in the channel
#define	DMA_CSR_DROP						BIT(1)									 // Event drop
#define	DMA_CSR_HALF						BIT(2)									 // Half frame transferred
#define	DMA_CSR_FRAME						BIT(3)									 // Complete frame transferred
#define	DMA_CSR_LAST						BIT(4)									 // Transfer of the last frame started
#define	DMA_CSR_BLOCK						BIT(5)									 // End block
#define	DMA_CSR_SYNC						BIT(6)									 // DMA request made while the channel was in service
#define	DMA_CSR_ALT_STATUS					GENMASK(13, 7)							 // Status bits 6-0 of the channel that shares the interrupt (CH0 mirrors CH6)
#define	DMA_CSR_ALT_STATUS_SHIFT			7

/* Channel source starting address, lower bits */
#define	DMA_CSSA_L(n)						MMIO16(DMA_BASE + 0x08 + ((n) * 0x40))

/* Channel source starting address, upper bits */
#define	DMA_CSSA_U(n)						MMIO16(DMA_BASE + 0x0A + ((n) * 0x40))

/* Channel destination starting address, lower bits */
#define	DMA_CDSA_L(n)						MMIO16(DMA_BASE + 0x0C + ((n) * 0x40))

/* Channel destination starting address, upper bits */
#define	DMA_CDSA_U(n)						MMIO16(DMA_BASE + 0x0E + ((n) * 0x40))

/* Channel element number */
#define	DMA_CEN(n)							MMIO16(DMA_BASE + 0x10 + ((n) * 0x40))

/* Channel frame number */
#define	DMA_CFN(n)							MMIO16(DMA_BASE + 0x12 + ((n) * 0x40))

/* Channel frame index */
#define	DMA_CFI(n)							MMIO16(DMA_BASE + 0x14 + ((n) * 0x40))

/* Channel element index */
#define	DMA_CEI(n)							MMIO16(DMA_BASE + 0x16 + ((n) * 0x40))

/* Channel progress counter: 16 LSB of the last element/frame address */
#define	DMA_CPC(n)							MMIO16(DMA_BASE + 0x18 + ((n) * 0x40))

/* LCD control */
#define	DMA_LCD_CTRL						MMIO16(DMA_BASE + 0x300)
#define	DMA_LCD_CTRL_FRAME_MODE				BIT(0)									 // Frame mode of the LCD transfer
#define	DMA_LCD_CTRL_FRAME_MODE_ONE_BUFFER	0x0
#define	DMA_LCD_CTRL_FRAME_MODE_TWO_BUFFERS	0x1
#define	DMA_LCD_CTRL_FRAME_IT_IE			BIT(1)									 // End frame interrupt enable
#define	DMA_LCD_CTRL_BUS_ERROR_IT_IE		BIT(2)									 // Bus error interrupt enable
#define	DMA_LCD_CTRL_FRAME_1_IT_COND		BIT(3)									 // End of frame 1 interrupt detected
#define	DMA_LCD_CTRL_FRAME_2_IT_COND		BIT(4)									 // End of frame 2 interrupt detected
#define	DMA_LCD_CTRL_BUS_ERROR_IT_COND		BIT(5)									 // Bus error interrupt detected
#define	DMA_LCD_CTRL_LCD_SOURCE				BIT(6)									 // Memory source for the next LCD transfer
#define	DMA_LCD_CTRL_LCD_SOURCE_EMIFF		0x0
#define	DMA_LCD_CTRL_LCD_SOURCE_IMIF		0x40

/* LCD top address for frame buffer 1, lower bits; bit 0 reads 0 */
#define	DMA_LCD_TOP_F1_L					MMIO16(DMA_BASE + 0x302)

/* LCD top address for frame buffer 1, upper bits */
#define	DMA_LCD_TOP_F1_U					MMIO16(DMA_BASE + 0x304)

/* LCD bottom address for frame buffer 1, lower bits; bit 0 reads 0 */
#define	DMA_LCD_BOT_F1_L					MMIO16(DMA_BASE + 0x306)

/* LCD bottom address for frame buffer 1, upper bits */
#define	DMA_LCD_BOT_F1_U					MMIO16(DMA_BASE + 0x308)

/* LCD top address for frame buffer 2, lower bits; bit 0 reads 0 */
#define	DMA_LCD_TOP_F2_L					MMIO16(DMA_BASE + 0x30A)

/* LCD top address for frame buffer 2, upper bits */
#define	DMA_LCD_TOP_F2_U					MMIO16(DMA_BASE + 0x30C)

/* LCD bottom address for frame buffer 2, lower bits; bit 0 reads 0 */
#define	DMA_LCD_BOT_F2_L					MMIO16(DMA_BASE + 0x30E)

/* LCD bottom address for frame buffer 2, upper bits */
#define	DMA_LCD_BOT_F2_U					MMIO16(DMA_BASE + 0x310)

/* Global control */
#define	DMA_GCR								MMIO16(DMA_BASE + 0x400)
#define	DMA_GCR_FREE						BIT(2)									 // DMA reaction to the suspend signal
#define	DMA_GCR_FREE_SUSPEND				0x0
#define	DMA_GCR_FREE_RUN					0x4
#define	DMA_GCR_AUTOGATING_ON				BIT(3)									 // DMA clock autogating; must always be 1
