/*
 * SM2 P-256 Optimized Point Multiplication Adapter
 *
 * This adapter provides a bridge between the standalone SM2 implementation
 * and the highly optimized ecp_sm2p256.c implementation from Tongsuo.
 */

#include "ecp_sm2p256_adapter.h"
#include "crypto/bn.h"
#include "crypto/ec.h"
#include <stdint.h>
#include <string.h>

/* Check for INT128 support */
#ifndef INT128_MAX
#ifdef __SIZEOF_INT128__
#define INT128_MAX                                                             \
  (__int128)(((unsigned __int128)1                                             \
              << ((__SIZEOF_INT128__ * __CHAR_BIT__) - 1)) -                   \
             1)
#else
#error "SM2 P-256 optimization requires 128-bit integer support"
#endif
#endif

/* Forward declarations of optimized functions from ecp_sm2p256.c */
extern int ossl_ec_GFp_sm2p256_group_init(EC_GROUP *group);
extern int ossl_ec_GFp_sm2p256_group_set_curve(EC_GROUP *group, const BIGNUM *p,
                                               const BIGNUM *a, const BIGNUM *b,
                                               BN_CTX *ctx);
extern int ossl_ec_GFp_sm2p256_points_mul(const EC_GROUP *group, EC_POINT *r,
                                          const BIGNUM *scalar, size_t num,
                                          const EC_POINT *points[],
                                          const BIGNUM *scalars[], BN_CTX *ctx);
extern int ossl_ec_GFp_sm2p256_point_get_affine_coordinates(
    const EC_GROUP *group, const EC_POINT *point, BIGNUM *x, BIGNUM *y,
    BN_CTX *ctx);

/* SM2 P-256 curve parameters */
static const unsigned char sm2_p256_p[] = {
    0xFF, 0xFF, 0xFF, 0xFE, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00,
    0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

static const unsigned char sm2_p256_a[] = {
    0xFF, 0xFF, 0xFF, 0xFE, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00,
    0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFC};

static const unsigned char sm2_p256_b[] = {
    0x28, 0xE9, 0xFA, 0x9E, 0x9D, 0x9F, 0x5E, 0x34, 0x4D, 0x5A, 0x9E,
    0x4B, 0xCF, 0x65, 0x09, 0xA7, 0xF3, 0x97, 0x89, 0xF5, 0x15, 0xAB,
    0x8F, 0x92, 0xDD, 0xBC, 0xBD, 0x41, 0x4D, 0x94, 0x0E, 0x93};

/*
 * Check if the group is SM2 P-256
 */
static int is_sm2_p256_group(const EC_GROUP *group, BN_CTX *ctx) {
  BIGNUM *p, *a, *b;
  BIGNUM *expected_p, *expected_a, *expected_b;
  int ret = 0;

  BN_CTX_start(ctx);
  p = BN_CTX_get(ctx);
  a = BN_CTX_get(ctx);
  b = BN_CTX_get(ctx);
  expected_p = BN_CTX_get(ctx);
  expected_a = BN_CTX_get(ctx);
  expected_b = BN_CTX_get(ctx);

  if (expected_b == NULL)
    goto end;

  /* Get curve parameters */
  if (!EC_GROUP_get_curve(group, p, a, b, ctx))
    goto end;

  /* Load expected SM2 parameters */
  if (!BN_bin2bn(sm2_p256_p, sizeof(sm2_p256_p), expected_p))
    goto end;
  if (!BN_bin2bn(sm2_p256_a, sizeof(sm2_p256_a), expected_a))
    goto end;
  if (!BN_bin2bn(sm2_p256_b, sizeof(sm2_p256_b), expected_b))
    goto end;

  /* Compare */
  if (BN_cmp(p, expected_p) == 0 && BN_cmp(a, expected_a) == 0 &&
      BN_cmp(b, expected_b) == 0) {
    ret = 1;
  }

end:
  BN_CTX_end(ctx);
  return ret;
}

/*
 * Optimized generator multiplication: result = scalar * G
 */
int sm2p256_mul_generator(const EC_GROUP *group, EC_POINT *result,
                          const BIGNUM *scalar, BN_CTX *ctx) {
  /* Verify this is SM2 P-256 curve */
  if (!is_sm2_p256_group(group, ctx)) {
    /* Not SM2 P-256, fall back to generic multiplication */
    return EC_POINT_mul(group, result, scalar, NULL, NULL, ctx);
  }

  /* Use optimized multiplication from ecp_sm2p256.c */
  return ossl_ec_GFp_sm2p256_points_mul(group, result, scalar, 0, NULL, NULL,
                                        ctx);
}

/*
 * Optimized verification multiplication: result = s * G + t * P
 */
int sm2p256_mul_verify(const EC_GROUP *group, EC_POINT *result, const BIGNUM *s,
                       const EC_POINT *P, const BIGNUM *t, BN_CTX *ctx) {
  const EC_POINT *points[1];
  const BIGNUM *scalars[1];

  /* Verify this is SM2 P-256 curve */
  if (!is_sm2_p256_group(group, ctx)) {
    /* Not SM2 P-256, fall back to generic multiplication */
    return EC_POINT_mul(group, result, s, P, t, ctx);
  }

  points[0] = P;
  scalars[0] = t;

  /* Use optimized multiplication from ecp_sm2p256.c */
  return ossl_ec_GFp_sm2p256_points_mul(group, result, s, 1, points, scalars,
                                        ctx);
}

/*
 * Check if optimized implementation is available
 */
int sm2p256_optimized_available(void) {
#ifdef __SIZEOF_INT128__
  return 1;
#else
  return 0;
#endif
}
