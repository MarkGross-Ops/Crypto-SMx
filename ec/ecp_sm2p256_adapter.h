/*
 * SM2 P-256 Optimized Point Multiplication Adapter
 * Provides optimized point multiplication for SM2 curve
 */

#ifndef ECP_SM2P256_ADAPTER_H
#define ECP_SM2P256_ADAPTER_H

#include "crypto/bn.h"
#include "crypto/ec.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Optimized generator multiplication: result = scalar * G
 * where G is the SM2 P-256 generator point
 *
 * Returns 1 on success, 0 on error
 */
int sm2p256_mul_generator(const EC_GROUP *group, EC_POINT *result,
                          const BIGNUM *scalar, BN_CTX *ctx);

/*
 * Optimized verification multiplication: result = s * G + t * P
 * used for SM2 verification (s*G + t*Pub)
 */
int sm2p256_mul_verify(const EC_GROUP *group, EC_POINT *result, const BIGNUM *s,
                       const EC_POINT *P, const BIGNUM *t, BN_CTX *ctx);

/*
 * Check if optimized SM2 P-256 implementation is available
 * Returns 1 if available, 0 otherwise
 */
int sm2p256_optimized_available(void);

#ifdef __cplusplus
}
#endif

#endif /* ECP_SM2P256_ADAPTER_H */
