#include "include/sm4.h"
#include <stdio.h>
#include <string.h>


int main() {
  SM4_KEY key;
  unsigned char user_key[16] = {0x01, 0x23, 0x45, 0x67, 0x89, 0xab, 0xcd, 0xef,
                                0xfe, 0xdc, 0xba, 0x98, 0x76, 0x54, 0x32, 0x10};
  unsigned char plaintext[16] = {0x01, 0x23, 0x45, 0x67, 0x89, 0xab,
                                 0xcd, 0xef, 0xfe, 0xdc, 0xba, 0x98,
                                 0x76, 0x54, 0x32, 0x10};
  unsigned char ciphertext[16];
  unsigned char decrypted[16];

  // Expected ciphertext: 68 1e df 34 d2 06 96 5e 86 b3 e9 4f 53 6e 42 46
  const unsigned char expected_ciphertext[16] = {
      0x68, 0x1e, 0xdf, 0x34, 0xd2, 0x06, 0x96, 0x5e,
      0x86, 0xb3, 0xe9, 0x4f, 0x53, 0x6e, 0x42, 0x46};

  sm4_set_key(user_key, &key);
  sm4_encrypt(plaintext, ciphertext, &key);

  printf("SM4 Encrypt: ");
  for (int i = 0; i < 16; i++) {
    printf("%02x ", ciphertext[i]);
  }
  printf("\n");

  if (memcmp(ciphertext, expected_ciphertext, 16) == 0) {
    printf("Encryption Test Passed!\n");
  } else {
    printf("Encryption Test Failed!\n");
    return 1;
  }

  sm4_decrypt(ciphertext, decrypted, &key);

  printf("SM4 Decrypt: ");
  for (int i = 0; i < 16; i++) {
    printf("%02x ", decrypted[i]);
  }
  printf("\n");

  if (memcmp(decrypted, plaintext, 16) == 0) {
    printf("Decryption Test Passed!\n");
  } else {
    printf("Decryption Test Failed!\n");
    return 1;
  }

  return 0;
}
