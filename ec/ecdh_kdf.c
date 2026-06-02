/*
 * Copyright 2015-2021 The OpenSSL Project Authors. All Rights Reserved.
 *
 * Licensed under the Apache License 2.0 (the "License").  You may not use
 * this file except in compliance with the License.  You can obtain a copy
 * in the file LICENSE in the source distribution or at
 * https://www.openssl.org/source/license.html
 */

#include "include/openssl/ec.h"
#include "include/openssl/evp.h"
#include <string.h>

#ifndef EVP_MAX_MD_SIZE
#define EVP_MAX_MD_SIZE 64 /* SHA-512 is the largest we support */
#endif

/* Simplified X9.63 KDF implementation for standalone SM2 */
int ossl_ecdh_kdf_X9_63(unsigned char *out, size_t outlen,
                        const unsigned char *Z, size_t Zlen,
                        const unsigned char *sinfo, size_t sinfolen,
                        const EVP_MD *md, OSSL_LIB_CTX *libctx,
                        const char *propq) {
  EVP_MD_CTX *mctx = NULL;
  unsigned int i;
  size_t mdlen;
  unsigned char ctr[4];
  unsigned char *out_ptr = out;
  size_t remaining = outlen;
  int ret = 0;

  if (md == NULL)
    return 0;

  mdlen = EVP_MD_size(md);
  if (mdlen == 0)
    return 0;

  mctx = EVP_MD_CTX_new();
  if (mctx == NULL)
    return 0;

  /* Iterate counter from 1 */
  for (i = 1; remaining > 0; i++) {
    unsigned char md_buf[EVP_MAX_MD_SIZE];
    unsigned int md_len;
    size_t tocpy;

    /* Counter as 4-byte big-endian */
    ctr[0] = (unsigned char)((i >> 24) & 0xff);
    ctr[1] = (unsigned char)((i >> 16) & 0xff);
    ctr[2] = (unsigned char)((i >> 8) & 0xff);
    ctr[3] = (unsigned char)(i & 0xff);

    if (!EVP_DigestInit_ex(mctx, md, NULL))
      goto err;
    if (!EVP_DigestUpdate(mctx, Z, Zlen))
      goto err;
    if (!EVP_DigestUpdate(mctx, ctr, sizeof(ctr)))
      goto err;
    if (sinfo != NULL && sinfolen > 0) {
      if (!EVP_DigestUpdate(mctx, sinfo, sinfolen))
        goto err;
    }
    if (!EVP_DigestFinal_ex(mctx, md_buf, &md_len))
      goto err;

    tocpy = (remaining < mdlen) ? remaining : mdlen;
    memcpy(out_ptr, md_buf, tocpy);
    out_ptr += tocpy;
    remaining -= tocpy;
  }

  ret = 1;

err:
  EVP_MD_CTX_free(mctx);
  return ret;
}
