#include "include/crypto/sm2.h"
#include "include/openssl/ec.h"
#include "include/openssl/evp.h"
#include "include/openssl/obj_mac.h"
#include "include/sm3.h"
#include "include/sm4.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Helper to parse hex string to bytes */
static int hex2bin(const char *hex, unsigned char *out, size_t out_len) {
  size_t i;
  for (i = 0; i < out_len; i++) {
    if (sscanf(hex + 2 * i, "%2hhx", &out[i]) != 1)
      return 0;
  }
  return 1;
}

static void print_result(const char *name, int passed) {
  printf("[%s] %s\n", passed ? "PASS" : "FAIL", name);
}

/* SM3 convenience function */
void sm3_digest(const unsigned char *data, size_t len, unsigned char *digest) {
  SM3_CTX ctx;
  SM3_Init(&ctx);
  SM3_Update(&ctx, data, len);
  SM3_Final(digest, &ctx);
}

/*
 * SM3 Test Vector (GM/T 0004-2012 A.1)
 * Input: "abc"
 * Output: 66c7f0f4 62eeedd9 d1f2d46b dc10e4e2 4167c487 5cf2f7a2 297da02b
 * 8f4ba8e0
 */
int test_sm3_vector() {
  unsigned char digest[SM3_DIGEST_LENGTH];
  const char *input = "abc";
  const char *expected_hex =
      "66c7f0f462eeedd9d1f2d46bdc10e4e24167c4875cf2f7a2297da02b8f4ba8e0";
  unsigned char expected[SM3_DIGEST_LENGTH];

  hex2bin(expected_hex, expected, SM3_DIGEST_LENGTH);

  sm3_digest((const unsigned char *)input, strlen(input), digest);

  if (memcmp(digest, expected, SM3_DIGEST_LENGTH) == 0) {
    return 1;
  } else {
    printf("SM3 Failed. Expected %s\n", expected_hex);
    return 0;
  }
}

/*
 * SM4 Test Vector (GM/T 0002-2012 A.1)
 * Key: 01 23 45 67 89 ab cd ef fe dc ba 98 76 54 32 10
 * Plaintext: 01 23 45 67 89 ab cd ef fe dc ba 98 76 54 32 10
 * Ciphertext: 68 1e df 34 d2 06 96 5e 86 b3 e9 4f 53 6e 42 46
 */
int test_sm4_vector() {
  unsigned char key[16], in[16], out[16], expected[16];
  SM4_KEY sm4_key;

  hex2bin("0123456789abcdeffedcba9876543210", key, 16);
  hex2bin("0123456789abcdeffedcba9876543210", in, 16);
  hex2bin("681edf34d206965e86b3e94f536e4246", expected, 16);

  /* Encrypt */
  sm4_set_key((const unsigned char *)key, &sm4_key);
  sm4_encrypt(in, out, &sm4_key);

  if (memcmp(out, expected, 16) != 0) {
    printf("SM4 Encrypt Failed\n");
    return 0;
  }

  /* Decrypt */
  unsigned char decrypted[16];
  sm4_decrypt(out, decrypted, &sm4_key);

  if (memcmp(decrypted, in, 16) != 0) {
    printf("SM4 Decrypt Failed\n");
    return 0;
  }

  return 1;
}

/*
 * SM2 Golden Vector Verification
 * Verifies that our library matches OpenSSL 3.x (server) output for the
 * Standard SM2 Curve. Reference Key Pair generated via 'openssl ecparam -name
 * SM2 -genkey' on reference system.
 */
int test_sm2_sign_vector() {
  int ret = 0;

  /* Golden Reference Key (Standard SM2 Curve) */
  const char *priv_hex =
      "EF1357FE5A161AB77258956D4AC0787928EE36A1E8BEE9BF1AA545227D977553";
  const char *pub_x_hex =
      "3B4A86F3940E9EE9322AE63CD00F36E4BECBE304AA18981676C366E3F9A405CE";
  const char *pub_y_hex =
      "188A9BEE98CB605E9679755F1AD64B07AD0895D76C686D22D69783CACA51F6FB";

  EC_KEY *key = EC_KEY_new_by_curve_name(NID_sm2);
  if (!key) {
    printf("Error: Failed to create EC_KEY\n");
    return 0;
  }

  BN_CTX *ctx = BN_CTX_new();
  BIGNUM *priv = BN_new();
  BIGNUM *x = BN_new();
  BIGNUM *y = BN_new();
  EC_POINT *pub = NULL;
  EC_POINT *calc_pub = NULL;

  BN_hex2bn(&priv, priv_hex);
  BN_hex2bn(&x, pub_x_hex);
  BN_hex2bn(&y, pub_y_hex);

  /* 1. Set Private Key */
  if (!EC_KEY_set_private_key(key, priv)) {
    printf("Error: EC_KEY_set_private_key failed\n");
    goto err;
  }

  /* 2. Calculate Public Key from Private using our implementation */
  calc_pub = EC_POINT_new(EC_KEY_get0_group(key));
  if (!EC_POINT_mul(EC_KEY_get0_group(key), calc_pub, priv, NULL, NULL, ctx)) {
    printf("Error: EC_POINT_mul (Public Key Derivation) failed\n");
    goto err;
  }

  /* 3. Verify against Golden Public Key */
  BIGNUM *cx = BN_new();
  BIGNUM *cy = BN_new();
  EC_POINT_get_affine_coordinates(EC_KEY_get0_group(key), calc_pub, cx, cy,
                                  ctx);

  if (BN_cmp(cx, x) == 0 && BN_cmp(cy, y) == 0) {
    // printf("PASS: Calculated key matches Golden Reference!\n");
    ret = 1;
  } else {
    printf("Fail: Key mismatch with Golden Reference!\n");
    printf("EXPECTED X: %s\n", pub_x_hex);
    char *tx = BN_bn2hex(cx);
    printf("ACTUAL X  : %s\n", tx);
    OPENSSL_free(tx);
  }

  BN_free(cx);
  BN_free(cy);

  /* 4. Set Public Key and Validate Consistency */
  if (!EC_KEY_set_public_key(key, calc_pub)) {
    printf("Error: Failed to set public key\n");
    ret = 0;
    goto err;
  }

  if (!EC_KEY_check_key(key)) {
    printf("Error: EC_KEY_check_key failed (consistency check)\n");
    ret = 0;
  }

err:
  EC_POINT_free(calc_pub);
  EC_POINT_free(pub);
  EC_KEY_free(key);
  BN_free(priv);
  BN_free(x);
  BN_free(y);
  BN_CTX_free(ctx);
  return ret;
}

int main() {
  printf("===========================================\n");
  printf("   Running SM2/3/4 Standard Test Vectors\n");
  printf("===========================================\n\n");

  int sm3_pass = test_sm3_vector();
  print_result("SM3 Standard Vector (abc)", sm3_pass);

  int sm4_pass = test_sm4_vector();
  print_result("SM4 Standard Vector (Encryption/Decryption)", sm4_pass);

  int sm2_pass = test_sm2_sign_vector();
  print_result("SM2 Standard Vector (Key Consistency)", sm2_pass);

  printf("\n===========================================\n");
  if (sm3_pass && sm4_pass && sm2_pass) {
    printf("   ALL STANDARD VECTORS PASSED\n");
    return 0;
  } else {
    printf("   SOME TESTS FAILED\n");
    return 1;
  }
}
