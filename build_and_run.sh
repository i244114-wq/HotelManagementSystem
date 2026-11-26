#!/bin/sh
# ==== macOS / Linux: run with   sh build_and_run.sh ====
cd "$(dirname "$0")" || exit 1
echo "Building Hotel Management System..."
g++ -std=c++17 -O2 -Iinclude src/main.cpp src/HotelSystem.cpp src/Graph.cpp src/Benchmark.cpp src/Utils.cpp -o hotel || {
  echo "BUILD FAILED. Is g++ installed? See HOW_TO_RUN.md, Part 1."; exit 1; }
echo "Build OK. Starting the program..."
./hotel
