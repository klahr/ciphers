/* SPDX-License-Identifier: GPL-3.0-only */

#ifndef CIPHERS_TUNNY_H
#define CIPHERS_TUNNY_H

#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
	TUNNY_WHEEL_NAME_CHI_1 = 0,
	TUNNY_WHEEL_NAME_CHI_2,
	TUNNY_WHEEL_NAME_CHI_3,
	TUNNY_WHEEL_NAME_CHI_4,
	TUNNY_WHEEL_NAME_CHI_5,
	TUNNY_WHEEL_NAME_PSI_1,
	TUNNY_WHEEL_NAME_PSI_2,
	TUNNY_WHEEL_NAME_PSI_3,
	TUNNY_WHEEL_NAME_PSI_4,
	TUNNY_WHEEL_NAME_PSI_5,
	TUNNY_WHEEL_NAME_MU_1,
	TUNNY_WHEEL_NAME_MU_2
} tunny_wheel_name_t;

typedef struct {
	long long pins;
	char position;
} tunny_wheel_t;

typedef struct {
	tunny_wheel_t wheels[12];
} tunny_t;

void Tunny_Init(tunny_t* device);
void Tunny_SetWheel(tunny_t* device, int wheel, const char* pins, char position);
void Tunny_ProcessMessage(tunny_t* device, const char* message, char* output, size_t output_size); 

#ifdef __cplusplus
}
#endif

#endif

