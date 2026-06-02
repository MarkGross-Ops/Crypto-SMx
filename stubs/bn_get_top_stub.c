/* bn_get_top stub - needs full BIGNUM definition */
#include "bn/bn_local.h"

int bn_get_top(const BIGNUM *a) { return a ? a->top : 0; }
