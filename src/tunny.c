/* SPDX-License-Identifier: GPL-3.0-only */

#include "ciphers/tunny.h"
#include <string.h>

void Tunny_Init(tunny_t* device) {
	memset(device, 0, sizeof(tunny_t));
}

void Tunny_SetWheel(tunny_t* device, int wheel, const char* pins, char position) {
	size_t len = strlen(pins);
	for (size_t i = 0; i < len; i++) {
		if (pins[i] == '1' || pins[i] == 'x' || pins[i] == 'X') {
			device->wheels[wheel].pins |= (1LL << i);
		} else if (pins[i] == '0' || pins[i] == '.') {
			device->wheels[wheel].pins &= ~(1LL << i);
		}
	}
	device->wheels[wheel].position = position;
}

void Tunny_ProcessMessage(tunny_t* device, const char* message, char* output, size_t output_size) {
	// TODO: Implement the Tunny cipher processing logic
}

