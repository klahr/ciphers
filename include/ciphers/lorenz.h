/* SPDX-License-Identifier: GPL-3.0-only */

#ifndef __CIPHERS_LORENZ_H__
#define __CIPHERS_LORENZ_H__

#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
	LORENZ_WHEEL_CHI_1 = 0,
	LORENZ_WHEEL_CHI_2,
	LORENZ_WHEEL_CHI_3,
	LORENZ_WHEEL_CHI_4,
	LORENZ_WHEEL_CHI_5,
	LORENZ_WHEEL_PSI_1,
	LORENZ_WHEEL_PSI_2,
	LORENZ_WHEEL_PSI_3,
	LORENZ_WHEEL_PSI_4,
	LORENZ_WHEEL_PSI_5,
	LORENZ_WHEEL_MU_1,
	LORENZ_WHEEL_MU_2
} lorenz_wheel_t;

typedef struct {
	long long wheels[12];
} lorenz_t;

void Lorenz_Init(lorenz_t* device);
void Lorenz_SetWheel(lorenz_t* device, int wheel, const char* pins);

#ifdef __cplusplus
}
#endif

#endif

