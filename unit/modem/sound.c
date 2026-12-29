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

/* SX1 MMI diagram sheet 3: M_PCM_SYNC of the modem reaches GPIO0. */
#define PCM_SYNC_BIT			BIT(0)
#define PCM_BLOCK_WORDS			160
#define PCM_BLOCK_US			20000
#define PCM_CLKGDV				15
#define PCM_TIMEOUT_MS			100
#define PCM_TIMING_BLOCKS		10
/* One period of 16 words at 8 kHz. */
#define PCM_TONE_WORDS			16
#define PCM_TONE_HZ				500
#define PCM_PLAY_BLOCKS			60
/* The modem firmware switches the amplifiers of the voice path on 66 TDMA frames of 60/13 ms after PcmPlay. */
#define PCM_PLAY_TONE_MS		900
#define PCM_RECORD_TONE_MS		1500
#define PCM_RECORD_BLOCKS		50
#define PCM_RECORD_SETTLE_BLOCKS 15
#define PCM_RECORD_MIN_LEVEL	1000
#define PCM_RECORD_MAX_ERROR	100

/* linux-on-sx1 include/arch/sx1/ipc_sound.h and doc/sx1.ipc.ods: group 0, the arguments are 16-bit words. */
enum sound_command {
	SOUND_VOLUME_UPDATE = 0,
	SOUND_SET_AUDIO_DEVICE = 1,
	SOUND_DAC_OPEN_DEFAULT = 3,
	SOUND_DAC_CLOSE = 4,
};

enum sound_group {
	SOUND_GROUP_DAC = 0,
	SOUND_GROUP_PCM = 1,
};

enum pcm_command {
	PCM_PLAY = 0,
	PCM_RECORD = 1,
	PCM_CLOSE = 2,
};

#define PCM_ROUTE_DOWNLINK			1
#define SOUND_DEVICE_LOUDSPEAKER	0
#define SOUND_DEVICE_HANDSET		3
#define SOUND_DEVICE_HEADSET		4
#define SOUND_RATE_44100			7
#define SOUND_VOLUME_MIDDLE			4
#define SOUND_VOLUME_LOUDER			5
#define SOUND_VOLUME_MAX			9

static volatile int16_t tone[TONE_FRAMES][2] __attribute__((aligned(16)));
static int16_t recording[PCM_RECORD_BLOCKS * PCM_BLOCK_WORDS];

static void sleep_ms(uint32_t duration_ms) {
	stopwatch_t start = stopwatch_get();

	while (stopwatch_elapsed_ms(start) < duration_ms);
}

static bool group_request(enum sound_group group, uint8_t command, uint32_t arguments, uint8_t first, uint8_t second) {
	const uint8_t request[] = { 0, group, command, 0, arguments * 2, 0, first, 0, second, 0 };
	const uint8_t expected[] = { 1, group, command, 0, 0, 0 };

	return ipc_has_reply(SOUND_DLCI, request, IPC_HEADER_SIZE + arguments * 2, expected, sizeof(expected));
}

static bool sound_request(enum sound_command command, uint32_t arguments, uint8_t first, uint8_t second) {
	return group_request(SOUND_GROUP_DAC, command, arguments, first, second);
}

static bool pcm_request(enum pcm_command command, uint32_t arguments, uint8_t first) {
	return group_request(SOUND_GROUP_PCM, command, arguments, first, 0);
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

/* SPRU592E section 6.6: McBSP2 is the SPI master of the modem. The board crosses its data pads. */
static void pcm_port_open(void) {
	uint32_t data_pads = CONFIG_FUNC_MUX_CTRL_C_CONF_MCBSP2_DIN_R | CONFIG_FUNC_MUX_CTRL_C_CONF_MCBSP2_DOUT_R;

	CONFIG_FUNC_MUX_CTRL_C = (CONFIG_FUNC_MUX_CTRL_C & ~data_pads) |
		(1 << CONFIG_FUNC_MUX_CTRL_C_CONF_MCBSP2_DIN_R_SHIFT) | (1 << CONFIG_FUNC_MUX_CTRL_C_CONF_MCBSP2_DOUT_R_SHIFT);
	GPIO_DIRECTION_CONTROL_REG |= PCM_SYNC_BIT;

	MCBSP_SPCR2(MCBSP2_BASE) = 0;
	MCBSP_SPCR1(MCBSP2_BASE) = MCBSP_SPCR1_CLKSTP_NO_DELAY;
	MCBSP_PCR0(MCBSP2_BASE) = MCBSP_PCR0_FSXM_INTERNAL | MCBSP_PCR0_CLKXM_INTERNAL | MCBSP_PCR0_FSXP;
	MCBSP_XCR1(MCBSP2_BASE) = MCBSP_XCR1_XWDLEN1_BITS_16;
	MCBSP_XCR2(MCBSP2_BASE) = 1 << MCBSP_XCR2_XDATDLY_SHIFT;
	MCBSP_RCR1(MCBSP2_BASE) = MCBSP_RCR1_RWDLEN1_BITS_16;
	MCBSP_RCR2(MCBSP2_BASE) = 1 << MCBSP_RCR2_RDATDLY_SHIFT;
	MCBSP_SRGR1(MCBSP2_BASE) = PCM_CLKGDV;
	MCBSP_SRGR2(MCBSP2_BASE) = MCBSP_SRGR2_CLKSM_INTERNAL;
	MCBSP_SPCR2(MCBSP2_BASE) = MCBSP_SPCR2_GRST;
	MCBSP_SPCR1(MCBSP2_BASE) |= MCBSP_SPCR1_RRST;
	MCBSP_SPCR2(MCBSP2_BASE) |= MCBSP_SPCR2_XRST;
}

static void pcm_port_close(void) {
	MCBSP_SPCR1(MCBSP2_BASE) = 0;
	MCBSP_SPCR2(MCBSP2_BASE) = 0;
	MCBSP_PCR0(MCBSP2_BASE) = 0;
}

static bool pcm_is_sync_high(void) {
	return GPIO_DATA_INPUT_REG & PCM_SYNC_BIT;
}

static bool pcm_wait_for_sync(bool is_high) {
	stopwatch_t start = stopwatch_get();

	while (pcm_is_sync_high() != is_high) {
		if (stopwatch_elapsed_ms(start) > PCM_TIMEOUT_MS)
			return false;
	}
	return true;
}

static bool pcm_exchange_word(uint16_t value, int16_t *reply) {
	stopwatch_t start = stopwatch_get();

	MCBSP_DXR1(MCBSP2_BASE) = value;
	while (!(MCBSP_SPCR1(MCBSP2_BASE) & MCBSP_SPCR1_RRDY)) {
		if (stopwatch_elapsed_ms(start) > PCM_TIMEOUT_MS)
			return false;
	}
	*reply = MCBSP_DRR1(MCBSP2_BASE);
	return true;
}

static bool pcm_play_block(int16_t level) {
	int16_t ignored;

	if (!pcm_wait_for_sync(true))
		return false;
	for (int i = 0; i < PCM_BLOCK_WORDS; i++) {
		if (!pcm_exchange_word(i % PCM_TONE_WORDS < PCM_TONE_WORDS / 2 ? level : -level, &ignored))
			return false;
	}
	return true;
}

/* The last word of a block takes PCM_SYNC low. */
static bool pcm_record_blocks(int16_t *samples, uint32_t count) {
	for (uint32_t block = 0; block < count; block++) {
		if (!pcm_wait_for_sync(true))
			return false;
		for (int i = 0; i < PCM_BLOCK_WORDS; i++) {
			if (!pcm_exchange_word(0, &samples[block * PCM_BLOCK_WORDS + i]))
				return false;
		}
		if (pcm_is_sync_high())
			return false;
	}
	return true;
}

/* The samples of a tone without a gap or a jump repeat with the opposite sign after half a period. */
static uint32_t count_tone_errors(const int16_t *samples, uint32_t count) {
	uint32_t errors = 0;

	for (uint32_t i = 0; i + PCM_TONE_WORDS / 2 < count; i++) {
		int sum = samples[i] + samples[i + PCM_TONE_WORDS / 2];
		if (sum > PCM_RECORD_MAX_ERROR || sum < -PCM_RECORD_MAX_ERROR)
			errors++;
	}
	return errors;
}

static int16_t get_peak(const int16_t *samples, uint32_t count) {
	int16_t peak = 0;

	for (uint32_t i = 0; i < count; i++) {
		if (samples[i] > peak)
			peak = samples[i];
	}
	return peak;
}

static void test_pcm_record(void) {
	const uint32_t settle_words = PCM_RECORD_SETTLE_BLOCKS * PCM_BLOCK_WORDS;
	const int16_t *tone_samples = recording + settle_words;
	const uint32_t tone_words = PCM_RECORD_BLOCKS * PCM_BLOCK_WORDS - settle_words;

	test_category("PCM record");
	pcm_port_open();
	test_check("sync is low before PcmRecord", !pcm_is_sync_high());
	printf("# HOST-CMD: AUDIO_PLAY hz=%u ms=%u db=0\n", PCM_TONE_HZ, PCM_RECORD_TONE_MS);
	test_check("PcmRecord", pcm_request(PCM_RECORD, 0, 0));
	test_check("the first blocks", pcm_record_blocks(recording, 2) && pcm_wait_for_sync(true));

	stopwatch_t start = stopwatch_get();
	test_check("each block ends the sync pulse",
		pcm_record_blocks(recording, PCM_TIMING_BLOCKS) && pcm_wait_for_sync(true));
	uint32_t elapsed_us = stopwatch_elapsed_us(start);
	uint32_t expected_us = PCM_TIMING_BLOCKS * PCM_BLOCK_US;
	printf("# %u blocks in %u us\n", PCM_TIMING_BLOCKS, (unsigned) elapsed_us);
	test_check("a block every 20 ms", elapsed_us > expected_us * 99 / 100 && elapsed_us < expected_us * 101 / 100);

	test_check("recording", pcm_record_blocks(recording, PCM_RECORD_BLOCKS));
	int16_t peak = get_peak(tone_samples, tone_words);
	uint32_t errors = count_tone_errors(tone_samples, tone_words);
	printf("# peak %d, %u jumps in %u words\n", peak, (unsigned) errors, (unsigned) tone_words);
	test_check("the microphone tone is recorded", peak > PCM_RECORD_MIN_LEVEL);
	test_eq_u32("the tone has no jumps", 0, errors);

	test_check("PcmClose", pcm_request(PCM_CLOSE, 0, 0));
	test_check("sync is low after PcmClose", !pcm_is_sync_high());
	pcm_port_close();
}

static void play_pcm_tone(void) {
	bool is_played = true;

	test_check("PcmPlay", pcm_request(PCM_PLAY, 1, PCM_ROUTE_DOWNLINK));
	test_check("first block", pcm_play_block(TONE_LEVEL));
	test_check("the modem asks for the second block at once", pcm_is_sync_high());
	for (int i = 1; i < PCM_PLAY_BLOCKS && is_played; i++)
		is_played = pcm_play_block(TONE_LEVEL);
	test_check("tone blocks", is_played);
	test_check("PcmClose", pcm_request(PCM_CLOSE, 0, 0));
	printf("# HOST-CMD: AUDIO_TONE hz=%u rate=48000 ms=%u\n", PCM_TONE_HZ, PCM_PLAY_TONE_MS);
	sleep_ms(SILENCE_MS);
}

/* The voice volumes at the middle level are 0x98 for the handset and 0x8F for the loudspeaker: 13.5 dB. */
static void test_pcm_play(void) {
	test_category("PCM play");
	pcm_port_open();
	test_check("handset", sound_request(SOUND_SET_AUDIO_DEVICE, 1, SOUND_DEVICE_HANDSET, 0));
	play_pcm_tone();
	test_check("loudspeaker", sound_request(SOUND_SET_AUDIO_DEVICE, 1, SOUND_DEVICE_LOUDSPEAKER, 0));
	play_pcm_tone();
	printf("# HOST-CMD: AUDIO_GAIN min_db=13 max_db=14\n");
	pcm_port_close();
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
	test_pcm_record();
	test_pcm_play();
	return test_finish();
}
