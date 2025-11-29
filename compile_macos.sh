#!/bin/bash
# ------------------------------------------
# Script: compile_macos.sh
# Purpose: compile the long assignment into an executable on macos.
# Usage: ./compile_macos.sh <filename.cpp>
# ------------------------------------------

set -e
if [ $# -eq 0 ]; then
    echo "Usage: $0 <source_file.cpp>"
    exit 1
fi

SRC_FILE="$1"
BASE_NAME=$(basename "$SRC_FILE" .cpp)
OUT_FILE="$BASE_NAME"

CXX="clang++"
CXXFLAGS="-std=c++17 -O2 -Wall"

echo "Compiling $SRC_FILE → $OUT_FILE ..."
$CXX $CXXFLAGS "$SRC_FILE" -o "$OUT_FILE"

echo "Build successful: ./$OUT_FILE"
