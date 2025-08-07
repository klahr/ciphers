#include "ciphers/enigma.h"
#include "ciphers/lorenz.h"
#include "ciphers/baudot.h"
#include <unit-check/uc.h>

TEST(Baudot) {
	baudot_t baudot = Baudot_Encode('A', BAUDOT_MODE_LETTERS);
	ASSERT_EQ(baudot, BAUDOT_A, "Baudot encode A -> BAUDOT_A");

	char ascii = Baudot_Decode(BAUDOT_A, BAUDOT_MODE_LETTERS);
	ASSERT_EQ(ascii, 'A', "Baudot decode BAUDOT_A -> A");
}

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

TEST(Enigma_LongMessage) {
	enigma_t device;
	Enigma_Init(&device);

	char encrypted[2048] = {0};
	Enigma_ProcessMessage(&device, 
		"Hey there, this is a super serious message that deserves your utmost care and attention. " 
		"By the way, don't you dare forget to remember not to forget! "
		"Honestly, I dream of the day I finally stop forgetting to not forget... " 
		"but, let's face it, that's probably wishful thinking.",
		encrypted, sizeof(encrypted));
	ASSERT_STR_EQ(encrypted,
		"ILWFM NNYHN BARNM DSKOV KPKUR HRJXI YGQXX GIWOT GUIYV PBDXL "
		"JVZIU VEVKQ BQJTE EYYEL FZVCA EBZDE YRWKG PLXZY PAZIQ BRLWV "
		"DJGIC LKSER PQTPD ASKGT MRDQH JYOPM JNCTQ CKNJB BSESM GBDOM "
		"AQXKV UANRK JXZCO XPNSG QPAKG RASHX ONJYX VDYTE ZRYSZ SUSGH "
		"KXJJL QADOL ALSA",
		"encrypted"); 
}

TEST(Enigma_Cryptii) {
	enigma_t device;
	Enigma_Init(&device);
	Enigma_SetRotor(&device, 0, &enigma_rotor_vi, 'A', 1);
	Enigma_SetRotor(&device, 1, &enigma_rotor_i, 'Q', 1);
	Enigma_SetRotor(&device, 2, &enigma_rotor_iii, 'L', 1);
	Enigma_SetPlugboardConnections(&device, "bq cr di ej kw mt os px uz gh");

	char encrypted[2048] = {0};
	Enigma_ProcessMessage(&device, "The quick brown fox jumps over the lazy dog.", encrypted, sizeof(encrypted));
	ASSERT_STR_EQ(encrypted, "XASVJ VVVGS JJTDP BKNLJ RUZGG GUIOL XKIVF", "encrypted");
}

TEST(Lorenz) {
	lorenz_t device;
	Lorenz_Init(&device);

	char encrypted[2048] = {0};
	Lorenz_ProcessMessage(&device, "AAAAA", encrypted, sizeof(encrypted));
	ASSERT_STR_EQ(encrypted, "AAAAA", "encrypted");
}

int main(void) {
	return UC_PrintResults();
}

