/* Stub for internal/numbers.h */
#ifndef INTERNAL_NUMBERS_H
#define INTERNAL_NUMBERS_H

#include <limits.h>
#include <stdint.h>

#ifndef UINT16_MAX
#define UINT16_MAX 65535
#endif

/* INT128 support for optimized SM2 implementation */
#ifdef __SIZEOF_INT128__
#define INT128_MAX                                                             \
  (__int128)(((unsigned __int128)1                                             \
              << ((__SIZEOF_INT128__ * __CHAR_BIT__) - 1)) -                   \
             1)
#define INT128_MIN (-INT128_MAX - 1)
#define UINT128_MAX ((2 * (unsigned __int128)INT128_MAX) + 1)

/* Define uint128_t and int128_t if not already defined */
#ifndef __uint128_t
typedef unsigned __int128 uint128_t;
typedef __int128 int128_t;
#else
typedef __uint128_t uint128_t;
typedef __int128_t int128_t;
#endif
#endif

#endif
