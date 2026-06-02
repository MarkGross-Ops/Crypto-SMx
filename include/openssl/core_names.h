/* Stub for openssl/core_names.h - Minimal compatibility for standalone */
#ifndef OPENSSL_CORE_NAMES_H
#define OPENSSL_CORE_NAMES_H

/* Parameter names - stubs for standalone, not actually used */
#define OSSL_PKEY_PARAM_BITS "bits"
#define OSSL_PKEY_PARAM_MAX_SIZE "max-size"
#define OSSL_PKEY_PARAM_SECURITY_BITS "security-bits"
#define OSSL_PKEY_PARAM_DIGEST "digest"
#define OSSL_PKEY_PARAM_CIPHER "cipher"
#define OSSL_PKEY_PARAM_ENGINE "engine"
#define OSSL_PKEY_PARAM_PROPERTIES "properties"
#define OSSL_PKEY_PARAM_DEFAULT_DIGEST "default-digest"
#define OSSL_PKEY_PARAM_MANDATORY_DIGEST "mandatory-digest"

/* EC specific */
#define OSSL_PKEY_PARAM_EC_NAME "ec-name"
#define OSSL_PKEY_PARAM_GROUP_NAME "group"
#define OSSL_PKEY_PARAM_EC_PUB_X "qx"
#define OSSL_PKEY_PARAM_EC_PUB_Y "qy"
#define OSSL_PKEY_PARAM_PRIV_KEY "priv"
#define OSSL_PKEY_PARAM_EC_FIELD_TYPE "field-type"
#define OSSL_PKEY_PARAM_EC_P "p"
#define OSSL_PKEY_PARAM_EC_A "a"
#define OSSL_PKEY_PARAM_EC_B "b"
#define OSSL_PKEY_PARAM_EC_GENERATOR "generator"
#define OSSL_PKEY_PARAM_EC_ORDER "order"
#define OSSL_PKEY_PARAM_EC_COFACTOR "cofactor"
#define OSSL_PKEY_PARAM_EC_SEED "seed"

#define OSSL_PKEY_PARAM_EC_POINT_CONVERSION_FORMAT "point-conversion-format"
#define OSSL_PKEY_PARAM_EC_ENCODING "encoding"
#endif
