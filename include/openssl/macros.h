/* Stub for openssl/macros.h - Macro definitions for standalone */
#ifndef OPENSSL_MACROS_H
#define OPENSSL_MACROS_H

/* Deprecation macros - already defined in internal/deprecated.h */
#ifndef OSSL_DEPRECATEDIN_3_0
#define OSSL_DEPRECATEDIN_3_0
#endif

#ifndef OSSL_DEPRECATEDIN_1_1_0
#define OSSL_DEPRECATEDIN_1_1_0
#endif

/* Common utility macros */
#define OPENSSL_INIT_SETTINGS void

/* API compatibility */
#define OPENSSL_API_COMPAT 0x10100000L

#endif
