/*
 * Stub param_build_set.h for standalone SM2/3/4 library
 * Provides parameter building helpers (stubbed out)
 */

#ifndef HEADER_INTERNAL_PARAM_BUILD_SET_H
#define HEADER_INTERNAL_PARAM_BUILD_SET_H

#include "openssl/bn.h"
#include "openssl/params.h"


/* Stub functions - these are used in ec_backend.c which we've excluded */
static inline int ossl_param_build_set_bn(void *tmpl, OSSL_PARAM params[],
                                          const char *key, const BIGNUM *bn) {
  return 0; /* Not implemented */
}

static inline int ossl_param_build_set_utf8_string(void *tmpl,
                                                   OSSL_PARAM params[],
                                                   const char *key,
                                                   const char *value) {
  return 0; /* Not implemented */
}

static inline int ossl_param_build_set_octet_string(void *tmpl,
                                                    OSSL_PARAM params[],
                                                    const char *key,
                                                    const unsigned char *data,
                                                    size_t data_len) {
  return 0; /* Not implemented */
}

#endif /* HEADER_INTERNAL_PARAM_BUILD_SET_H */
