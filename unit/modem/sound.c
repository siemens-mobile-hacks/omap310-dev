#include <omap.h>
#include <stdio.h>
#include <stopwatch.h>
#include <uart.h>

#include "test.h"
#include "modem.h"

/* SX1 MMI diagram sheet 3: GPIO2 (OSC_EN) enables the oscillator Z3000 (18.359 MHz) on MCBSP1.CLKS. */
#define OSC_EN_BIT				BIT(2)
/* 18.359 MHz / 13 / 32 bits: 44.13 kHz. */
#define SAMPLE_CLKGDV			12
#define FRAME_BITS				32
#define DMA_CH					8
#define TONE_FRAMES				44
#define TONE_HZ					1000
#define TONE_MS					600
#define TONE_LEVEL				0x2000
#define SILENCE_MS				300

/* linux-on-sx1 include/arch/sx1/ipc_sound.h and doc/sx1.ipc.ods: group 0, the arguments are 16-bit words. */
enum sound_command {
	SOUND_VOLUME_UPDATE = 0,
	SOUND_SET_AUDIO_DEVICE = 1,
	SOUND_DAC_OPEN_DEFAULT = 3,
	SOUND_DAC_CLOSE = 4,
};

#define SOUND_GROUP_DAC				0
#define SOUND_DEVICE_LOUDSPEAKER	0
#define SOUND_DEVICE_HEADSET		4
#define SOUND_RATE_44100			7
#define SOUND_VOLUME_MIDDLE			4
#define SOUND_VOLUME_LOUDER			5
#define SOUND_VOLUME_MAX			9

static volatile int16_t tone[TONE_FRAMES][2] __attribute__((aligned(16)));

static void sleep_ms(uint32_t duration_ms) {
	stopwatch_t start = stopwatch_get();

	while (stopwatch_elapsed_ms(start) < duration_ms);
}

static bool sound_request(enum sound_command command, uint32_t arguments, uint8_t first, uint8_t second) {
	const uint8_t request[] = { 0, SOUND_GROUP_DAC, command, 0, arguments * 2, 0, first, 0, second, 0 };
	const uint8_t expected[] = { 1, SOUND_GROUP_DAC, command, 0, 0, 0 };

	return ipc_has_reply(SOUND_DLCI, request, IPC_HEADER_SIZE + arguments * 2, expected, sizeof(expected));
}

static void tone_set_level(int16_t level) {
	for (int i = 0; i < TONE_FRAMES; i++) {
		int16_t sample = i < TONE_FRAMES / 2 ? level : -level;
		tone[i][0] = sample;
		tone[i][1] = sample;
	}
}

/* SPRU674 Table 9: McBSP1 transmit requests are number 8. AUTO_INIT and REPEAT play the tone period endlessly. */
static void stream_start(void) {
	uint32_t source = (uint32_t) tone;
	uint32_t destination = (uint32_t) &MCBSP_DXR1(MCBSP1_BASE);

	GPIO_DATA_OUTPUT_REG |= OSC_EN_BIT;
	GPIO_DIRECTION_CONTROL_REG &= ~OSC_EN_BIT;

	MCBSP_SPCR1(MCBSP1_BASE) = 0;
	MCBSP_SPCR2(MCBSP1_BASE) = 0;
	MCBSP_PCR0(MCBSP1_BASE) = MCBSP_PCR0_FSXM_INTERNAL | MCBSP_PCR0_CLKXM_INTERNAL | MCBSP_PCR0_FSXP |
		MCBSP_PCR0_CLKXP;
	MCBSP_XCR1(MCBSP1_BASE) = MCBSP_XCR1_XWDLEN1_BITS_16 | (1 << MCBSP_XCR1_XFRLEN1_SHIFT);
	MCBSP_XCR2(MCBSP1_BASE) = 0;
	MCBSP_SRGR1(MCBSP1_BASE) = ((FRAME_BITS / 2 - 1) << MCBSP_SRGR1_FWID_SHIFT) | SAMPLE_CLKGDV;
	MCBSP_SRGR2(MCBSP1_BASE) = MCBSP_SRGR2_CLKSM_CLKS | MCBSP_SRGR2_FSGM | (FRAME_BITS - 1);

	DMA_CSDP(DMA_CH) = DMA_CSDP_DATA_TYPE_S16 | DMA_CSDP_SRC_EMIFF | DMA_CSDP_DST_TIPB_MPUI;
	DMA_CSSA_L(DMA_CH) = source;
	DMA_CSSA_U(DMA_CH) = source >> 16;
	DMA_CDSA_L(DMA_CH) = destination;
	DMA_CDSA_U(DMA_CH) = destination >> 16;
	DMA_CEN(DMA_CH) = TONE_FRAMES * 2;
	DMA_CFN(DMA_CH) = 1;
	DMA_CICR(DMA_CH) = 0;
	DMA_CCR(DMA_CH) = DMA_CCR_SYNC_MCBSP1_TX | DMA_CCR_SRC_AMODE_POST_INC | DMA_CCR_AUTO_INIT | DMA_CCR_REPEAT |
		DMA_CCR_EN;

	MCBSP_SPCR2(MCBSP1_BASE) = MCBSP_SPCR2_XINTM_XSYNCERR | MCBSP_SPCR2_GRST;
	MCBSP_SPCR2(MCBSP1_BASE) |= MCBSP_SPCR2_XRST;
	MCBSP_SPCR2(MCBSP1_BASE) |= MCBSP_SPCR2_FRST;
}

static void stream_stop(void) {
	DMA_CCR(DMA_CH) = 0;
	MCBSP_SPCR2(MCBSP1_BASE) = 0;
	MCBSP_PCR0(MCBSP1_BASE) = 0;
	GPIO_DATA_OUTPUT_REG &= ~OSC_EN_BIT;
}

static void play_tone(void) {
	tone_set_level(TONE_LEVEL);
	sleep_ms(TONE_MS);
	tone_set_level(0);
	printf("# HOST-CMD: AUDIO_TONE hz=%u rate=48000 ms=%u\n", TONE_HZ, TONE_MS);
	sleep_ms(SILENCE_MS);
}

/*
 * The runner checks the sound that the modem lets through to the speaker. The volumes come from the audio profiles of
 * the modem firmware, one code of the power supply ASIC is 1.5 dB: loudspeaker 0x90 and 0x8D, handset 0x99. The modem
 * ignores SetAudioDevice for a headset that is not connected.
 */
static void test_dac(void) {
	test_category("DAC");
	test_check("SetAudioDevice", sound_request(SOUND_SET_AUDIO_DEVICE, 1, SOUND_DEVICE_LOUDSPEAKER, 0));
	stream_start();
	test_check("DacOpenDefault", sound_request(SOUND_DAC_OPEN_DEFAULT, 2, SOUND_RATE_44100, SOUND_VOLUME_MIDDLE));
	play_tone();
	test_check("VolumeUpdate", sound_request(SOUND_VOLUME_UPDATE, 1, SOUND_VOLUME_LOUDER, 0));
	play_tone();
	printf("# HOST-CMD: AUDIO_GAIN min_db=4 max_db=5\n");

	test_check("DacClose", sound_request(SOUND_DAC_CLOSE, 0, 0, 0));
	tone_set_level(TONE_LEVEL);
	sleep_ms(TONE_MS);
	tone_set_level(0);
	sleep_ms(SILENCE_MS);

	test_check("missing headset", sound_request(SOUND_SET_AUDIO_DEVICE, 1, SOUND_DEVICE_HEADSET, 0));
	test_check("handset DacOpen", sound_request(SOUND_DAC_OPEN_DEFAULT, 2, SOUND_RATE_44100, SOUND_VOLUME_MIDDLE));
	play_tone();
	printf("# HOST-CMD: AUDIO_GAIN min_db=-18.5 max_db=-17.5\n");
	test_check("last DacClose", sound_request(SOUND_DAC_CLOSE, 0, 0, 0));
	stream_stop();
}

/* From level 4 to 9 the headset goes from 0xA2 to 0x93, 22.5 dB; the loudspeaker takes 18 dB and the handset 7.5 dB. */
static void test_headset(void) {
	test_category("Headset");
	at("AT^SACD=3");
	test_set_accessory("headset-stereo");
	test_check("plugged", wait_for_urc("^SACD: 3,31,1\r\n"));
	stream_start();
	test_check("SetAudioDevice", sound_request(SOUND_SET_AUDIO_DEVICE, 1, SOUND_DEVICE_HEADSET, 0));
	test_check("DacOpenDefault", sound_request(SOUND_DAC_OPEN_DEFAULT, 2, SOUND_RATE_44100, SOUND_VOLUME_MIDDLE));
	play_tone();
	test_check("VolumeUpdate", sound_request(SOUND_VOLUME_UPDATE, 1, SOUND_VOLUME_MAX, 0));
	play_tone();
	printf("# HOST-CMD: AUDIO_GAIN min_db=22 max_db=23\n");
	test_check("DacClose", sound_request(SOUND_DAC_CLOSE, 0, 0, 0));
	stream_stop();
}

int main(void) {
	test_start("Modem sound test");
	uart_select_pads();
	uart_init(UART, BAUD_RATE);
	test_check("DLCI 0 opens", cmux_open(0));
	test_check("AT DLCI opens", cmux_open(AT_DLCI));
	test_check("sound DLCI opens", cmux_open(SOUND_DLCI));
	DSP_CLKM_DSP_IDLECT2 |= DSP_CLKM_DSP_IDLECT2_EN_XORPCK;
	DSP_CLKM_DSP_RSTCT2 |= DSP_CLKM_DSP_RSTCT2_PER_EN;
	test_dac();
	test_headset();
	return test_finish();
}
