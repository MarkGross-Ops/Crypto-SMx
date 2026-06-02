#include "include/sm3.h"
#include <stdio.h>
#include <string.h>


int main() {
  SM3_CTX ctx;
  unsigned char digest[SM3_DIGEST_LENGTH];
  const char *msg = "abc";

  SM3_Init(&ctx);
  SM3_Update(&ctx, msg, strlen(msg));
  SM3_Final(digest, &ctx);

  printf("SM3(\"%s\") = ", msg);
  for (int i = 0; i < SM3_DIGEST_LENGTH; i++) {
    printf("%02x", digest[i]);
  }
  printf("\n");

  // Expected: 66c7f0f4 62eeedd9 d1f2d46b dc10e4e2 4167c487 5cf2f7a2 297da02b
  // 8f4ba8e0
  const unsigned char expected[] = {
      0x66, 0xc7, 0xf0, 0xf4, 0x62, 0xee, 0xed, 0xd9, 0xd1, 0xf2, 0xd4,
      0x6b, 0xdc, 0x10, 0xe4, 0xe2, 0x41, 0x67, 0xc4, 0x87, 0x5c, 0xf2,
      0xf7, 0xa2, 0x29, 0x7d, 0xa0, 0x2b, 0x8f, 0x4b, 0xa8, 0xe0};

  if (memcmp(digest, expected, SM3_DIGEST_LENGTH) == 0) {
    printf("Test Passed!\n");
    return 0;
  } else {
    printf("Test Failed!\n");
    return 1;
  }
}
