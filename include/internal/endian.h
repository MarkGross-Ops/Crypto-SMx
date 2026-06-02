/* Stub for internal/endian.h - Endianness detection */
#ifndef INTERNAL_ENDIAN_H
#define INTERNAL_ENDIAN_H

/* Simple endianness detection */
#if defined(_WIN32) || defined(__i386__) || defined(__x86_64__) ||             \
    defined(__aarch64__)
#define DECLARE_IS_ENDIAN int is_little_endian = 1
#define IS_LITTLE_ENDIAN is_little_endian
#else
#define DECLARE_IS_ENDIAN                                                      \
  const union {                                                                \
    long one;                                                                  \
    char little;                                                               \
  } is_endian = {1};                                                           \
  int is_little_endian = is_endian.little
#define IS_LITTLE_ENDIAN is_little_endian
#endif

#endif
