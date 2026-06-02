/* Stub for crypto/bn_conf.h - Platform-specific BN configuration */
#ifndef CRYPTO_BN_CONF_H
#define CRYPTO_BN_CONF_H

/* Already defined in compat.h:
 * SIXTY_FOUR_BIT_LONG or THIRTY_TWO_BIT
 * BN_ULONG, BN_BYTES
 */

/* Define BN_LLONG for 32-bit platforms to enable 64-bit helper */
#ifdef THIRTY_TWO_BIT
#define BN_LLONG
#endif

#endif
