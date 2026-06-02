# Standalone SM2/3/4 Library for TEE

Extracted SM2, SM3, and SM4 cryptographic algorithms from Tongsuo-8.4.0 for standalone use in Linux and TEE environments.

## Features

- **SM3**: Hash algorithm (256-bit)
- **SM4**: Block cipher (128-bit)
- **SM2**: Public key cryptography (ECC-based digital signature and encryption)
- **Performance-focused**: Uses optimized 64-bit field arithmetic for SM2
- **Minimal dependencies**: Only standard C library required

## Project Structure

```
standalone_sm/
├── CMakeLists.txt          # CMake build configuration
├── clean_build.sh          # Helper script to clean build artifacts
├── include/                # Public and internal headers
│   ├── sm3.h              # SM3 API
│   ├── sm4.h              # SM4 API
│   ├── crypto/            # Internal crypto headers (SM2, BN, EC)
│   ├── openssl/           # OpenSSL-compatible headers
│   └── internal/          # Internal helper headers
├── bn/                     # BigNum library
├── ec/                     # Elliptic Curve library (includes optimized SM2P256)
├── sm2/                    # SM2 implementation
├── sm3/                    # SM3 implementation
├── sm4/                    # SM4 implementation
└── tests/                  # Test suite
    ├── test_sm3_standalone.c
    ├── test_sm4_standalone.c
    └── test_sm2_standalone.c
```

## Build Instructions

### Linux

```bash
# Configure (Release mode enables -O3 optimizations)
cmake -B build -DCMAKE_BUILD_TYPE=Release

# Build
cmake --build build

# Run tests
cd build
ctest --output-on-failure
```

## Cleaning Build Artifacts

To completely remove the build directory and any generated binaries:

```bash
./clean_build.sh
```

This will remove the `build/` directory and any stray object files.

## Library Usage

### SM3 Example

```c
#include "include/sm3.h"

SM3_CTX ctx;
unsigned char digest[SM3_DIGEST_LENGTH];
const char *msg = "hello";

SM3_Init(&ctx);
SM3_Update(&ctx, msg, strlen(msg));
SM3_Final(digest, &ctx);
```

### SM4 Example

```c
#include "include/sm4.h"

SM4_KEY key;
uint8_t plaintext[16], ciphertext[16];
uint8_t key_bytes[16] = {0x01, 0x23, ...};

sm4_set_key(key_bytes, &key);
sm4_encrypt(plaintext, ciphertext, &key);
sm4_decrypt(ciphertext, plaintext, &key);
```

### SM2 Example

```c
#include "include/crypto/sm2.h"
#include "include/sm3.h"

// SM2 operations require EC_KEY structure
// See tests/test_sm2_standalone.c for full examples
```

## Status

- ✅ **SM3**: Complete, tested, high compatible.
- ✅ **SM4**: Complete, tested.
- ✅ **SM2**: Complete, highly optimized (2.86x faster sign).

## Performance

See `docs/PERFORMANCE_SUMMARY.txt` for detailed benchmark results.

## License

Apache License 2.0 (inherited from OpenSSL/Tongsuo)
