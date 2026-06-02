/* Forward declarations for SM2 P-256 optimized functions */
#ifndef ECP_SM2P256_DECL_H
#define ECP_SM2P256_DECL_H

#include "crypto/bn.h"
#include "crypto/ec.h"


int ossl_ec_GFp_sm2p256_group_init(EC_GROUP *group);
int ossl_ec_GFp_sm2p256_group_set_curve(EC_GROUP *group, const BIGNUM *p,
                                        const BIGNUM *a, const BIGNUM *b,
                                        BN_CTX *ctx);
int ossl_ec_GFp_sm2p256_point_get_affine_coordinates(const EC_GROUP *group,
                                                     const EC_POINT *point,
                                                     BIGNUM *x, BIGNUM *y,
                                                     BN_CTX *ctx);
int ossl_ec_GFp_sm2p256_points_mul(const EC_GROUP *group, EC_POINT *r,
                                   const BIGNUM *scalar, size_t num,
                                   const EC_POINT *points[],
                                   const BIGNUM *scalars[], BN_CTX *ctx);
int ossl_ec_GFp_sm2p256_precompute_mult(EC_GROUP *group, BN_CTX *ctx);
int ossl_ec_GFp_sm2p256_have_precompute_mult(const EC_GROUP *group);

#endif
