/* SPDX-License-Identifier: GPL-3.0-only */

#ifndef __CIPHERS_BAUDOT_H__
#define __CIPHERS_BAUDOT_H__

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
	BAUDOT_A     = 0b00011,
	BAUDOT_B     = 0b11001,
	BAUDOT_C     = 0b01110,
	BAUDOT_D     = 0b01001,
	BAUDOT_E     = 0b00001,
	BAUDOT_F     = 0b01101,
	BAUDOT_G     = 0b11010,
	BAUDOT_H     = 0b10100,
	BAUDOT_I     = 0b00110,
	BAUDOT_J     = 0b01011,
	BAUDOT_K     = 0b01111,
	BAUDOT_L     = 0b10010,
	BAUDOT_M     = 0b11100,
	BAUDOT_N     = 0b01100,
	BAUDOT_O     = 0b11000,
	BAUDOT_P     = 0b10110,
	BAUDOT_Q     = 0b10111,
	BAUDOT_R     = 0b01010,
	BAUDOT_S     = 0b00101,
	BAUDOT_T     = 0b10000,
	BAUDOT_U     = 0b00111,
	BAUDOT_V     = 0b11110,
	BAUDOT_W     = 0b10011,
	BAUDOT_X     = 0b11101,
	BAUDOT_Y     = 0b10101,
	BAUDOT_Z     = 0b10001,
	BAUDOT_1     = BAUDOT_A,
	BAUDOT_2     = BAUDOT_B,
	BAUDOT_3     = BAUDOT_C,
	BAUDOT_4     = BAUDOT_D,
	BAUDOT_5     = BAUDOT_E,
	BAUDOT_6     = BAUDOT_F,
	BAUDOT_7     = BAUDOT_G,
	BAUDOT_8     = BAUDOT_H,
	BAUDOT_9     = BAUDOT_I,
	BAUDOT_0     = BAUDOT_J,
	BAUDOT_FIGS  = 0b11011,
	BAUDOT_LTRS  = 0b11111,
	BAUDOT_SPACE = 0b00100
} baudot_t;

typedef enum {
	BAUDOT_MODE_LETTERS,
	BAUDOT_MODE_FIGURES
} baudot_mode_t;

baudot_t Baudot_Encode(char ascii, baudot_mode_t mode);
char Baudot_Decode(baudot_t baudot, baudot_mode_t mode);

#ifdef __cplusplus
}
#endif

#endif

