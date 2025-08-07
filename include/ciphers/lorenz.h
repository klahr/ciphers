/* SPDX-License-Identifier: GPL-3.0-only */

#ifndef __CIPHERS_LORENZ_H__
#define __CIPHERS_LORENZ_H__

#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
	LORENZ_WHEEL_NAME_CHI_1 = 0,
	LORENZ_WHEEL_NAME_CHI_2,
	LORENZ_WHEEL_NAME_CHI_3,
	LORENZ_WHEEL_NAME_CHI_4,
	LORENZ_WHEEL_NAME_CHI_5,
	LORENZ_WHEEL_NAME_PSI_1,
	LORENZ_WHEEL_NAME_PSI_2,
	LORENZ_WHEEL_NAME_PSI_3,
	LORENZ_WHEEL_NAME_PSI_4,
	LORENZ_WHEEL_NAME_PSI_5,
	LORENZ_WHEEL_NAME_MU_1,
	LORENZ_WHEEL_NAME_MU_2
} lorenz_wheel_name_t;

typedef struct {
	long long pins;
	char position;
} lorenz_wheel_t;

typedef struct {
	lorenz_wheel_t wheels[12];
} lorenz_t;

void Lorenz_Init(lorenz_t* device);
void Lorenz_SetWheel(lorenz_t* device, int wheel, const char* pins, char position);
void Lorenz_ProcessMessage(lorenz_t* device, const char* message, char* output, size_t output_size); 

#ifdef __cplusplus
}
#endif

#endif

