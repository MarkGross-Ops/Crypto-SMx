/* Stub for openssl/types.h - Type definitions for standalone */
#ifndef OPENSSL_TYPES_H
#define OPENSSL_TYPES_H

#include <stddef.h>
#include <stdint.h>

/* Core types already defined in compat.h and openssl/bn.h */

/* Additional forward declarations needed for EVP */
typedef struct ossl_provider_st OSSL_PROVIDER;
typedef struct evp_md_st EVP_MD;
typedef struct evp_md_ctx_st EVP_MD_CTX;
typedef struct evp_cipher_st EVP_CIPHER;
typedef struct evp_cipher_ctx_st EVP_CIPHER_CTX;
typedef struct evp_pkey_st EVP_PKEY;
typedef struct evp_pkey_ctx_st EVP_PKEY_CTX;
typedef struct evp_pkey_method_st EVP_PKEY_METHOD;
typedef struct bio_method_st BIO_METHOD;
typedef struct asn1_object_st ASN1_OBJECT;
typedef struct asn1_string_st ASN1_STRING;
typedef struct asn1_type_st ASN1_TYPE;
typedef struct X509_algor_st X509_ALGOR;

#endif
