/*
 * Standalone SM2/3/4 Benchmark Suite
 * Measures throughput for SM3/SM4 and Ops/sec for SM2.
 */

#include "include/openssl/bn.h"
#include "include/openssl/ec.h"
#include "include/openssl/obj_mac.h"
#include "include/sm3.h"
#include "include/sm4.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define DATA_SIZE (8 * 1024) /* 8KB buffer */
#define SM3_LOOPS 10000
#define SM4_LOOPS 10000
#define SM2_LOOPS 100

static double get_time_sec(clock_t start, clock_t end) {
  return (double)(end - start) / CLOCKS_PER_SEC;
}

static void benchmark_sm3() {
  unsigned char data[DATA_SIZE];
  unsigned char digest[32];
  SM3_CTX ctx;
  clock_t start, end;
  int i;

  memset(data, 0xAA, sizeof(data));

  printf("Benchmarking SM3 (8KB blocks, %d loops)...\n", SM3_LOOPS);
  start = clock();
  for (i = 0; i < SM3_LOOPS; i++) {
    SM3_Init(&ctx);
    SM3_Update(&ctx, data, sizeof(data));
    SM3_Final(digest, &ctx);
  }
  end = clock();

  double elapsed = get_time_sec(start, end);
  double total_bytes = (double)DATA_SIZE * SM3_LOOPS;
  double mb_s = (total_bytes / (1024 * 1024)) / elapsed;

  printf("  Time: %.4f s\n", elapsed);
  printf("  Throughput: %.2f MB/s\n", mb_s);
  printf("\n");
}

static void benchmark_sm4() {
  unsigned char input[DATA_SIZE];
  unsigned char output[DATA_SIZE];
  SM4_KEY key;
  unsigned char k[16] = {0};
  clock_t start, end;
  int i;

  memset(input, 0xBB, sizeof(input));
  sm4_set_key(k, &key);

  printf("Benchmarking SM4 Encrypt (8KB blocks, %d loops)...\n", SM4_LOOPS);
  start = clock();
  for (i = 0; i < SM4_LOOPS; i++) {
    /* SM4 processes 16 bytes at a time, we simulate block mode manually or just
     * looped calls */
    /* For throughput, we just encrypt the buffer chunk by chunk */
    int j;
    for (j = 0; j < DATA_SIZE; j += 16) {
      sm4_encrypt(input + j, output + j, &key);
    }
  }
  end = clock();

  double elapsed = get_time_sec(start, end);
  double total_bytes = (double)DATA_SIZE * SM4_LOOPS;
  double mb_s = (total_bytes / (1024 * 1024)) / elapsed;

  printf("  Time: %.4f s\n", elapsed);
  printf("  Throughput: %.2f MB/s\n", mb_s);
  printf("\n");
}

#include "include/crypto/sm2.h"
#include "include/openssl/evp.h"

/* ... includes ... */

static void benchmark_sm2() {
  EC_KEY *key = EC_KEY_new_by_curve_name(NID_sm2);
  clock_t start, end;
  int i;
  /* Use dummy message/ID for speed test */
  const char *msg = "BenchmarkMsg";
  const char *id = "1234567812345678";
  ECDSA_SIG *sig = NULL;
  const EVP_MD *sm3_md = EVP_sm3(); // Use stub/real EVP_sm3

  if (!key) {
    printf("Error creating SM2 key structure\n");
    return;
  }

  /* 1. Key Generation */
  printf("Benchmarking SM2 Key Generation (%d loops)...\n", SM2_LOOPS);
  start = clock();
  for (i = 0; i < SM2_LOOPS; i++) {
    if (!EC_KEY_generate_key(key)) {
      printf("Error generating key\n");
      break;
    }
  }
  end = clock();
  printf("  Ops/sec: %.2f\n", (double)SM2_LOOPS / get_time_sec(start, end));

  /* 2. Sign */
  /* Ensure we have a valid key first */
  EC_KEY_generate_key(key);
  printf("Benchmarking SM2 Sign (%d loops)...\n", SM2_LOOPS);
  start = clock();
  for (i = 0; i < SM2_LOOPS; i++) {
    if (sig)
      ECDSA_SIG_free(sig);
    /* SM2 sign requires ID and Message */
    sig = ossl_sm2_do_sign(key, sm3_md, (const uint8_t *)id, strlen(id),
                           (const uint8_t *)msg, strlen(msg));
    if (!sig) {
      printf("Error signing\n");
      break;
    }
  }
  end = clock();
  printf("  Ops/sec: %.2f\n", (double)SM2_LOOPS / get_time_sec(start, end));

  /* 3. Verify */
  printf("Benchmarking SM2 Verify (%d loops)...\n", SM2_LOOPS);
  start = clock();
  for (i = 0; i < SM2_LOOPS; i++) {
    int ret = ossl_sm2_do_verify(key, sm3_md, sig, (const uint8_t *)id,
                                 strlen(id), (const uint8_t *)msg, strlen(msg));
    if (ret != 1) {
      printf("Error verifying\n");
      break;
    }
  }
  end = clock();
  printf("  Ops/sec: %.2f\n", (double)SM2_LOOPS / get_time_sec(start, end));

  if (sig)
    ECDSA_SIG_free(sig);
  EC_KEY_free(key);
  printf("\n");
}

int main() {
  printf("=========================================\n");
  printf("   Standalone SM2/3/4 Benchmark Suite    \n");
  printf("=========================================\n\n");

  benchmark_sm3();
  benchmark_sm4();
  benchmark_sm2();

  printf("Done.\n");
  return 0;
}
