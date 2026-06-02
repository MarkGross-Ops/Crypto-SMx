/* Stub for crypto/bn_dh.h - DH constants for bn_const.c */
#ifndef CRYPTO_BN_DH_H
#define CRYPTO_BN_DH_H

#include <openssl/bn.h>

/* DH MODP group constants - defined in bn_dh.c from Tongsuo */
extern const BIGNUM ossl_bignum_modp_1536_p;
extern const BIGNUM ossl_bignum_modp_2048_p;
extern const BIGNUM ossl_bignum_modp_3072_p;
extern const BIGNUM ossl_bignum_modp_4096_p;
extern const BIGNUM ossl_bignum_modp_6144_p;
extern const BIGNUM ossl_bignum_modp_8192_p;

#endif
