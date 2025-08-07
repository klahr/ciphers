/* SPDX-License-Identifier: GPL-3.0-only */

#include "ciphers/lorenz.h"
#include <string.h>

void Lorenz_Init(lorenz_t* device) {
	memset(device, 0, sizeof(lorenz_t));
}

void Lorenz_SetWheel(lorenz_t* device, int wheel, const char* pins, char position) {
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

void Lorenz_ProcessMessage(lorenz_t* device, const char* message, char* output, size_t output_size) {
	// TODO: Implement the Lorenz cipher processing logic
}

