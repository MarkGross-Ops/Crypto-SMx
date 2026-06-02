/* Stub for openssl/crypto.h - Core crypto functionality stub */
#ifndef OPENSSL_CRYPTO_H
#define OPENSSL_CRYPTO_H

#include "../compat.h"

/* Memory allocation functions already defined in compat.h */

/* Stub functions for those not needed in standalone */
#define OPENSSL_init_crypto(opts, settings) 1
#define OPENSSL_cleanup()                                                      \
  do {                                                                         \
  } while (0)

/* Threading stubs */
#define CRYPTO_THREAD_lock_new() ((CRYPTO_RWLOCK *)1)
#define CRYPTO_THREAD_read_lock(lock) 1
#define CRYPTO_THREAD_write_lock(lock) 1
/* Threading stubs defined in compat.h */
#define CRYPTO_THREAD_lock_free(lock)                                          \
  do {                                                                         \
  } while (0)

#define CRYPTO_ONCE_STATIC_INIT 0
typedef int CRYPTO_ONCE;
#define CRYPTO_THREAD_run_once(once, init) (*(init))()

#define CRYPTO_THREAD_run_once(once, init) (*(init))()

/* EX_DATA stub */
typedef struct crypto_ex_data_st {
  void *ctx;
  void *sk;
} CRYPTO_EX_DATA;

#define CRYPTO_set_ex_data(ad, idx, arg) 1
#define CRYPTO_get_ex_data(ad, idx) NULL
#define CRYPTO_free_ex_data(class_index, obj, ad)                              \
  do {                                                                         \
  } while (0)
#define CRYPTO_dup_ex_data(class_index, to, from) 1

#endif
