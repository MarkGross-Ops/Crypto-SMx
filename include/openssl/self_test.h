/*
 * Stub header for standalone SM2 library
 */
#ifndef OPENSSL_SELF_TEST_H
#define OPENSSL_SELF_TEST_H

#include "openssl/params.h"

#ifdef __cplusplus
extern "C" {
#endif

#define OSSL_SELF_TEST_TYPE_PCT "Pairwise Consistency Test"
#define OSSL_SELF_TEST_DESC_PCT_ECDSA "ECDSA"

typedef void(OSSL_CALLBACK)(const OSSL_PARAM *params, void *arg);

void OSSL_SELF_TEST_get_callback(void *libctx, OSSL_CALLBACK **cb,
                                 void **cbarg);

/* Opaque type for Self Test */
typedef struct ossl_self_test_st OSSL_SELF_TEST;

/* Stubs */
static inline OSSL_SELF_TEST *OSSL_SELF_TEST_new(void *cb, void *cbarg) {
  return NULL;
}
static inline void OSSL_SELF_TEST_onbegin(OSSL_SELF_TEST *st, const char *type,
                                          const char *desc) {}
static inline void OSSL_SELF_TEST_oncorrupt_byte(OSSL_SELF_TEST *st,
                                                 unsigned char *bytes) {}
static inline void OSSL_SELF_TEST_onend(OSSL_SELF_TEST *st, int ret) {}
static inline void OSSL_SELF_TEST_free(OSSL_SELF_TEST *st) {}

#ifdef __cplusplus
}
#endif

#endif
