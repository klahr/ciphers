#include "ciphers/enigma.h"
#include <unit-check/uc.h>

TEST(Enigma) {
	enigma_t device;
	Enigma_Init(&device);
}

int main(void) {
	return UC_PrintResults();
}

