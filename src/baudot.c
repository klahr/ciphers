/* SPDX-License-Identifier: GPL-3.0-only */

#include "ciphers/baudot.h"

baudot_t Baudot_Encode(char ascii, baudot_mode_t mode) {
	if (ascii >= 'a' && ascii <= 'z') {
		ascii -= 32;
	}

	if (mode == BAUDOT_MODE_LETTERS) {
		switch (ascii) {
			case 'A': return BAUDOT_A;
			case 'B': return BAUDOT_B;
			case 'C': return BAUDOT_C;
			case 'D': return BAUDOT_D;
			case 'E': return BAUDOT_E;
			case 'F': return BAUDOT_F;
			case 'G': return BAUDOT_G;
			case 'H': return BAUDOT_H;
			case 'I': return BAUDOT_I;
			case 'J': return BAUDOT_J;
			case 'K': return BAUDOT_K;
			case 'L': return BAUDOT_L;
			case 'M': return BAUDOT_M;
			case 'N': return BAUDOT_N;
			case 'O': return BAUDOT_O;
			case 'P': return BAUDOT_P;
			case 'Q': return BAUDOT_Q;
			case 'R': return BAUDOT_R;
			case 'S': return BAUDOT_S;
			case 'T': return BAUDOT_T;
			case 'U': return BAUDOT_U;
			case 'V': return BAUDOT_V;
			case 'W': return BAUDOT_W;
			case 'X': return BAUDOT_X;
			case 'Y': return BAUDOT_Y;
			case 'Z': return BAUDOT_Z;
			case ' ': return BAUDOT_SPACE;
		}
	} else if (mode == BAUDOT_MODE_FIGURES) {
		switch (ascii) {
			case '1': return BAUDOT_1;
			case '2': return BAUDOT_2;
			case '3': return BAUDOT_3;
			case '4': return BAUDOT_4;
			case '5': return BAUDOT_5;
			case '6': return BAUDOT_6;
			case '7': return BAUDOT_7;
			case '8': return BAUDOT_8;
			case '9': return BAUDOT_9;
			case '0': return BAUDOT_0;
			case ' ': return BAUDOT_SPACE;
		}
	}
	return -1;
}

char Baudot_Decode(baudot_t baudot, baudot_mode_t mode) {
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wswitch"

	switch (baudot) {
		case BAUDOT_SPACE: return ' ';
		case BAUDOT_LTRS: return '^';
		case BAUDOT_FIGS: return '_';
	}

	if (mode == BAUDOT_MODE_LETTERS) {
		switch (baudot) {
			case BAUDOT_A: return 'A';
			case BAUDOT_B: return 'B';
			case BAUDOT_C: return 'C';
			case BAUDOT_D: return 'D';
			case BAUDOT_E: return 'E';
			case BAUDOT_F: return 'F';
			case BAUDOT_G: return 'G';
			case BAUDOT_H: return 'H';
			case BAUDOT_I: return 'I';
			case BAUDOT_J: return 'J';
			case BAUDOT_K: return 'K';
			case BAUDOT_L: return 'L';
			case BAUDOT_M: return 'M';
			case BAUDOT_N: return 'N';
			case BAUDOT_O: return 'O';
			case BAUDOT_P: return 'P';
			case BAUDOT_Q: return 'Q';
			case BAUDOT_R: return 'R';
			case BAUDOT_S: return 'S';
			case BAUDOT_T: return 'T';
			case BAUDOT_U: return 'U';
			case BAUDOT_V: return 'V';
			case BAUDOT_W: return 'W';
			case BAUDOT_X: return 'X';
			case BAUDOT_Y: return 'Y';
			case BAUDOT_Z: return 'Z';
		}
	} else if (mode == BAUDOT_MODE_FIGURES) {
		switch (baudot) {
			case BAUDOT_1: return '1';
			case BAUDOT_2: return '2';
			case BAUDOT_3: return '3';
			case BAUDOT_4: return '4';
			case BAUDOT_5: return '5';
			case BAUDOT_6: return '6';
			case BAUDOT_7: return '7';
			case BAUDOT_8: return '8';
			case BAUDOT_9: return '9';
			case BAUDOT_0: return '0';
		}
	}
	return '?';
#pragma GCC diagnostic pop
}

