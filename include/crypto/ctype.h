/* Stub for crypto/ctype.h - Character type functions */
#ifndef CRYPTO_CTYPE_H
#define CRYPTO_CTYPE_H

#include <ctype.h>

#ifdef __cplusplus
extern "C" {
#endif

/* OpenSSL character classification - just use standard C library versions */
#define ossl_isalnum(c) isalnum((unsigned char)(c))
#define ossl_isalpha(c) isalpha((unsigned char)(c))
#define ossl_isdigit(c) isdigit((unsigned char)(c))
#define ossl_islower(c) islower((unsigned char)(c))
#define ossl_isspace(c) isspace((unsigned char)(c))
#define ossl_isupper(c) isupper((unsigned char)(c))
#define ossl_isxdigit(c) isxdigit((unsigned char)(c))
#define ossl_isblank(c) isblank((unsigned char)(c))
#define ossl_iscntrl(c) iscntrl((unsigned char)(c))
#define ossl_isgraph(c) isgraph((unsigned char)(c))
#define ossl_isprint(c) isprint((unsigned char)(c))
#define ossl_ispunct(c) ispunct((unsigned char)(c))

#define ossl_tolower(c) tolower((unsigned char)(c))
#define ossl_toupper(c) toupper((unsigned char)(c))

#define ossl_isascii(c) (((c) & ~0x7f) == 0)

#ifdef __cplusplus
}
#endif

#endif
