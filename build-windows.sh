#!/usr/bin/env bash
set -euo pipefail

mkdir -p build
g++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp -o build/MonsoonFloodRescue.exe -lfreeglut -lopengl32 -lglu32
echo "Build successful. Run: ./build/MonsoonFloodRescue.exe"
