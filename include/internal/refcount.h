/* Stub for internal/refcount.h */
#ifndef OSSL_INTERNAL_REFCOUNT_H
#define OSSL_INTERNAL_REFCOUNT_H

/* Simple single-threaded refcount implementation stub */
typedef int CRYPTO_REF_COUNT;

#define CRYPTO_UP_REF(val, ret, lock) (*(ret) = ++(*(val)), 1)
#define CRYPTO_DOWN_REF(val, ret, lock) (*(ret) = --(*(val)), 1)

#endif
