/* Error handling stubs */
#include "include/openssl/err.h"
#include <stdio.h>
#include <string.h>


unsigned long ERR_get_error(void) {
  return 0; // No errors in stub mode
}

void ERR_error_string_n(unsigned long e, char *buf, size_t len) {
  if (buf && len > 0) {
    snprintf(buf, len, "Error code: %lu (stub)", e);
  }
}

char *ERR_error_string(unsigned long e, char *buf) {
  static char static_buf[256];
  char *dest = buf ? buf : static_buf;
  snprintf(dest, 256, "Error: %lu", e);
  return dest;
}
