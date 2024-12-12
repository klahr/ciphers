#include "ciphers/enigma.h"
#include <unit-check/uc.h>

TEST(Enigma) {
	enigma_t device;
	Enigma_Init(&device);

	char encrypted[128] = {0};
	Enigma_ProcessMessage(&device, "AAAAA", encrypted, sizeof(encrypted));
	ASSERT_STR_EQ(encrypted, "BDZGO", "AAAAA -> BDZGO");

	char decrypted[128] = {0};
	Enigma_Init(&device);
	Enigma_ProcessMessage(&device, encrypted, decrypted, sizeof(decrypted));
	ASSERT_STR_EQ(decrypted, "AAAAA", "BDZGO -> AAAAA");
}

int main(void) {
	return UC_PrintResults();
}

