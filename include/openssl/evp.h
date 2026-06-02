/* Minimal stub for openssl/evp.h */
#ifndef OPENSSL_EVP_H
#define OPENSSL_EVP_H

#include "../compat.h"
#include "types.h"

/* EVP digest and cipher stubs - minimal for EC library */

/* Stub functions - not implemented, just declarations */
const EVP_MD *EVP_sm3(void);
const EVP_MD *EVP_sha256(void);

/* EVP_MD_CTX functions for digest operations */
EVP_MD_CTX *EVP_MD_CTX_new(void);
void EVP_MD_CTX_free(EVP_MD_CTX *ctx);
int EVP_DigestInit(EVP_MD_CTX *ctx, const EVP_MD *type);
int EVP_DigestUpdate(EVP_MD_CTX *ctx, const void *data, size_t count);
int EVP_DigestFinal(EVP_MD_CTX *ctx, unsigned char *md, unsigned int *size);

/* EVP_MD helper functions */
int EVP_MD_get_size(const EVP_MD *md);
const char *EVP_MD_get0_name(const EVP_MD *md);
EVP_MD *EVP_MD_fetch(OSSL_LIB_CTX *ctx, const char *algorithm,
                     const char *properties);
void EVP_MD_free(EVP_MD *md);

/* CRYPTO utilities */
int CRYPTO_memcmp(const void *a, const void *b, size_t len);

/* Stubs not needed for EC-only compilation */

#endif
