/* OSSL_SELF_TEST callback stubs */
#include "include/openssl/self_test.h"
#include <stddef.h>

// Self-test callback stubs - note: uses void* not OSSL_LIB_CTX* to match header
void OSSL_SELF_TEST_get_callback(void *libctx, OSSL_CALLBACK **cb,
                                 void **cbarg) {
  (void)libctx;
  if (cb)
    *cb = NULL;
  if (cbarg)
    *cbarg = NULL;
}

// Note: ossl_set_error_state is already a macro in compat.h
