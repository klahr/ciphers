/* SPDX-License-Identifier: GPL-3.0-only */

#include "ciphers/enigma.h"
#include <string.h>
#include <ctype.h>

static const char* alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

char Enigma_ProcessLetter(enigma_t* device, char c);
int Enigma_StepRotor(enigma_t* device, int rotor_position);
int Enigma_IsAtNotch(enigma_t* device, int rotor_position);
char Enigma_ProcessRotor(enigma_t* device, char c, int rotor_position);
int Enigma_FindIndex(enigma_t* device, char c, int rotor_position);

void Enigma_Init(enigma_t* device) {
	memset(device, 0, sizeof(enigma_t));
	device->rotors[0] = &enigma_rotor_i;
	device->rotors[1] = &enigma_rotor_ii;
	device->rotors[2] = &enigma_rotor_iii;
	device->reflector = &enigma_reflector_ukw_b;
}

void Enigma_ProcessMessage(enigma_t* device, const char* message, char* output, size_t output_size) {
	size_t n = 0;
	for (size_t i = 0; i < strlen(message) && n < output_size-1; ++i) {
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

char Enigma_ProcessLetter(enigma_t* device, char c) {
	char l = c;
	int step = 1;
	int num_rotors;
	for (num_rotors = 0; num_rotors < 5; ++num_rotors) {
		if (device->rotors[num_rotors] == NULL) {
			break;
		}
	}

	for (int i = num_rotors-1; i >= 0; --i) {
		if (Enigma_IsAtNotch(device, i)) {
			step = 1;
		}
		if (step != 0) {
			step = Enigma_StepRotor(device, i);
		}
	}

	for (int i = num_rotors-1; i >= 0; --i) {
		l = Enigma_ProcessRotor(device, l, i);
	}

	l = (*device->reflector)[l - 'A'];

	// TODO: Process reverse.

	return l;
}

int Enigma_FindIndex(enigma_t* device, char c, int rotor_position) {
	for (int i = 0; i < 26; ++i) {
		if (device->rotors[rotor_position]->wiring[i] == c) {
			return i;
		}
	}
	return -1;
}

char Enigma_ProcessRotor(enigma_t* device, char c, int rotor_position) {
	int entryIndex = (c - 'A' + device->rotor_positions[rotor_position] - device->ring_positions[rotor_position]) % 26;
	char entry = device->rotors[rotor_position]->wiring[entryIndex];
	int exitIndex = entry - 'A' - rotor_position;
	if (exitIndex < 0) {
		exitIndex += 26;
	}
	char exit = alphabet[exitIndex];
	return exit;
}

int Enigma_StepRotor(enigma_t* device, int rotor_position) {
	int at_notch = device->rotor_positions[rotor_position] == (device->rotors[rotor_position]->notches[0] - 'A') || device->rotor_positions[rotor_position] == (device->rotors[rotor_position]->notches[1] - 'A');
	device->rotor_positions[rotor_position] = (device->rotor_positions[rotor_position] + 1) % 26;
	return at_notch;
}

int Enigma_IsAtNotch(enigma_t* device, int rotor) {
	char n = alphabet[device->rotor_positions[rotor]];
	enigma_rotor_t* r = device->rotors[rotor];
	return n == (r->notches[0] - 'A') || n == (r->notches[1] - 'A');
}

