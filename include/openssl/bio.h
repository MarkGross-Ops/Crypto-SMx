/* Stub for openssl/bio.h - BIO (Basic I/O) stub for standalone */
#ifndef OPENSSL_BIO_H
#define OPENSSL_BIO_H

#include "../compat.h"

/* BIO type already defined in compat.h */

/* BIO method types - stubs */
#define BIO_TYPE_NONE 0
#define BIO_TYPE_MEM (1 | 0x0400)
#define BIO_TYPE_FILE (2 | 0x0400)

/* BIO control commands - stubs */
#define BIO_C_SET_BUF_MEM_EOF_RETURN 130
#define BIO_CTRL_INFO 3
#define BIO_CTRL_RESET 1

/* Stub functions - not implemented */
#define BIO_new(type) NULL
#define BIO_free(a) 0
#define BIO_read(b, data, len) 0
#define BIO_write(b, data, len) 0
#define BIO_puts(b, str) 0
#define BIO_gets(b, str, size) 0

#endif
