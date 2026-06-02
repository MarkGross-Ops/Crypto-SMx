/* Stub for openssl/ecerr.h - EC error codes */
#ifndef OPENSSL_ECERR_H
#define OPENSSL_ECERR_H

/* EC error codes already defined in err.h */
/* Add missing function codes */
#define EC_F_EC_POINTS_NEW 100
#define EC_F_EC_POINTS_COPY 101

/* Add missing reason codes */
#define EC_R_INVALID_SEED 102

#define ECerr(f, r) 0 /* Stub - errors ignored */

#endif
