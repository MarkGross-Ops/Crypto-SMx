/* Stub for crypto/rand.h */
#ifndef OSSL_CRYPTO_RAND_H
#define OSSL_CRYPTO_RAND_H

#include <openssl/rand.h>

/* Map internal functions to public ones or stubs */
#define RAND_get0_public(ctx) ((RAND_METHOD *)1)
#define RAND_get0_private(ctx) ((RAND_METHOD *)1)

/*
 * In standalone mode without a full random provider,
 * we map *ex functions to the standard ones if arguments aren't critical
 * or define them to use the standard RAND interface.
 */

#endif
