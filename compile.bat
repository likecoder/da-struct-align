@echo off
REM Struct Memory Layout Analyzer & Optimizer - Compilation Script
REM This script helps users compile the project using Visual Studio or GCC

echo ================================================
echo Struct Memory Layout Analyzer & Optimizer
echo Compilation Script
echo ================================================
echo.

REM Check if Visual Studio is available
if exist "%VS160COMNTOOLS%vsvars32.bat" (
    echo Found Visual Studio 2019/2022
    call "%VS160COMNTOOLS%vsvars32.bat"
    goto compile_msvc
)

if exist "%VS150COMNTOOLS%vsvars32.bat" (
    echo Found Visual Studio 2017
    call "%VS150COMNTOOLS%vsvars32.bat"
    goto compile_msvc
)

REM Check if GCC is available
gcc --version >nul 2>&1
if %errorlevel% equ 0 (
    echo Found GCC compiler
    goto compile_gcc
)

REM Check if Clang is available
clang --version >nul 2>&1
if %errorlevel% equ 0 (
    echo Found Clang compiler
    goto compile_clang
)

REM If no compiler found
echo ERROR: No compatible C++ compiler found!
echo.
echo Please install one of the following:
echo 1. Microsoft Visual Studio 2017 or later
echo 2. GCC (MinGW-w64 for Windows)
echo 3. Clang
echo.
echo For Visual Studio, make sure to run this script from the Developer Command Prompt
echo For GCC/Clang, make sure the compiler is in your system PATH
echo.
pause
exit /b 1

:compile_msvc
echo.
echo Compiling with MSVC...
echo.

REM Create build directory if not exists
if not exist "build" mkdir build
cd build

REM Compile the project
cl /EHsc /std:c++17 /Fe:struct-align.exe ..\src\main.cpp ..\src\struct_align.cpp /I ..\src

if %errorlevel% equ 0 (
    echo.
    echo Compilation successful!
    echo Executable: build\struct-align.exe
    echo.
    echo To run the program: build\struct-align.exe
) else (
    echo.
    echo Compilation failed!
)

cd ..
pause
exit /b %errorlevel%

:compile_gcc
echo.
echo Compiling with GCC...
echo.

REM Create build directory if not exists
if not exist "build" mkdir build
cd build

REM Compile the project
g++ -std=c++17 -o struct-align.exe ..\src\main.cpp ..\src\struct_align.cpp -I ..\src

if %errorlevel% equ 0 (
    echo.
    echo Compilation successful!
    echo Executable: build\struct-align.exe
    echo.
    echo To run the program: build\struct-align.exe
) else (
    echo.
    echo Compilation failed!
)

cd ..
pause
exit /b %errorlevel%

:compile_clang
echo.
echo Compiling with Clang...
echo.

REM Create build directory if not exists
if not exist "build" mkdir build
cd build

REM Compile the project
clang++ -std=c++17 -o struct-align.exe ..\src\main.cpp ..\src\struct_align.cpp -I ..\src

if %errorlevel% equ 0 (
    echo.
    echo Compilation successful!
    echo Executable: build\struct-align.exe
    echo.
    echo To run the program: build\struct-align.exe
) else (
    echo.
    echo Compilation failed!
)

cd ..
pause
exit /b %errorlevel%