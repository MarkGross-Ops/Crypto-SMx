/* Stub for openssl/asn1t.h */
#ifndef OPENSSL_ASN1T_H
#define OPENSSL_ASN1T_H

/* Macros used in proper OpenSSL are conditioned out in our modified source
   or stubbed here if we decide to keep the source structure.
   For now, we define them to nothing or handle them in the source
   modifications.
*/

#define DECLARE_STATIC_ASN1_FUNCTIONS(x)
#define IMPLEMENT_STATIC_ASN1_FUNCTIONS(x)
#define ASN1_SEQUENCE(x) const int unused_##x[]
#define ASN1_SIMPLE(st, f, type) 0
#define static_ASN1_SEQUENCE_END(x) ;

#endif
