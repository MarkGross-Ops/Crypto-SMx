cmake_minimum_required(VERSION 3.10)
project(standalone_sm C)

# Compiler definitions
# REMOVED: -DNO_UINT128 to enable INT128 support for SM2 optimization
add_definitions(-DOPENSSL_NO_ERR)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wall -O2 -fPIC")

# Include directories
include_directories(include)
include_directories(${CMAKE_CURRENT_SOURCE_DIR})

# Source definitions
file(GLOB SM3_SRCS "sm3/*.c")
file(GLOB SM4_SRCS "sm4/*.c")
file(GLOB SM2_SRCS "sm2/*.c")
file(GLOB BN_SRCS "bn/*.c")
file(GLOB EC_SRCS "ec/*.c")
file(GLOB STUB_SRCS "stubs/*.c")

# Exclude problematic EC and BN files
list(REMOVE_ITEM EC_SRCS "${CMAKE_CURRENT_SOURCE_DIR}/ec/ec_mult.c")
list(REMOVE_ITEM EC_SRCS "${CMAKE_CURRENT_SOURCE_DIR}/ec/ec_ameth.c")
list(REMOVE_ITEM EC_SRCS "${CMAKE_CURRENT_SOURCE_DIR}/ec/ec_asn1.c")
list(REMOVE_ITEM EC_SRCS "${CMAKE_CURRENT_SOURCE_DIR}/ec/ec_print.c")
list(REMOVE_ITEM EC_SRCS "${CMAKE_CURRENT_SOURCE_DIR}/ec/eck_prn.c")
list(REMOVE_ITEM EC_SRCS "${CMAKE_CURRENT_SOURCE_DIR}/ec/ec_pmeth.c")
list(REMOVE_ITEM EC_SRCS "${CMAKE_CURRENT_SOURCE_DIR}/ec/ec_kmeth.c")
list(REMOVE_ITEM EC_SRCS "${CMAKE_CURRENT_SOURCE_DIR}/ec/ecp_ppc.c")
list(REMOVE_ITEM EC_SRCS "${CMAKE_CURRENT_SOURCE_DIR}/ec/ecp_s390x_nistp.c")
list(REMOVE_ITEM EC_SRCS "${CMAKE_CURRENT_SOURCE_DIR}/ec/ec_backend.c")
list(REMOVE_ITEM EC_SRCS "${CMAKE_CURRENT_SOURCE_DIR}/ec/ecx_backend.c")
list(REMOVE_ITEM EC_SRCS "${CMAKE_CURRENT_SOURCE_DIR}/ec/ecx_meth.c")
list(REMOVE_ITEM EC_SRCS "${CMAKE_CURRENT_SOURCE_DIR}/ec/ec_elgamal_crypt.c")
list(REMOVE_ITEM EC_SRCS "${CMAKE_CURRENT_SOURCE_DIR}/ec/ec_elgamal_dlog.c")
list(REMOVE_ITEM EC_SRCS "${CMAKE_CURRENT_SOURCE_DIR}/ec/ec_elgamal_encode.c")
list(REMOVE_ITEM EC_SRCS "${CMAKE_CURRENT_SOURCE_DIR}/ec/ecp_nistp224.c")
list(REMOVE_ITEM EC_SRCS "${CMAKE_CURRENT_SOURCE_DIR}/ec/ecp_nistp256.c")
list(REMOVE_ITEM EC_SRCS "${CMAKE_CURRENT_SOURCE_DIR}/ec/ecp_nistp521.c")
# list(REMOVE_ITEM EC_SRCS "${CMAKE_CURRENT_SOURCE_DIR}/ec/ecp_nistputil.c")
list(REMOVE_ITEM EC_SRCS "${CMAKE_CURRENT_SOURCE_DIR}/ec/ecp_nistz256.c")
list(REMOVE_ITEM EC_SRCS "${CMAKE_CURRENT_SOURCE_DIR}/ec/ecp_nistz256_table.c")
# NOTE: ecp_sm2p256.c is now INCLUDED for optimization
list(REMOVE_ITEM EC_SRCS "${CMAKE_CURRENT_SOURCE_DIR}/ec/ecx_key.c")
list(REMOVE_ITEM EC_SRCS "${CMAKE_CURRENT_SOURCE_DIR}/ec/ecx_s390x.c")
list(REMOVE_ITEM SM2_SRCS "${CMAKE_CURRENT_SOURCE_DIR}/sm2/sm2_kmeth.c")
list(REMOVE_ITEM SM2_SRCS "${CMAKE_CURRENT_SOURCE_DIR}/sm2/sm2_pmeth.c")
list(REMOVE_ITEM SM2_SRCS "${CMAKE_CURRENT_SOURCE_DIR}/sm2/sm2_crypt.c")



list(REMOVE_ITEM BN_SRCS "${CMAKE_CURRENT_SOURCE_DIR}/bn/bn_dh.c")
list(REMOVE_ITEM BN_SRCS "${CMAKE_CURRENT_SOURCE_DIR}/bn/bn_srp.c")
list(REMOVE_ITEM BN_SRCS "${CMAKE_CURRENT_SOURCE_DIR}/bn/bn_rsa_fips186_4.c")
list(REMOVE_ITEM BN_SRCS "${CMAKE_CURRENT_SOURCE_DIR}/bn/bn_ppc.c")
list(REMOVE_ITEM BN_SRCS "${CMAKE_CURRENT_SOURCE_DIR}/bn/bn_print.c")

# Libraries
add_library(libsm3 STATIC ${SM3_SRCS})
set_target_properties(libsm3 PROPERTIES OUTPUT_NAME "sm3")

add_library(libsm4 STATIC ${SM4_SRCS})
set_target_properties(libsm4 PROPERTIES OUTPUT_NAME "sm4")

add_library(libbn STATIC ${BN_SRCS})
set_target_properties(libbn PROPERTIES OUTPUT_NAME "bn")

add_library(libec STATIC ${EC_SRCS})
set_target_properties(libec PROPERTIES OUTPUT_NAME "ec")

add_library(libstubs STATIC
    stubs/additional_stubs.c
    stubs/evp_stubs.c
    stubs/err_stubs.c
    stubs/asn1_stubs.c
    stubs/bn_ctx_stubs.c
    stubs/bn_get_top_stub.c
    stubs/openssl_mem_stubs.c
    stubs/self_test_stubs.c
    stubs/mem_clr.c
)
set_target_properties(libstubs PROPERTIES OUTPUT_NAME "evp_stubs")

# Standalone Library (Combine all sources)
# Now includes optimized ecp_sm2p256.c and adapter
add_library(libstandalone_sm STATIC
    ${SM3_SRCS}
    ${SM4_SRCS}
    ${SM2_SRCS}
    ${BN_SRCS}
    ${EC_SRCS}
)
set_target_properties(libstandalone_sm PROPERTIES OUTPUT_NAME "standalone_sm")

# Test Executables
add_executable(test_vectors tests/test_vectors.c)
target_link_libraries(test_vectors libstandalone_sm libstubs libsm3)

add_executable(test_sm2 tests/test_sm2_standalone.c)
target_link_libraries(test_sm2 libstandalone_sm libstubs libsm3)

add_executable(test_sm2_minimal tests/test_sm2_minimal.c)
target_link_libraries(test_sm2_minimal libstandalone_sm libstubs libsm3)

add_executable(test_sm3 tests/test_sm3_standalone.c)
target_link_libraries(test_sm3 libsm3)

add_executable(test_sm4 tests/test_sm4_standalone.c)
target_link_libraries(test_sm4 libsm4)

add_executable(test_benchmark tests/test_benchmark.c)
target_link_libraries(test_benchmark libstandalone_sm libstubs libsm3)


# Testing
enable_testing()
add_test(NAME SM3_Vector_Test COMMAND test_vectors)
add_test(NAME SM2_Functional_Test COMMAND test_sm2)
add_test(NAME SM3_Standalone_Test COMMAND test_sm3)
add_test(NAME SM4_Standalone_Test COMMAND test_sm4)
