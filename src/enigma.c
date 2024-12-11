/* SPDX-License-Identifier: GPL-3.0-only */

//#include <ciphers/enigma.h>
#include "../include/ciphers/enigma.h"
#include <string.h>
#include <ctype.h>

char Enigma_ProcessLetter(enigma_t* device, char c);
int Enigma_StepRotor(enigma_t* device, int rotor);

void Enigma_Init(enigma_t* device) {
	memset(device, 0, sizeof(enigma_t));
	device->rotors[0] = &enigma_rotor_i;
	device->rotors[1] = &enigma_rotor_ii;
	device->rotors[2] = &enigma_rotor_iii;
	device->reflector = &enigma_reflector_ukw_b;
}

void Enigma_ProcessMessage(enigma_t* device, const char* message, char* output, size_t output_size) {
	int n = 0;
	for (size_t i = 0; i < strlen(message) && i < output_size-1; ++i) {
		char c = toupper(message[i]);
		if (c >= 'A' && c <= 'Z') {
			c = Enigma_ProcessLetter(device, c);
			if (i != 0 && c != 0 && i%5 == 0) {
				output[n++] = ' ';
			}
			output[n++] = c;
		}
	}
	output[n] = 0;
}

char Engima_ProcessLetter(enigma_t* device, char c) {
	return c;
}

int Enigma_StepRotor(enigma_t* device, int rotor) {
	int at_notch = device->rotor_positions[rotor] == (device->rotors[rotor]->notches[0] - 'A') || device->rotor_positions[rotor] == (device->rotors[rotor]->notches[1] - 'A');
	device->rotor_positions[rotor] = (device->rotor_positions[rotor] + 1) % 26;
	return at_notch;
}

