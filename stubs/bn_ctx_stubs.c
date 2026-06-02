/* BN_CTX context stubs */
#include "include/crypto/bn.h"
#include "include/openssl/bn.h"


/* Stub for secure BN_CTX creation */
BN_CTX *BN_CTX_secure_new_ex(OSSL_LIB_CTX *ctx) {
  (void)ctx; // Ignored in standalone
  // Just use regular BN_CTX_new since we don't have secure allocator
  return BN_CTX_new();
}

BN_CTX *BN_CTX_secure_new(void) { return BN_CTX_new(); }
