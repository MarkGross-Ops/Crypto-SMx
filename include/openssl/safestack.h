/* Stub for openssl/safestack.h - Safe stack macros */
#ifndef OPENSSL_SAFESTACK_H
#define OPENSSL_SAFESTACK_H

/* Stack type macros - simplified for standalone */
#define DEFINE_STACK_OF(type) typedef struct stack_st_##type type##_STACK;

#define DEFINE_SPECIAL_STACK_OF(type1, type2) DEFINE_STACK_OF(type1)

#define DEFINE_STACK_OF_CONST(type) DEFINE_STACK_OF(type)

/* Common STACK_OF declarations */
#define DECLARE_STACK_OF(type) typedef struct stack_st_##type type##_STACK;

/* Stub macros - not functional in standalone, just for compilation */
#define SKM_DEFINE_STACK_OF(t1, t2, t3)
#define STACK_OF(type) struct stack_st_##type

#endif
