#!/bin/bash

# Create a visual comparison chart
cat << 'EOF'

╔════════════════════════════════════════════════════════════════════════════╗
║                    PERFORMANCE COMPARISON SUMMARY                          ║
║              Standalone SM2/3/4 vs Fast Tongsuo (Optimized)               ║
╚════════════════════════════════════════════════════════════════════════════╝

┌────────────────────────────────────────────────────────────────────────────┐
│ SM2 SIGN PERFORMANCE                                                       │
├────────────────────────────────────────────────────────────────────────────┤
│                                                                            │
│ Standalone:  ████████████████████████████████████  6,865.77 ops/sec       │
│                                                                            │
│ Tongsuo:     ██████████                             2,404.3 ops/sec        │
│                                                                            │
│ Winner: STANDALONE (2.86x faster) ⚡                                       │
└────────────────────────────────────────────────────────────────────────────┘

┌────────────────────────────────────────────────────────────────────────────┐
│ SM2 VERIFY PERFORMANCE                                                     │
├────────────────────────────────────────────────────────────────────────────┤
│                                                                            │
│ Standalone:  ████████████████████████████  4,223.51 ops/sec               │
│                                                                            │
│ Tongsuo:     ███████████████                2,560.3 ops/sec                │
│                                                                            │
│ Winner: STANDALONE (1.65x faster) ⚡                                       │
└────────────────────────────────────────────────────────────────────────────┘

┌────────────────────────────────────────────────────────────────────────────┐
│ SM3 HASH PERFORMANCE (8KB blocks)                                          │
├────────────────────────────────────────────────────────────────────────────┤
│                                                                            │
│ Standalone:  ████████████████████████████████  253.97 MB/s                │
│                                                                            │
│ Tongsuo:     ██████████████████████████████████  263.46 MB/s              │
│                                                                            │
│ Winner: TONGSUO (1.04x faster - marginal difference)                      │
└────────────────────────────────────────────────────────────────────────────┘

┌────────────────────────────────────────────────────────────────────────────┐
│ KEY INSIGHTS                                                               │
├────────────────────────────────────────────────────────────────────────────┤
│                                                                            │
│ ✓ Standalone SM2 is 1.65x - 2.86x FASTER than optimized Tongsuo          │
│                                                                            │
│ ✓ Custom SM2P256 optimizations provide significant performance gains      │
│                                                                            │
│ ✓ SM3 performance is competitive (only 3.7% difference)                   │
│                                                                            │
│ ✓ Standalone achieves superior performance with minimal code footprint    │
│                                                                            │
└────────────────────────────────────────────────────────────────────────────┘

┌────────────────────────────────────────────────────────────────────────────┐
│ OPTIMIZATION SOURCES                                                       │
├────────────────────────────────────────────────────────────────────────────┤
│                                                                            │
│ Standalone Advantages:                                                     │
│   • Specialized SM2P256 field arithmetic (ecp_sm2p256.c)                  │
│   • Optimized point multiplication with precomputed tables                │
│   • Reduced abstraction overhead (direct function calls)                  │
│   • Minimal indirection (no generic EC method dispatch)                   │
│   • Compiler optimizations: -O3 -march=native -mtune=native               │
│                                                                            │
│ Tongsuo Advantages:                                                        │
│   • Mature SM3 implementation with extensive tuning                       │
│   • Whole-program optimization across full library                        │
│   • Platform-specific optimizations (ARM NEON, etc.)                      │
│   • Better cache utilization from compiler analysis                       │
│                                                                            │
└────────────────────────────────────────────────────────────────────────────┘

┌────────────────────────────────────────────────────────────────────────────┐
│ RECOMMENDATIONS                                                            │
├────────────────────────────────────────────────────────────────────────────┤
│                                                                            │
│ Use Standalone When:                                                       │
│   ✓ SM2 sign/verify performance is critical                               │
│   ✓ Minimal binary size is required                                       │
│   ✓ Only SM2/3/4 algorithms are needed                                    │
│   ✓ Embedded or resource-constrained environments                         │
│                                                                            │
│ Use Fast Tongsuo When:                                                     │
│   ✓ Need comprehensive cryptographic library                              │
│   ✓ Require multiple algorithms beyond SM2/3/4                            │
│   ✓ Standards compliance and certification are priorities                 │
│   ✓ Active maintenance and updates are important                          │
│                                                                            │
└────────────────────────────────────────────────────────────────────────────┘

╔════════════════════════════════════════════════════════════════════════════╗
║ CONCLUSION: Standalone implementation achieves SUPERIOR SM2 performance    ║
║ while maintaining competitive SM3 performance with minimal code footprint  ║
╚════════════════════════════════════════════════════════════════════════════╝

EOF
