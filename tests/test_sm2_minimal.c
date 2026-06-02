#include "include/crypto/sm2.h"
#include "include/openssl/ec.h"
#include "include/openssl/evp.h"
#include "include/openssl/obj_mac.h"
#include "include/sm3.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
  printf("=== SM2 Minimal Debug Test ===\n");

  printf("Step 1: Creating EC_KEY for SM2 curve...\n");
  fflush(stdout);

  EC_KEY *key = EC_KEY_new_by_curve_name(NID_sm2);
  if (!key) {
    printf("FAILED: Could not create EC_KEY\n");
    return 1;
  }
  printf("SUCCESS: EC_KEY created\n");
  fflush(stdout);

  printf("Step 2: Generating key pair...\n");
  fflush(stdout);

  if (!EC_KEY_generate_key(key)) {
    printf("FAILED: Could not generate key pair\n");
    EC_KEY_free(key);
    return 1;
  }
  printf("SUCCESS: Key pair generated\n");
  fflush(stdout);

  printf("Step 3: Checking key validity...\n");
  fflush(stdout);

  if (!EC_KEY_check_key(key)) {
    printf("FAILED: Invalid key\n");
    EC_KEY_free(key);
    return 1;
  }
  printf("SUCCESS: Key is valid\n");
  fflush(stdout);

  printf("Step 4: Cleaning up...\n");
  fflush(stdout);

  EC_KEY_free(key);

  printf("\n✅ All SM2 basic operations successful!\n");
  return 0;
}
