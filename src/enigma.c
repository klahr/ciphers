/* SPDX-License-Identifier: GPL-3.0-only */

#include "ciphers/enigma.h"
#include <string.h>
#include <ctype.h>

static const char* alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

char Enigma_ProcessLetter(enigma_t* device, char c);
int Enigma_StepRotor(enigma_t* device, int rotor_index);
int Enigma_IsAtNotch(enigma_t* device, int rotor_index);
char Enigma_ProcessRotor(enigma_t* device, char c, int rotor_index);
char Enigma_ProcessRotorReverse(enigma_t* device, char c, int rotor_index);
int Enigma_FindIndex(enigma_t* device, char c, int rotor_index);
char Enigma_PlugboardResolve(enigma_t* device, char c);

void Enigma_Init(enigma_t* device) {
	memset(device, 0, sizeof(enigma_t));
	device->rotors[0] = &enigma_rotor_i;
	device->rotors[1] = &enigma_rotor_ii;
	device->rotors[2] = &enigma_rotor_iii;
	device->reflector = &enigma_reflector_ukw_b;
	device->double_stepping = 1;
	for (size_t i = 0; i < sizeof(device->ring_positions)/sizeof(device->ring_positions[0]); ++i) {
		device->ring_positions[i] = 1;
	}
}

void Enigma_SetRotor(enigma_t* device, int rotor_index, enigma_rotor_t* rotor, char position, int ring_setting) {
	device->rotors[rotor_index] = rotor;
	device->rotor_positions[rotor_index] = toupper(position) - 'A';
	device->ring_positions[rotor_index] = ring_setting;
}

void Enigma_SetReflector(enigma_t* device, enigma_reflector_t* reflector) {
	device->reflector = reflector;
}

void Enigma_SetPlugboardConnections(enigma_t* device, const char* connections) {
	size_t pc = 0;
	for (size_t i = 0; i < strlen(connections) && pc < 20; ++i) {
		char c = toupper(connections[i]);
		if (c >= 'A' && c <= 'Z') {
			device->plugboard_connection_pairs[pc++] = c;
		}
	}
}

void Enigma_ProcessMessage(enigma_t* device, const char* message, char* output, size_t output_size) {
	size_t n = 0;
	size_t l = 0;
	for (size_t i = 0; i < strlen(message) && n < output_size-1; ++i) {
		char c = toupper(message[i]);
		if (c >= 'A' && c <= 'Z') {
			c = Enigma_ProcessLetter(device, c);
			if (l != 0 && c != 0 && l%5 == 0) {
				output[n++] = ' ';
			}
			++l;
			output[n++] = c;
		}
	}
	output[n] = 0;
}

char Enigma_ProcessLetter(enigma_t* device, char c) {
	char l = Enigma_PlugboardResolve(device, c);
	int step = 1;
	int num_rotors;
	for (num_rotors = 0; num_rotors < 5; ++num_rotors) {
		if (device->rotors[num_rotors] == NULL) {
			break;
		}
	}

	for (int i = num_rotors-1; i >= 0; --i) {
		if (device->double_stepping && Enigma_IsAtNotch(device, i)) {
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

	for (int i = 0; i < num_rotors; ++i) {
		l = Enigma_ProcessRotorReverse(device, l, i);
	}

	return Enigma_PlugboardResolve(device, l);;
}

int Enigma_FindIndex(enigma_t* device, char c, int rotor_index) {
	for (int i = 0; i < 26; ++i) {
		if (device->rotors[rotor_index]->wiring[i] == c) {
			return i;
		}
	}
	return -1;
}

int Enigma_RotorPosition(enigma_t* device, int rotor_index) {
	int p = device->rotor_positions[rotor_index] - device->ring_positions[rotor_index] + 1;
	if (p >= 26) {
		p -= 26;
	} else if (p < 0) {
		p += 26;
	}
	return p;
}

char Enigma_ProcessRotor(enigma_t* device, char c, int rotor_index) {
	int entry_index = c - 'A' + Enigma_RotorPosition(device, rotor_index);
	if (entry_index >= 26) {
		entry_index -= 26;
	}
	char entry = device->rotors[rotor_index]->wiring[entry_index];
	int exit_index = entry - 'A' - Enigma_RotorPosition(device, rotor_index);
	if (exit_index < 0) {
		exit_index += 26;
	}
	char exit = alphabet[exit_index];
	return exit;
}

char Enigma_ProcessRotorReverse(enigma_t* device, char c, int rotor_index) {
	int entry_index = c - 'A' + Enigma_RotorPosition(device, rotor_index);
	if (entry_index >= 26) {
		entry_index -= 26;
	}
	char entry = alphabet[entry_index];
	int exit_index = Enigma_FindIndex(device, entry, rotor_index) - Enigma_RotorPosition(device, rotor_index);
	if (exit_index < 0) {
		exit_index += 26;
	}
	char exit = alphabet[exit_index];
	return exit;
}

int Enigma_StepRotor(enigma_t* device, int rotor_index) {
	int at_notch = device->rotor_positions[rotor_index] == (device->rotors[rotor_index]->notches[0] - 'A') || device->rotor_positions[rotor_index] == (device->rotors[rotor_index]->notches[1] - 'A');
	device->rotor_positions[rotor_index] = (Enigma_RotorPosition(device, rotor_index) + 1) % 26;
	return at_notch;
}

int Enigma_IsAtNotch(enigma_t* device, int rotor_index) {
	char n = alphabet[Enigma_RotorPosition(device, rotor_index)];
	enigma_rotor_t* r = device->rotors[rotor_index];
	return n == r->notches[0] || n == r->notches[1];
}

char Enigma_PlugboardResolve(enigma_t* device, char c) {
	for (size_t i = 0; i < strlen(device->plugboard_connection_pairs); i += 2) {
		if (device->plugboard_connection_pairs[i] == c) {
			return device->plugboard_connection_pairs[i+1];
		} else if (device->plugboard_connection_pairs[i+1] == c) {
			return device->plugboard_connection_pairs[i];
		}
	}
	return c;
}

