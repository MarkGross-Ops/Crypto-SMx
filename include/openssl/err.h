/* Stub for openssl/err.h - Error handling stub for standalone */
#ifndef OPENSSL_ERR_H
#define OPENSSL_ERR_H

/* Error codes already defined in compat.h */
#include "../compat.h"

/* Additional error definitions for EC */
#define ERR_R_SHOULD_NOT_HAVE_BEEN_CALLED 1
#define ERR_R_PASSED_INVALID_ARGUMENT 2
#define ERR_R_DISABLED 3

#define EC_R_INVALID_ARGUMENT 100
#define EC_R_INVALID_CURVE 101
#define EC_R_INVALID_PRIVATE_KEY 102
#define EC_R_INVALID_ENCODING 103
#define EC_R_INVALID_FORM 104
#define EC_R_INCOMPATIBLE_OBJECTS 105
#define EC_R_UNDEFINED_GENERATOR 106
#define EC_R_POINT_IS_NOT_ON_CURVE 107
#define EC_R_NOT_INITIALIZED 108
#define EC_R_INVALID_COMPRESSION_BIT 109
#define EC_R_COORDINATES_OUT_OF_RANGE 110
#define EC_R_UNDEFINED_ORDER 111
#define EC_R_INVALID_GROUP 112
#define EC_R_MISSING_PARAMETERS 113
#define EC_R_BIGNUM_OUT_OF_RANGE 114
#define EC_R_BUFFER_TOO_SMALL 115
#define EC_R_INVALID_FIELD 116
#define EC_R_POINT_AT_INFINITY 117
#define EC_R_SLOT_FULL 118
#define EC_R_UNKNOWN_GROUP 119

/* BN error codes are now in openssl/bnerr.h */

#define EC_R_CURVE_DOES_NOT_SUPPORT_SIGNING 120
#define EC_R_RANDOM_NUMBER_GENERATION_FAILED 121
#define EC_R_NEED_NEW_SETUP_VALUES 122
#define EC_R_BAD_SIGNATURE 123
#define EC_R_MISSING_PRIVATE_KEY 124
#define EC_R_CURVE_DOES_NOT_SUPPORT_ECDSA 125
#define EC_R_UNSUPPORTED_FIELD 126
#define EC_R_INVALID_A 127
#define EC_R_INVALID_B 128
#define EC_R_INVALID_P 129
#define EC_R_FIELD_TOO_LARGE 130
#define EC_R_GF2M_NOT_SUPPORTED 131

#define EC_R_INVALID_GENERATOR 133
#define EC_R_INVALID_GROUP_ORDER 134
#define EC_R_INVALID_COFACTOR 135
#define EC_R_INVALID_NAMED_GROUP_CONVERSION 136

/* ERR stubs */
#define ERR_peek_last_error() 0
#define ERR_GET_LIB(packed) 0
#define ERR_GET_REASON(packed) 0
#define ERR_clear_last_mark()                                                  \
  do {                                                                         \
  } while (0)

#endif
