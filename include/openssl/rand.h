/*
 * Stub header for standalone SM2 library
 */
#ifndef OPENSSL_RAND_H
#define OPENSSL_RAND_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdlib.h>

/* Minimal stub for RAND_bytes */
static inline int RAND_bytes(unsigned char *buf, int num) {
  /* In a real TEE environment, this should map to the TEE's TRNG */
  /* For standalone compilation testing, we can just fill with partial data or
   * do nothing */
  /* WARNING: This is NOT secure for production without proper TRNG integration
   */
  int i;
  for (i = 0; i < num; i++)
    buf[i] = (unsigned char)i;
  return 1;
}

static inline int RAND_priv_bytes(unsigned char *buf, int num) {
  return RAND_bytes(buf, num);
}

static inline void RAND_seed(const void *buf, int num) {}

#ifdef __cplusplus
}
#endif

#endif
