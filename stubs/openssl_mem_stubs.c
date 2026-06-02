/* OPENSSL memory allocation stubs */
#include <stdlib.h>
#include <string.h>

void *OPENSSL_malloc(size_t num) { return malloc(num); }

void *OPENSSL_zalloc(size_t num) {
  void *ret = malloc(num);
  if (ret) {
    memset(ret, 0, num);
  }
  return ret;
}

void OPENSSL_free(void *ptr) { free(ptr); }

void *OPENSSL_realloc(void *ptr, size_t num) { return realloc(ptr, num); }

void *OPENSSL_clear_realloc(void *ptr, size_t old_len, size_t num) {
  void *ret = realloc(ptr, num);
  if (ret && num > old_len) {
    memset((char *)ret + old_len, 0, num - old_len);
  }
  return ret;
}

void OPENSSL_clear_free(void *ptr, size_t num) {
  if (ptr) {
    memset(ptr, 0, num);
    free(ptr);
  }
}

void OPENSSL_cleanse(void *ptr, size_t len) {
  if (ptr) {
    volatile unsigned char *p = ptr;
    for (size_t i = 0; i < len; i++) {
      p[i] = 0;
    }
  }
}

char *OPENSSL_strdup(const char *str) { return str ? strdup(str) : NULL; }

// Secure memory allocation (just use regular malloc in standalone)
void *OPENSSL_secure_malloc(size_t num) { return malloc(num); }

void *OPENSSL_secure_zalloc(size_t num) {
  void *ret = malloc(num);
  if (ret) {
    memset(ret, 0, num);
  }
  return ret;
}

void OPENSSL_secure_free(void *ptr) { free(ptr); }

void OPENSSL_secure_clear_free(void *ptr, size_t num) {
  if (ptr) {
    memset(ptr, 0, num);
    free(ptr);
  }
}
