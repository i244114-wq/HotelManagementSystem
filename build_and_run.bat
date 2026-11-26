@echo off
REM ==== Windows: double-click this file to build and start the program ====
cd /d "%~dp0"
echo Building Hotel Management System...
g++ -std=c++17 -O2 -Iinclude src\main.cpp src\HotelSystem.cpp src\Graph.cpp src\Benchmark.cpp src\Utils.cpp -o hotel.exe
if errorlevel 1 (
    echo.
    echo BUILD FAILED. Is g++ installed? See HOW_TO_RUN.md, Part 1.
    pause
    exit /b 1
)
echo Build OK. Starting the program...
echo.
hotel.exe
pause
