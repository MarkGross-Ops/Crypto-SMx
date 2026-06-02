/*
 * EVP/ECDSA/OBJ/RAND Stub Implementations for Standalone SM2
 * Provides minimal functionality needed for SM2 operations
 */

#include "include/openssl/ec.h"
#include "include/openssl/evp.h"
#include "include/openssl/obj_mac.h"
#include "include/sm3.h"
#include <stdlib.h>
#include <string.h>

/* ========== EVP_MD (Message Digest) Stubs ========== */

struct evp_md_st {
  int type;
  int md_size;
  const char *name;
};

static struct evp_md_st sm3_md_struct = {
    .type = NID_sm3,
    .md_size = 32, // SM3 produces 256-bit (32-byte) hash
    .name = "SM3"};

const EVP_MD *EVP_sm3(void) { return &sm3_md_struct; }

int EVP_MD_get_size(const EVP_MD *md) {
  if (!md)
    return 0;
  return md->md_size;
}

const char *EVP_MD_get0_name(const EVP_MD *md) {
  if (!md)
    return NULL;
  return md->name;
}

/* EVP_MD_fetch - for standalone, just return the same SM3 */
EVP_MD *EVP_MD_fetch(OSSL_LIB_CTX *ctx, const char *algorithm,
                     const char *properties) {
  (void)ctx;
  (void)properties;
  if (algorithm && strcmp(algorithm, "SM3") == 0) {
    return &sm3_md_struct;
  }
  return NULL;
}

void EVP_MD_free(EVP_MD *md) {
  // Static structure, nothing to free
  (void)md;
}

/* ========== EVP_MD_CTX (Digest Context) ========== */

struct evp_md_ctx_st {
  const EVP_MD *digest;
  SM3_CTX sm3_ctx;
};

EVP_MD_CTX *EVP_MD_CTX_new(void) {
  EVP_MD_CTX *ctx = (EVP_MD_CTX *)calloc(1, sizeof(EVP_MD_CTX));
  return ctx;
}

void EVP_MD_CTX_free(EVP_MD_CTX *ctx) {
  if (ctx) {
    memset(ctx, 0, sizeof(EVP_MD_CTX));
    free(ctx);
  }
}

int EVP_DigestInit(EVP_MD_CTX *ctx, const EVP_MD *type) {
  if (!ctx || !type)
    return 0;
  ctx->digest = type;
  if (type->type == NID_sm3) {
    SM3_Init(&ctx->sm3_ctx);
    return 1;
  }
  return 0;
}

int EVP_DigestInit_ex(EVP_MD_CTX *ctx, const EVP_MD *type, ENGINE *impl) {
  (void)impl;
  return EVP_DigestInit(ctx, type);
}

int EVP_DigestUpdate(EVP_MD_CTX *ctx, const void *data, size_t count) {
  if (!ctx || !ctx->digest)
    return 0;
  if (ctx->digest->type == NID_sm3) {
    SM3_Update(&ctx->sm3_ctx, data, count);
    return 1;
  }
  return 0;
}

int EVP_DigestFinal(EVP_MD_CTX *ctx, unsigned char *md, unsigned int *size) {
  if (!ctx || !ctx->digest || !md)
    return 0;
  if (ctx->digest->type == NID_sm3) {
    SM3_Final(md, &ctx->sm3_ctx);
    if (size)
      *size = 32;
    return 1;
  }
  return 0;
}

int EVP_DigestFinal_ex(EVP_MD_CTX *ctx, unsigned char *md, unsigned int *size) {
  return EVP_DigestFinal(ctx, md, size);
}

/* ========== ECDSA_SIG (Signature Structure) ========== */

struct ECDSA_SIG_st {
  BIGNUM *r;
  BIGNUM *s;
};

ECDSA_SIG *ECDSA_SIG_new(void) {
  ECDSA_SIG *sig = (ECDSA_SIG *)calloc(1, sizeof(ECDSA_SIG));
  if (!sig)
    return NULL;
  sig->r = BN_new();
  sig->s = BN_new();
  if (!sig->r || !sig->s) {
    if (sig->r)
      BN_free(sig->r);
    if (sig->s)
      BN_free(sig->s);
    free(sig);
    return NULL;
  }
  return sig;
}

void ECDSA_SIG_free(ECDSA_SIG *sig) {
  if (sig) {
    if (sig->r)
      BN_free(sig->r);
    if (sig->s)
      BN_free(sig->s);
    free(sig);
  }
}

void ECDSA_SIG_get0(const ECDSA_SIG *sig, const BIGNUM **pr,
                    const BIGNUM **ps) {
  if (pr)
    *pr = sig ? sig->r : NULL;
  if (ps)
    *ps = sig ? sig->s : NULL;
}

int ECDSA_SIG_set0(ECDSA_SIG *sig, BIGNUM *r, BIGNUM *s) {
  if (!sig)
    return 0;
  if (sig->r)
    BN_free(sig->r);
  if (sig->s)
    BN_free(sig->s);
  sig->r = r;
  sig->s = s;
  return 1;
}

/* Simple DER encoding/decoding for ECDSA signatures */
/* Format: SEQUENCE { r INTEGER, s INTEGER } */

int i2d_ECDSA_SIG(const ECDSA_SIG *sig, unsigned char **pp) {
  if (!sig || !sig->r || !sig->s)
    return 0;

  int r_len = BN_num_bytes(sig->r);
  int s_len = BN_num_bytes(sig->s);

  // Add padding byte if high bit is set (DER integer encoding)
  int r_pad = (BN_is_bit_set(sig->r, r_len * 8 - 1)) ? 1 : 0;
  int s_pad = (BN_is_bit_set(sig->s, s_len * 8 - 1)) ? 1 : 0;

  int r_total = r_len + r_pad;
  int s_total = s_len + s_pad;

  // SEQUENCE tag (1) + length (1-3) + r tag (1) + r length (1) + r data + s tag
  // (1) + s length (1) + s data
  int total_len = 2 + 2 + r_total + 2 + s_total;

  if (!pp || !*pp) {
    return total_len;
  }

  unsigned char *p = *pp;

  // SEQUENCE tag
  *p++ = 0x30;
  *p++ = 2 + 2 + r_total + s_total;

  // r INTEGER
  *p++ = 0x02;
  *p++ = r_total;
  if (r_pad)
    *p++ = 0x00;
  BN_bn2bin(sig->r, p);
  p += r_len;

  // s INTEGER
  *p++ = 0x02;
  *p++ = s_total;
  if (s_pad)
    *p++ = 0x00;
  BN_bn2bin(sig->s, p);
  p += s_len;

  *pp = p;
  return total_len;
}

ECDSA_SIG *d2i_ECDSA_SIG(ECDSA_SIG **psig, const unsigned char **pp, long len) {
  if (!pp || !*pp || len < 8)
    return NULL;

  const unsigned char *p = *pp;

  // Check SEQUENCE tag
  if (*p++ != 0x30)
    return NULL;
  int seq_len = *p++;
  (void)seq_len;

  // Parse r INTEGER
  if (*p++ != 0x02)
    return NULL;
  int r_len = *p++;
  BIGNUM *r = BN_bin2bn(p, r_len, NULL);
  p += r_len;

  // Parse s INTEGER
  if (*p++ != 0x02)
    return NULL;
  int s_len = *p++;
  BIGNUM *s = BN_bin2bn(p, s_len, NULL);
  p += s_len;

  if (!r || !s) {
    if (r)
      BN_free(r);
    if (s)
      BN_free(s);
    return NULL;
  }

  ECDSA_SIG *sig = psig && *psig ? *psig : ECDSA_SIG_new();
  if (!sig) {
    BN_free(r);
    BN_free(s);
    return NULL;
  }

  ECDSA_SIG_set0(sig, r, s);
  *pp = p;
  if (psig)
    *psig = sig;

  return sig;
}

/* ========== OBJ (Object Identifier) Stubs ========== */

typedef struct {
  int nid;
  size_t length;
  const unsigned char *data;
} ASN1_OBJECT_STUB;

// SM2 curve OID: 1.2.156.10197.1.301
static const unsigned char sm2_oid[] = {0x2A, 0x81, 0x1C, 0xCF,
                                        0x55, 0x01, 0x82, 0x2D};

static ASN1_OBJECT_STUB sm2_obj = {
    .nid = NID_sm2, .length = sizeof(sm2_oid), .data = sm2_oid};

const ASN1_OBJECT *OBJ_nid2obj(int nid) {
  if (nid == NID_sm2) {
    return (const ASN1_OBJECT *)&sm2_obj;
  }
  return NULL;
}

size_t OBJ_length(const ASN1_OBJECT *obj) {
  if (!obj)
    return 0;
  return ((ASN1_OBJECT_STUB *)obj)->length;
}

/* ========== SHA256 Stub ========== */

// SHA256 is not actually used in SM2, but some EC code references it
unsigned char *SHA256(const unsigned char *d, size_t n, unsigned char *md) {
  (void)d;
  (void)n;
  // Just zero out the hash - this shouldn't be called for SM2
  if (md)
    memset(md, 0, 32);
  return md;
}
