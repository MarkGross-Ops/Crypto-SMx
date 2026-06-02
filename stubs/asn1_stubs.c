/* Additional ASN1 stubs needed for SM2 */
#include "include/openssl/asn1.h"
#include <stdlib.h>
#include <string.h>

/* ASN1_OBJECT stubs */
int ASN1_object_size(int constructed, int length, int tag) {
  int ret = 1 + length;
  if (length > 127) {
    int tmplen = length;
    while (tmplen > 0) {
      tmplen >>= 8;
      ret++;
    }
  }
  if (tag >= 31) {
    while (tag > 0) {
      tag >>= 7;
      ret++;
    }
  }
  return ret;
}

/* ASN1_OCTET_STRING stubs - use existing ASN1_STRING structure from compat.h */

ASN1_OCTET_STRING *ASN1_OCTET_STRING_new(void) {
  ASN1_OCTET_STRING *ret =
      (ASN1_OCTET_STRING *)calloc(1, sizeof(ASN1_OCTET_STRING));
  if (ret) {
    ret->type = 4; // V_ASN1_OCTET_STRING
  }
  return ret;
}

void ASN1_OCTET_STRING_free(ASN1_OCTET_STRING *a) {
  if (!a)
    return;
  if (a->data)
    free(a->data);
  free(a);
}

int ASN1_OCTET_STRING_set(ASN1_OCTET_STRING *str, const unsigned char *data,
                          int len) {
  if (!str)
    return 0;
  if (str->data) {
    free(str->data);
    str->data = NULL;
  }
  if (len > 0) {
    str->data = (unsigned char *)malloc(len);
    if (!str->data)
      return 0;
    memcpy(str->data, data, len);
  }
  str->length = len;
  return 1;
}
