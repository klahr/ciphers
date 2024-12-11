/* SPDX-License-Identifier: GPL-3.0-only */

#ifndef __CIPHERS_ENIGMA_H__
#define __CIPHERS_ENIGMA_H__

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
} enigma_t;

void Enigma_Init(enigma_t* device);
void Enigma_Destroy(enigma_t* device);

#ifdef __cplusplus
}
#endif

#endif

