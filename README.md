# Ciphers

## Table of Contents
- [Description](#description)
- [Installation](#installation)
- [Usage](#usage)
- [Maintainers](#maintainers)
- [Contributing](#contributing)

## Description
Ciphers is a collection of software implementations of cryptographic machines, including the Enigma.

## Installation
```yaml
$ git clone https://git.sr.ht:~/klahr/ciphers
$ cd ciphers
$ make
$ sudo make install
```

## Usage

### Enigma
```C
// main.c
#include <ciphers/enigma.h>

int main(void) {
	enigma_t device;
	Enigma_Init(&device);

	char encrypted[32] = {0};
	Enigma_ProcessMessage(&device, "Hello, world!", encrypted, sizeof(encrypted));
	printf("encrypted: %s", encrypted);

	return 0;
}
```
```bash
# Compile
$ gcc -o hello -lciphers ./main.c
```
```bash
# Run
$ ./hello
encrypted: ILBDA AMTAZ
```

#### Rotor Settings
```C
	// device, rotor_index, rotor, position, ring_setting
	Enigma_SetRotor(&device, 0, &enigma_rotor_vi, 'A', 1);
	Enigma_SetRotor(&device, 1, &enigma_rotor_i, 'Q', 1);
	Enigma_SetRotor(&device, 2, &enigma_rotor_iii, 'L', 1);
```

#### Reflector
```C
	// device, reflector
	Enigma_SetReflector(&device, &enigma_reflector_ukw_b);
```

#### Plugboard Settings
```C
	// device, plugboard_connection_pairs
	Enigma_SetPlugboardConnections(&device, "bq cr di ej kw mt os px uz gh");
```

## Maintainers
[~klahr](https://github.com/klahr)

## Contributing
We enthusiastically encourage and welcome contributions.
