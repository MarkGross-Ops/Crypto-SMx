#include "include/crypto/sm2.h"
#include "include/openssl/ec.h"
#include "include/openssl/evp.h"
#include "include/openssl/obj_mac.h"
#include "include/sm3.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Test 1: SM2 Key Generation
int test_sm2_keygen() {
  printf("\\n=== Test 1: SM2 Key Generation ===\\n");

  // Create SM2 curve group (NID_sm2)
  EC_KEY *key = EC_KEY_new_by_curve_name(NID_sm2);
  if (!key) {
    printf("❌ Failed to create EC_KEY for SM2 curve\\n");
    return 0;
  }

  // Generate key pair
  if (!EC_KEY_generate_key(key)) {
    printf("❌ Failed to generate SM2 key pair\\n");
    EC_KEY_free(key);
    return 0;
  }

  // Verify key
  if (!EC_KEY_check_key(key)) {
    printf("❌ Invalid SM2 key generated\\n");
    EC_KEY_free(key);
    return 0;
  }

  const EC_POINT *pub_key = EC_KEY_get0_public_key(key);
  const BIGNUM *priv_key = EC_KEY_get0_private_key(key);

  if (!pub_key || !priv_key) {
    printf("❌ Failed to get key components\\n");
    EC_KEY_free(key);
    return 0;
  }

  printf("✅ SM2 key pair generated successfully\\n");
  printf("  Private key: %d bits\\n", BN_num_bits(priv_key));

  EC_KEY_free(key);
  return 1;
}

// Test 2: SM2 Signature Generation and Verification
int test_sm2_sign_verify() {
  printf("\\n=== Test 2: SM2 Signature and Verification ===\\n");

  // Generate key pair
  EC_KEY *key = EC_KEY_new_by_curve_name(NID_sm2);
  if (!key || !EC_KEY_generate_key(key)) {
    printf("❌ Failed to generate key\\n");
    if (key)
      EC_KEY_free(key);
    return 0;
  }

  // Message to sign
  const char *message = "Hello, SM2!";
  const uint8_t *msg = (const uint8_t *)message;
  size_t msg_len = strlen(message);

  // User ID (default SM2 user ID)
  const uint8_t *user_id = (const uint8_t *)SM2_DEFAULT_USERID;
  size_t id_len = strlen(SM2_DEFAULT_USERID);

  // Get SM3 digest (we need EVP_MD structure)
  const EVP_MD *sm3_md = EVP_sm3();
  if (!sm3_md) {
    printf("❌ Failed to get SM3 digest\\n");
    EC_KEY_free(key);
    return 0;
  }

  // Sign the message
  ECDSA_SIG *signature =
      ossl_sm2_do_sign(key, sm3_md, user_id, id_len, msg, msg_len);
  if (!signature) {
    printf("❌ Failed to sign message\\n");
    EC_KEY_free(key);
    return 0;
  }

  printf("✅ Message signed successfully\\n");

  // Verify the signature
  int verify_result =
      ossl_sm2_do_verify(key, sm3_md, signature, user_id, id_len, msg, msg_len);
  if (verify_result != 1) {
    printf("❌ Signature verification failed\\n");
    ECDSA_SIG_free(signature);
    EC_KEY_free(key);
    return 0;
  }

  printf("✅ Signature verified successfully\\n");

  // Test with wrong message (should fail)
  const char *wrong_message = "Wrong message";
  const uint8_t *wrong_msg = (const uint8_t *)wrong_message;
  size_t wrong_msg_len = strlen(wrong_message);

  int wrong_verify = ossl_sm2_do_verify(key, sm3_md, signature, user_id, id_len,
                                        wrong_msg, wrong_msg_len);
  if (wrong_verify == 1) {
    printf("❌ Signature verification should have failed for wrong message\\n");
    ECDSA_SIG_free(signature);
    EC_KEY_free(key);
    return 0;
  }

  printf("✅ Signature correctly rejected for wrong message\\n");

  ECDSA_SIG_free(signature);
  EC_KEY_free(key);
  return 1;
}

/* Test 3: SM2 Encryption and Decryption - REMOVED (not needed)
int test_sm2_encrypt_decrypt() {
  // Function body removed - encrypt/decrypt not needed for this use case
  return 0;
}
*/

int main() {
  int passed = 0;
  int total = 2;

  printf("========================================\\n");
  printf("SM2 Comprehensive Functional Test Suite\\n");
  printf("========================================\\n\\n");

  // Test 1: Key Generation
  if (test_sm2_keygen()) {
    passed++;
  }

  // Test 2: Sign/Verify
  if (test_sm2_sign_verify()) {
    passed++;
  }

  // Test 3: Encrypt/Decrypt - REMOVED (not needed for this use case)
  // if (test_sm2_encrypt_decrypt()) {
  //   passed++;
  // }

  // Summary
  printf("\\n========================================\\n");
  printf("Test Summary: %d/%d tests passed\\n", passed, total);
  printf("========================================\\n");

  if (passed == total) {
    printf("\\n🎉 All SM2 tests PASSED! 🎉\\n");
    return 0;
  } else {
    printf("\\n❌ Some SM2 tests FAILED\\n");
    return 1;
  }
}
