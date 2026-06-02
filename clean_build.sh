#!/bin/bash

echo "Cleaning build artifacts..."

# 1. Clean CMake build directory
if [ -d "build" ]; then
    echo "Removing build/ directory..."
    rm -rf build
fi

# 2. Clean separate object files and static libraries recursively
echo "Cleaning artifacts (.o, .a, .so, .skip, .part*)..."
find . -name "*.o" -type f -delete
find . -name "*.a" -type f -delete
find . -name "*.so" -type f -delete
find . -name "*.skip" -type f -delete
find . -name "*.part*" -type f -delete

# 3. Clean executables in root if any exist
rm -f test_sm2 test_sm2_minimal test_sm2_standalone test_sm3 test_sm4 test_vectors test_benchmark

# 4. Clean temporary editor files
rm -f *~ *.swp

echo "Clean complete."
