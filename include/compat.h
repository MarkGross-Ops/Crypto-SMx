/*
 * Standalone SM2/3/4 - Compatibility Layer
 * Provides minimal OpenSSL compatibility for BN/EC/SM2 standalone code
 *
 * Type definitions and structures copied from Tongsuo-8.4.0 (Apache 2.0
 * License)
 */

#ifndef STANDALONE_COMPAT_H
#define STANDALONE_COMPAT_H

#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define OPENSSL_NO_EC_NISTP_64_GCC_128
#define OPENSSL_NO_EC_SM2P_64_GCC_128

#ifdef __cplusplus
extern "C" {
#endif

/* ========== Platform Detection (from e_os2.h/bn.h) ========== */
#ifndef THIRTY_TWO_BIT
#if defined(_WIN64) || defined(__x86_64__) || defined(__x86_64) ||             \
    defined(__aarch64__) || defined(__LP64__)
#define SIXTY_FOUR_BIT_LONG
#define BN_ULONG unsigned long
#define BN_BYTES 8
#elif defined(_WIN32) || defined(__i386__) || defined(__arm__)
#define THIRTY_TWO_BIT
#define BN_ULONG unsigned int
#define BN_BYTES 4
#else
#error "Unsupported platform - please define BN_ULONG manually"
#endif
#else
/* THIRTY_TWO_BIT defined externally (e.g., by CMake) */
#define BN_ULONG unsigned int
#define BN_BYTES 4
#endif

#define BN_BITS2 (BN_BYTES * 8)
#define BN_BITS (BN_BITS2 * 2)
#define BN_TBIT ((BN_ULONG)1 << (BN_BITS2 - 1))

/* ========== Memory Management ========== */
#define OPENSSL_malloc malloc
#define OPENSSL_zalloc(s) calloc(1, s)
#define OPENSSL_free free
#define OPENSSL_clear_free(p, s)                                               \
  do {                                                                         \
    if (p) {                                                                   \
      memset(p, 0, s);                                                         \
      free(p);                                                                 \
    }                                                                          \
  } while (0)
#define OPENSSL_secure_clear_free OPENSSL_clear_free
#define OPENSSL_secure_zalloc OPENSSL_zalloc
/* OPENSSL_cleanse is now a real function in mem_clr.c */
/* #define OPENSSL_cleanse(p, s) memset(p, 0, s) */

/* ========== Error Handling Stubs ========== */
#define ERR_raise(lib, reason)                                                 \
  do { /* Stub - errors ignored in standalone */                               \
  } while (0)
#define ERR_LIB_SM2 0
#define ERR_LIB_BN 0
#define ERR_LIB_EC 0
/* Missing definitions for EC_KEY */
#define CRYPTO_EX_INDEX_EC_KEY 0
#define OSSL_KEYMGMT_SELECT_ALL 0x7FFFFFFF
#define ERR_R_MALLOC_FAILURE 1
#define ERR_R_INTERNAL_ERROR 2
#define ERR_R_EVP_LIB 3
#define ERR_R_EC_LIB 4
#define ERR_R_BN_LIB 5
#define ERR_R_PASSED_NULL_PARAMETER 6

/* ========== Misc Macros ========== */
/* inline keyword for C99+ */
#ifndef ossl_inline
#if defined(__STDC_VERSION__) && __STDC_VERSION__ >= 199901L
#define ossl_inline inline
#elif defined(__GNUC__) && __GNUC__ >= 2
#define ossl_inline __inline__
#elif defined(_MSC_VER)
#define ossl_inline __inline
#else
#define ossl_inline
#endif
#endif

#define OSSL_DEPRECATEDIN_3_0
#define OSSL_DEPRECATEDIN_0_9_8
#define ossl_assert(x) ((void)(x))

#define ERR_raise_data(lib, reason, ...)                                       \
  do {                                                                         \
  } while (0)
#define ERR_set_mark()                                                         \
  do {                                                                         \
  } while (0)
#define ERR_pop_to_mark() 0
#define ERR_clear_error()                                                      \
  do {                                                                         \
  } while (0)

/* ========== BIGNUM Structure - NOW DEFINED IN bn_local.h ========== */
/* The following are defined in bn/bn_local.h to avoid conflicts */
/*
struct bignum_st {
  BN_ULONG *d;
  int top;
  int dmax;
  int neg;
  int flags;
};
*/

/* Forward declaration only - full definition in bn_local.h */
struct bignum_st;
typedef struct bignum_st BIGNUM;

/* BN flags - ONLY SUBSET, full definition in bn_local.h */
/* #define BN_FLG_MALLOCED 0x01 */
/* #define BN_FLG_STATIC_DATA 0x02 */
/* #define BN_FLG_CONSTTIME 0x04 */
/* #define BN_FLG_SECURE 0x08 */
/* #define BN_FLG_FIXED_TOP 0x00 */ /* Defined in bn_local.h */
typedef struct bn_recp_ctx_st BN_RECP_CTX;
typedef struct bn_gencb_st BN_GENCB;
typedef struct bn_blinding_st BN_BLINDING;
typedef struct bn_mont_ctx_st BN_MONT_CTX;
typedef struct bn_method_st BN_METHOD;

/* ========== BN Context Structures (from bn_local.h) ========== */
typedef struct bignum_pool BN_POOL;
typedef struct bignum_pool_item BN_POOL_ITEM;
typedef struct bignum_ctx_stack BN_STACK;
typedef struct bignum_ctx BN_CTX;

/* ========== OpenSSL Context Forward Declaration ========== */
typedef struct ossl_lib_ctx_st OSSL_LIB_CTX;

/* ========== EC Forward Declarations ========== */
typedef struct ec_group_st EC_GROUP;
typedef struct ec_point_st EC_POINT;
typedef struct ec_key_st EC_KEY;
typedef struct ec_method_st EC_METHOD;
typedef struct ec_key_method_st EC_KEY_METHOD;
typedef struct ec_point_method_st EC_POINT_METHOD;

/* Platform-specific string functions */
#ifdef _WIN32
#define OPENSSL_strdup _strdup
#define OPENSSL_strcasecmp _stricmp
#else
#define OPENSSL_strdup strdup
#define OPENSSL_strcasecmp strcasecmp
#endif
#define ASN1_OBJECT_free(o)                                                    \
  do {                                                                         \
  } while (0)
#define REF_PRINT_COUNT(a, b)                                                  \
  do {                                                                         \
  } while (0)
#define REF_ASSERT_ISNT(a)                                                     \
  do {                                                                         \
  } while (0)
#define ossl_set_error_state(a)                                                \
  do {                                                                         \
  } while (0)

/* EC ASN1 structures - removed from here, defined in EC code */
typedef struct ec_points_st EC_POINTS;

typedef struct ossl_param_bld_st OSSL_PARAM_BLD;
typedef struct pkcs8_priv_key_info_st PKCS8_PRIV_KEY_INFO;
typedef struct X509_algor_st X509_ALGOR;

/* ========== Engine Forward Declarations ========== */
typedef struct engine_st ENGINE;

/* ========== ECDSA Types ========== */
typedef struct ECDSA_SIG_st ECDSA_SIG;

/* struct ECDSA_SIG_st moved to ec_local.h or ec.h to avoid redefinition */

/* ========== ASN.1 Minimal Stubs ========== */
typedef struct asn1_string_st ASN1_OCTET_STRING;
typedef struct asn1_object_st ASN1_OBJECT;

struct asn1_string_st {
  int length;
  int type;
  unsigned char *data;
  long flags;
};

/* ========== Compatibility Stub Types ========== */
/* OSSL_LIB_CTX and ENGINE already defined above as struct forward declarations
 */
typedef struct bio_st BIO;

/* ========== BN Helper Macros ========== */
/* Commented out - these cause "incomplete typedef" errors in EC code.
 * Use the function implementations from bn_intern.c instead:
 *   int bn_get_top(const BIGNUM *a);
 *   int bn_get_dmax(const BIGNUM *a);
 *   int bn_get_neg(const BIGNUM *a);
 *   int bn_get_flags(const BIGNUM *a);
 */
/*
#define bn_get_top(bn) ((bn)->top)
#define bn_get_dmax(bn) ((bn)->dmax)
#define bn_get_neg(bn) ((bn)->neg)
#define bn_get_flags(bn) ((bn)->flags)
*/
#define bn_set_flags(bn, n) ((bn)->flags |= (n))
#define bn_clear_flags(bn, n) ((bn)->flags &= ~(n))

/* BN Internal Function Stubs */
signed char *bn_compute_wNAF(const BIGNUM *scalar, int w, size_t *ret_len);

/* ========== BN Helper Macros - DISABLED to avoid conflicts with bn.h
 * ========== */
/* These are now functions declared in bn.h and implemented in bn_lib.c */
/*
#define BN_num_bytes(a) ((BN_num_bits(a) + 7) / 8)
#define BN_is_zero(a) ((a)->top == 0)
#define BN_is_one(a) (BN_abs_is_word(a, 1) && !(a)->neg)
#define BN_is_odd(a) (((a)->top > 0) && ((a)->d[0] & 1))
#define BN_one(a) (BN_set_word((a), 1))
#define BN_zero_ex(a) ((a)->top = (a)->neg = 0)
*/

/* ========== Threading Stubs ========== */
typedef unsigned long CRYPTO_THREAD_ID;
typedef void CRYPTO_RWLOCK;

/* Threading function stubs - single-threaded environment */
static inline CRYPTO_THREAD_ID CRYPTO_THREAD_get_current_id(void) {
  return 0; /* Always return 0 in single-threaded mode */
}

#define CRYPTO_THREAD_unlock(lock) ((void)(lock), 1)

static inline int CRYPTO_THREAD_compare_id(CRYPTO_THREAD_ID a,
                                           CRYPTO_THREAD_ID b) {
  return (a == b); /* Simple comparison */
}

/* ========== Utility Function Stubs ========== */
/* BIO_snprintf - just use standard snprintf */
#define BIO_snprintf snprintf

/* OPENSSL_hexchar2int - convert hex character to integer */
static inline int OPENSSL_hexchar2int(unsigned char c) {
  if (c >= '0' && c <= '9')
    return c - '0';
  if (c >= 'A' && c <= 'F')
    return c - 'A' + 10;
  if (c >= 'a' && c <= 'f')
    return c - 'a' + 10;
  return -1; /* Invalid hex character */
}

/* OSSL_NELEM - array element count helper */
#ifndef OSSL_NELEM
#define OSSL_NELEM(x) (sizeof(x) / sizeof((x)[0]))
#endif

/* BIO_printf - stub for debugging output */
#define BIO_printf(bio, ...) 0 /* No-op in standalone */

/* ENGINE_get_bn_meth - stub for ENGINE BN method retrieval */
static inline const BN_METHOD *ENGINE_get_bn_meth(ENGINE *e) {
  return NULL; /* No ENGINE support in standalone */
}

#ifdef __cplusplus
}
#endif

/* BN fixed_top optimization mappings */
#define bn_to_mont_fixed_top(r, a, mont, ctx) BN_to_montgomery(r, a, mont, ctx)
/* bn_mod_add_fixed_top is declared as a proper function in bn_local.h */

#endif /* STANDALONE_COMPAT_H */
