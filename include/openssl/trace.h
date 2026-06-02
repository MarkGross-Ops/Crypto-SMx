/* Stub for openssl/trace.h - Tracing/debugging support */
#ifndef OPENSSL_TRACE_H
#define OPENSSL_TRACE_H

#ifdef __cplusplus
extern "C" {
#endif

/* Tracing is disabled in standalone build - all macros are no-ops */
#define OSSL_TRACE_ENABLED(category) 0
#define OSSL_TRACE_BEGIN(category)                                             \
  if (0) {                                                                     \
    void *trc_out = NULL;
#define OSSL_TRACE_END(category) }
#define OSSL_TRACE(category, ...)
#define OSSL_TRACE1(category, format, arg1)
#define OSSL_TRACE2(category, format, arg1, arg2)
#define OSSL_TRACE3(category, format, arg1, arg2, arg3)
#define OSSL_TRACE4(category, format, arg1, arg2, arg3, arg4)
#define OSSL_TRACE5(category, format, arg1, arg2, arg3, arg4, arg5)
#define OSSL_TRACE6(category, format, arg1, arg2, arg3, arg4, arg5, arg6)
#define OSSL_TRACE7(category, format, arg1, arg2, arg3, arg4, arg5, arg6, arg7)
#define OSSL_TRACE8(category, format, arg1, arg2, arg3, arg4, arg5, arg6,      \
                    arg7, arg8)
#define OSSL_TRACE9(category, format, arg1, arg2, arg3, arg4, arg5, arg6,      \
                    arg7, arg8, arg9)

/* Trace categories - defined but unused */
#define OSSL_TRACE_CATEGORY_NUM 0

#ifdef __cplusplus
}
#endif

#endif
