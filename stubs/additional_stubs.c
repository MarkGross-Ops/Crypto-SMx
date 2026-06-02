/*
 * Additional stubs for bn_wexpand, OSSL_PARAM, ENGINE, etc.
 */

#include "include/crypto/bn.h"
#include "include/openssl/bn.h"
#include "include/openssl/ec.h"
#include "include/openssl/obj_mac.h"
#include "include/openssl/params.h"
/* Include ec_local.h for EC_KEY definition */
#include "ec/ec_local.h"
#include "include/crypto/ec.h"      /* For implicit declarations verify */
#include "include/openssl/engine.h" /* For ENGINE def */

#include <stdlib.h>
#include <string.h>

/* ========== BN Internal Functions ========== */

// Forward declaration from bn_local.h
BIGNUM *bn_wexpand(BIGNUM *a, int words);

/* bn_wexpand is in bn_lib.c but not exported, we need to provide it */
extern BIGNUM *bn_expand2(BIGNUM *a, int words);

BIGNUM *bn_wexpand(BIGNUM *a, int words) { return bn_expand2(a, words); }

/* ========== OSSL_PARAM Stubs ========== */

const OSSL_PARAM *OSSL_PARAM_locate_const(const OSSL_PARAM *p,
                                          const char *key) {
  (void)p;
  (void)key;
  return NULL; // For standalone, we don't use parameters
}

int OSSL_PARAM_get_utf8_ptr(const OSSL_PARAM *p, const char **val) {
  (void)p;
  (void)val;
  return 0;
}

int OSSL_PARAM_get_BN(const OSSL_PARAM *p, BIGNUM **val) {
  (void)p;
  (void)val;
  return 0;
}

/* ========== EC Curve Helper Stubs ========== */

int ossl_ec_pt_format_param2id(const OSSL_PARAM *p, int *id) {
  (void)p;
  (void)id;
  return 0;
}

int ossl_ec_encoding_param2id(const OSSL_PARAM *p, int *id) {
  (void)p;
  (void)id;
  return 0;
}

int ossl_ec_curve_name2nid(const char *name) {
  (void)name;
  if (name && strcmp(name, "sm2") == 0) {
    return NID_sm2;
  }
  return 0;
}

const char *ossl_ec_curve_nid2nist_int(int nid) {
  (void)nid;
  return NULL;
}

int ossl_ec_curve_nist2nid_int(const char *name) {
  (void)name;
  return 0;
}

EC_KEY *ossl_ec_key_dup(const EC_KEY *src, int selection) {
  (void)src;
  (void)selection;
  return NULL; // Not needed for basic SM2
}

/* ========== RAND (Random Number Generation) Stubs ========== */

#include <fcntl.h>
#include <stdio.h>
#include <time.h> // Required for time(NULL)
#include <unistd.h>

// Use /dev/urandom for cryptographically secure random numbers
static int urandom_fd = -1;

static void init_rand(void) {
  if (urandom_fd < 0) {
    urandom_fd = open("/dev/urandom", O_RDONLY);
  }
}

static int secure_rand_bytes(unsigned char *buf, int num) {
  init_rand();

  if (urandom_fd < 0) {
    // Fallback: use simple PRNG if /dev/urandom fails
    static unsigned int fallback_state = 0;
    if (fallback_state == 0) {
      fallback_state = (unsigned int)time(NULL);
    }
    for (int i = 0; i < num; i++) {
      fallback_state = fallback_state * 1103515245 + 12345;
      buf[i] = (unsigned char)(fallback_state >> 16);
    }
    return 1;
  }

  // Read from /dev/urandom
  int total_read = 0;
  while (total_read < num) {
    ssize_t n = read(urandom_fd, buf + total_read, num - total_read);
    if (n <= 0) {
      return 0; // Read failed
    }
    total_read += n;
  }

  return 1;
}

int RAND_bytes(unsigned char *buf, int num) {
  return secure_rand_bytes(buf, num);
}

int RAND_bytes_ex(OSSL_LIB_CTX *ctx, unsigned char *buf, size_t num,
                  unsigned int strength) {
  (void)ctx;
  (void)strength;
  return secure_rand_bytes(buf, (int)num);
}

int RAND_priv_bytes(unsigned char *buf, int num) {
  return secure_rand_bytes(buf, num);
}

int RAND_priv_bytes_ex(OSSL_LIB_CTX *ctx, unsigned char *buf, size_t num,
                       unsigned int strength) {
  (void)ctx;
  (void)strength;
  return secure_rand_bytes(buf, (int)num);
}

/* ========== ENGINE Stubs ========== */

void *ENGINE_get_EC(void *e) {
  (void)e;
  return NULL;
}

void *ENGINE_get_default_EC(void) { return NULL; }

/* ========== CRYPTO Stubs ========== */

int CRYPTO_new_ex_data(int class_index, void *obj, void *ad) {
  (void)class_index;
  (void)obj;
  (void)ad;
  return 1;
}

/* ========== EC_KEY_METHOD stub ========== */
/* Forward declarations for EC key functions */
int ossl_ec_key_gen(EC_KEY *eckey);
int ossl_ecdh_compute_key(unsigned char **pout, size_t *poutlen,
                          const EC_POINT *pub_key, const EC_KEY *ecdh);
int ossl_ecdsa_sign(int type, const unsigned char *dgst, int dlen,
                    unsigned char *sig, unsigned int *siglen,
                    const BIGNUM *kinv, const BIGNUM *r, EC_KEY *eckey);
int ossl_ecdsa_sign_setup(EC_KEY *eckey, BN_CTX *ctx_in, BIGNUM **kinvp,
                          BIGNUM **rp);
ECDSA_SIG *ossl_ecdsa_sign_sig(const unsigned char *dgst, int dgst_len,
                               const BIGNUM *in_kinv, const BIGNUM *in_r,
                               EC_KEY *eckey);
int ossl_ecdsa_verify(int type, const unsigned char *dgst, int dgst_len,
                      const unsigned char *sigbuf, int sig_len, EC_KEY *eckey);
int ossl_ecdsa_verify_sig(const unsigned char *dgst, int dgst_len,
                          const ECDSA_SIG *sig, EC_KEY *eckey);

static const EC_KEY_METHOD openssl_ec_key_method = {"OpenSSL EC_KEY method",
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    0,
                                                    ossl_ec_key_gen,
                                                    ossl_ecdh_compute_key,
                                                    ossl_ecdsa_sign,
                                                    ossl_ecdsa_sign_setup,
                                                    ossl_ecdsa_sign_sig,
                                                    ossl_ecdsa_verify,
                                                    ossl_ecdsa_verify_sig};

const EC_KEY_METHOD *EC_KEY_OpenSSL(void) { return &openssl_ec_key_method; }

const EC_KEY_METHOD *EC_KEY_get_default_method(void) {
  return &openssl_ec_key_method;
}

/* ========== EC_KEY method stub ========== */
/* Required by ec_key.c linking */
EC_KEY *ossl_ec_key_new_method_int(OSSL_LIB_CTX *libctx, const char *propq,
                                   ENGINE *engine) {
  (void)propq;
  (void)engine;
  /* We need to allocate EC_KEY structure. sizeof(EC_KEY) comes from ec_local.h
   */
  EC_KEY *ret = (EC_KEY *)calloc(1, sizeof(EC_KEY));
  if (ret == NULL) {
    ECerr(0, ERR_R_MALLOC_FAILURE);
    return NULL;
  }
  ret->libctx = libctx;
  ret->references = 1;
  ret->lock = NULL; /* In standalone mode, we don't use locks */
  ret->version = 1;
  ret->enc_flag = 0;
  ret->conv_form = POINT_CONVERSION_UNCOMPRESSED;
  ret->flags = 0;
  ret->meth = EC_KEY_get_default_method(); /* Set default method */
  return ret;
}
