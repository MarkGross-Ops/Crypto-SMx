/* Stub for openssl/params.h - Minimal compatibility for standalone */
#ifndef OPENSSL_PARAMS_H
#define OPENSSL_PARAMS_H

#include "../compat.h"

/* OSSL_PARAM types - stubs for standalone */
#define OSSL_PARAM_INTEGER 1
#define OSSL_PARAM_UNSIGNED_INTEGER 2
#define OSSL_PARAM_REAL 3
#define OSSL_PARAM_UTF8_STRING 4
#define OSSL_PARAM_OCTET_STRING 5
#define OSSL_PARAM_UTF8_PTR 6
#define OSSL_PARAM_OCTET_PTR 7

typedef struct ossl_param_st {
  const char *key;
  unsigned int data_type;
  void *data;
  size_t data_size;
  size_t return_size;
} OSSL_PARAM;

/* Stub functions - not implemented in standalone */
#define OSSL_PARAM_END {NULL, 0, NULL, 0, 0}

const OSSL_PARAM *OSSL_PARAM_locate_const(const OSSL_PARAM *p, const char *key);
int OSSL_PARAM_get_utf8_ptr(const OSSL_PARAM *p, const char **val);
int OSSL_PARAM_get_BN(const OSSL_PARAM *p, BIGNUM **val);

#endif
