/* Stub for internal/deprecated.h - Minimal compatibility */
#ifndef INTERNAL_DEPRECATED_H
#define INTERNAL_DEPRECATED_H

/* Macros to mark deprecated functions - ignored in standalone */
/* For MSVC, use __declspec(deprecated) but define as empty for simplicity in
 * standalone */
#define OSSL_DEPRECATEDIN_3_0
#define OSSL_DEPRECATEDIN_1_1_0
#define OSSL_DEPRECATEDIN_1_0_0
#define OSSL_DEPRECATEDIN_0_9_8

#endif
