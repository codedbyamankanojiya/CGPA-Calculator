@echo off
if not exist "bin" mkdir bin
g++ -std=c++17 -Iinclude src/*.cpp -o bin/CGPACalculator.exe
if %errorlevel% neq 0 (
    echo Build Failed!
    pause
    exit /b %errorlevel%
)
echo Build Successful! executable is in bin/CGPACalculator.exe
