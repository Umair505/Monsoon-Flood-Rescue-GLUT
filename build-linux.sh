#!/usr/bin/env bash
set -euo pipefail

mkdir -p build
g++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp -o build/MonsoonFloodRescue -lglut -lGL -lGLU
echo "Build successful. Run: ./build/MonsoonFloodRescue"
