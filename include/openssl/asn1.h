/* Stub for openssl/asn1.h - ASN.1 types stub */
#ifndef OPENSSL_ASN1_H
#define OPENSSL_ASN1_H

#include "../compat.h"
#include "bio.h"

/* ASN1 types forward declared in types.h */
typedef struct asn1_object_st ASN1_OBJECT;
typedef struct asn1_string_st ASN1_STRING;
typedef struct asn1_type_st ASN1_TYPE;
typedef struct asn1_integer_st ASN1_INTEGER;
typedef struct asn1_bit_string_st ASN1_BIT_STRING;
/* ASN1_OCTET_STRING already defined in compat.h */

/* ASN1 string types */
#define V_ASN1_INTEGER 2
#define V_ASN1_OCTET_STRING 4
#define V_ASN1_UTF8STRING 12
#define V_ASN1_SEQUENCE 16
#define V_ASN1_SET 17

/* Common ASN1 macros */
#define DECLARE_ASN1_FUNCTIONS(type)                                           \
  type *type##_new(void);                                                      \
  void type##_free(type *a);

#define DECLARE_ASN1_DUP_FUNCTION(type) type *type##_dup(const type *a);

#define DECLARE_ASN1_DUP_FUNCTION_name(type, name)                             \
  type *name##_dup(const type *a);

#define DECLARE_ASN1_ENCODE_FUNCTIONS(type, itname, name)                      \
  type *d2i_##name(type **a, const unsigned char **in, long len);              \
  int i2d_##name(const type *a, unsigned char **out);

#define DECLARE_ASN1_ENCODE_FUNCTIONS_only(type, name)                         \
  type *d2i_##name(type **a, const unsigned char **in, long len);              \
  int i2d_##name(const type *a, unsigned char **out);

#define DECLARE_ASN1_ALLOC_FUNCTIONS(type)                                     \
  type *type##_new(void);                                                      \
  void type##_free(type *a);

#define DECLARE_ASN1_ITEM(name) /* Stub - not implemented */

/* Stub functions - not implemented */
#define ASN1_STRING_type(x) V_ASN1_OCTET_STRING
#define ASN1_STRING_get0_data(x) ((const unsigned char *)"")
#define ASN1_STRING_length(x) 0

#endif
