/* SPDX-License-Identifier: GPL-3.0-only */

#ifndef __CIPHERS_ENIGMA_H__
#define __CIPHERS_ENIGMA_H__

#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
	const char* wiring;
	char notches[2];
} enigma_rotor_t;

typedef const char* enigma_reflector_t;

typedef struct {
	enigma_rotor_t* rotors[5];
	enigma_reflector_t* reflector;
	int ring_positions[5];
	int rotor_positions[5];
	char plugboard_connection_pairs[20];
	int double_stepping;
} enigma_t;

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-variable"

static enigma_rotor_t enigma_rotor_i = {
	.wiring = "EKMFLGDQVZNTOWYHXUSPAIBRCJ",
	.notches = {'Q', 0},
};

static enigma_rotor_t enigma_rotor_ii = {
	.wiring = "AJDKSIRUXBLHWTMCQGZNPYFVOE",
	.notches = {'E', 0},
};

static enigma_rotor_t enigma_rotor_iii = {
	.wiring = "BDFHJLCPRTXVZNYEIWGAKMUSQO",
	.notches = {'V', 0},
};

static enigma_rotor_t enigma_rotor_iv = {
	.wiring = "ESOVPZJAYQUIRHXLNFTGKDCMWB",
	.notches = {'J', 0},
};

static enigma_rotor_t enigma_rotor_v = {
	.wiring = "VZBRGITYUPSDNHLXAWMJQOFECK",
	.notches = {'Z', 0},
};

static enigma_rotor_t enigma_rotor_vi = {
	.wiring = "JPGVOUMFYQBENHZRDKASXLICTW",
	.notches = {'Z', 'M'},
};

static enigma_reflector_t enigma_reflector_ukw_a = "EJMZALYXVBWFCRQUONTSPIKHGD";
static enigma_reflector_t enigma_reflector_ukw_b = "YRUHQSLDPXNGOKMIEBFZCWVJAT";
static enigma_reflector_t enigma_reflector_ukw_c = "FVPJIAOYEDRZXWGCTKUQSBNMHL";

#pragma GCC diagnostic pop

void Enigma_Init(enigma_t* device);
void Enigma_SetRotor(enigma_t* device, int rotor_index, enigma_rotor_t* rotor, char position, int ring_setting);
void Enigma_SetReflector(enigma_t* device, enigma_reflector_t* reflector);
void Enigma_SetPlugboardConnections(enigma_t* device, const char* connections);
void Enigma_ProcessMessage(enigma_t* device, const char* message, char* output, size_t output_size);

#ifdef __cplusplus
}
#endif

#endif

