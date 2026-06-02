/* Simplified EC multiplication for Standalone SM2 */
#include "include/openssl/bn.h"
#include "include/openssl/ec.h"
#include <stdio.h>

/* Simple Double-and-Add implementation of Scalar * Point */
static int ec_mul_simple(const EC_GROUP *group, EC_POINT *r,
                         const BIGNUM *scalar, const EC_POINT *point,
                         BN_CTX *ctx) {
  int i;
  int ret = 0;
  EC_POINT *p = EC_POINT_new(group);

  if (!p || !EC_POINT_copy(p, point))
    goto err;
  if (!EC_POINT_set_to_infinity(group, r))
    goto err;

  int bits = BN_num_bits(scalar);
  for (i = bits - 1; i >= 0; i--) {
    if (!EC_POINT_dbl(group, r, r, ctx))
      goto err;
    if (BN_is_bit_set(scalar, i)) {
      if (!EC_POINT_add(group, r, r, p, ctx))
        goto err;
    }
  }

  ret = 1;
err:
  EC_POINT_free(p);
  return ret;
}

/* Replacement for complex wNAF multiplication */
int ossl_ec_wNAF_mul(const EC_GROUP *group, EC_POINT *r, const BIGNUM *scalar,
                     size_t num, const EC_POINT *points[],
                     const BIGNUM *scalars[], BN_CTX *ctx) {
  int ret = 0;
  BN_CTX *new_ctx = NULL;
  EC_POINT *tmp = NULL;

  if (ctx == NULL) {
    ctx = new_ctx = BN_CTX_new();
    if (ctx == NULL)
      return 0;
  }

  BN_CTX_start(ctx);
  tmp = EC_POINT_new(group);
  if (tmp == NULL)
    goto err;

  if (!EC_POINT_set_to_infinity(group, r))
    goto err;

  /* Handle generator multiplication: scalar * G */
  if (scalar != NULL) {
    const EC_POINT *generator = EC_GROUP_get0_generator(group);
    if (generator == NULL)
      goto err;

    if (!ec_mul_simple(group, tmp, scalar, generator, ctx))
      goto err;
    if (!EC_POINT_add(group, r, r, tmp, ctx))
      goto err;
  }

  /* Handle other points: sum(scalars[i] * points[i]) */
  for (size_t i = 0; i < num; i++) {
    if (!ec_mul_simple(group, tmp, scalars[i], points[i], ctx))
      goto err;
    if (!EC_POINT_add(group, r, r, tmp, ctx))
      goto err;
  }

  ret = 1;

err:
  if (tmp)
    EC_POINT_free(tmp);
  BN_CTX_end(ctx);
  if (new_ctx)
    BN_CTX_free(new_ctx);
  return ret;
}

/* Stubs for other functions from ec_mult.c that we removed */

/* Use void* to avoid needing internal header definitions */
void EC_ec_pre_comp_free(void *pre) { /* No-op for standalone */ }

void *EC_ec_pre_comp_dup(void *pre) { return NULL; }

int ossl_ec_wNAF_precompute_mult(EC_GROUP *group, BN_CTX *ctx) {
  return 1; /* Pretend success */
}

int ossl_ec_wNAF_have_precompute_mult(const EC_GROUP *group) {
  return 0; /* No precomputation */
}

/*
 * ec2_smpl.c uses this, but we only care about SM2 (prime field).
 * Stub it to satisfy linker.
 */
int ossl_ec_scalar_mul_ladder(const EC_GROUP *group, EC_POINT *r,
                              const BIGNUM *scalar, const EC_POINT *point,
                              BN_CTX *ctx) {
  /* We expect this NOT to be called for SM2 with our simple mul */
  return 0;
}
