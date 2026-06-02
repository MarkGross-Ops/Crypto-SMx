#!/bin/bash

# Performance Comparison Script
# Compares standalone SM2/3/4 with fast Tongsuo build

TONGSUO_BIN=/usr/local/ts-tee/fast_build/bin/openssl
TONGSUO_LIB=/usr/local/ts-tee/fast_build/lib
STANDALONE_BENCH=./test_benchmark

echo "========================================"
echo "Performance Comparison: Standalone vs Fast Tongsuo"
echo "Date: $(date)"
echo "========================================"
echo ""

# Test parameters
ITERATIONS=10000
DURATION=3

echo "Test Configuration:"
echo "  - Iterations for standalone: $ITERATIONS"
echo "  - Duration for Tongsuo: $DURATION seconds"
echo ""

# ========================================
# Part 1: Standalone SM2/3/4 Performance
# ========================================
echo "========================================"
echo "Part 1: Standalone Implementation"
echo "========================================"
echo ""

if [ -f "$STANDALONE_BENCH" ]; then
    echo "Running standalone benchmarks..."
    $STANDALONE_BENCH
    echo ""
else
    echo "ERROR: Standalone benchmark not found at $STANDALONE_BENCH"
    echo ""
fi

# ========================================
# Part 2: Fast Tongsuo Performance
# ========================================
echo "========================================"
echo "Part 2: Fast Tongsuo (Optimized Build)"
echo "========================================"
echo ""

export LD_LIBRARY_PATH=$TONGSUO_LIB

echo "--- SM2 Sign Performance ---"
$TONGSUO_BIN speed -elapsed -seconds $DURATION sm2 2>&1 | grep -E "(sm2|sign|verify)"
echo ""

echo "--- SM3 Hash Performance ---"
$TONGSUO_BIN speed -elapsed -seconds $DURATION sm3 2>&1 | grep -E "(sm3|type)"
echo ""

echo "--- SM4 Cipher Performance ---"
$TONGSUO_BIN speed -elapsed -seconds $DURATION -evp sm4-cbc 2>&1 | grep -E "(sm4|type)"
echo ""

# ========================================
# Part 3: Detailed SM2 Comparison
# ========================================
echo "========================================"
echo "Part 3: Detailed SM2 Comparison"
echo "========================================"
echo ""

echo "Fast Tongsuo - SM2 Detailed:"
$TONGSUO_BIN speed -elapsed -seconds $DURATION sm2 2>&1
echo ""

# ========================================
# Part 4: Summary
# ========================================
echo "========================================"
echo "Summary"
echo "========================================"
echo ""
echo "Standalone implementation uses custom optimized SM2P256 code"
echo "Fast Tongsuo uses -O3 -march=native -mtune=native optimizations"
echo ""
echo "For detailed analysis, compare:"
echo "  - SM2 sign/verify operations per second"
echo "  - SM3 hash throughput (MB/s)"
echo "  - SM4 encryption throughput (MB/s)"
echo ""
