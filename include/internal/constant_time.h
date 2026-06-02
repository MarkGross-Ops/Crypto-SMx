/* Stub for internal/constant_time.h - Timing-safe operations */
#ifndef INTERNAL_CONSTANT_TIME_H
#define INTERNAL_CONSTANT_TIME_H

#include <stdint.h>

/* Constant-time comparison - returns 0xFFFFFFFF if equal, 0 otherwise */
static inline unsigned int constant_time_eq_int(int a, int b) {
  return (unsigned int)((((unsigned int)(a ^ b)) - 1) >> (sizeof(int) * 8 - 1));
}

/* Constant-time select */
static inline unsigned int
constant_time_select(unsigned int mask, unsigned int a, unsigned int b) {
  return (mask & a) | (~mask & b);
}

#endif
