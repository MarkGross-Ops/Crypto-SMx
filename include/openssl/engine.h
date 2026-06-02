/* Stub for openssl/engine.h */
#ifndef OPENSSL_ENGINE_H
#define OPENSSL_ENGINE_H

#include "../compat.h"
#include <openssl/bn.h>
#include <openssl/ec.h>

/* Forward declare ENGINE if not already done */
#ifndef PROV_ENGINE_DEFINED
typedef struct engine_st ENGINE;
#define PROV_ENGINE_DEFINED
#endif

/* Stub functions usually used by EC */
/* We might need to implement or stub ENGINE_get_default_EC_meth if used */

#define ENGINE_init(e) 1
#define ENGINE_finish(e) 1
#define ENGINE_get_ecp_meth(e, nid) NULL

#endif
