@echo off
setlocal

where g++ >nul 2>nul
if errorlevel 1 (
    echo ERROR: g++ was not found.
    echo Open the "MSYS2 UCRT64" terminal and run this file from there.
    pause
    exit /b 1
)

if not exist build mkdir build
g++ -std=c++17 -Wall -Wextra -pedantic src\main.cpp -o build\MonsoonFloodRescue.exe -lfreeglut -lopengl32 -lglu32

if errorlevel 1 (
    echo.
    echo BUILD FAILED. Check that the MSYS2 freeglut package is installed.
    pause
    exit /b 1
)

echo.
echo BUILD SUCCESSFUL.
echo Run: build\MonsoonFloodRescue.exe
pause
