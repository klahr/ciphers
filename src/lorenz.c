/* SPDX-License-Identifier: GPL-3.0-only */

#include "ciphers/lorenz.h"
#include <string.h>

void Lorenz_Init(lorenz_t* device) {
	memset(device, 0, sizeof(lorenz_t));
}

