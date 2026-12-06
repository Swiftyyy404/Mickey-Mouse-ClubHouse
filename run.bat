@echo off
REM Builds and runs the project.

REM 1. Use the MinGW compiler and CMake
set "PATH=C:\Users\mohel\devtools\mingw\mingw64\bin;%PATH%"

REM 2. Go to the project folder (where this file is)
cd /d "%~dp0"

REM 3. Set up the build folder (only the first time)
if not exist build\CMakeCache.txt (
    cmake -S . -B build -G "MinGW Makefiles" || goto :error
)

REM 4. Compile
cmake --build build -j 8 || goto :error

REM 5. Run the game
"%~dp0Project2.exe"
exit /b 0

:error
echo.
echo Build failed. Read the error above.
pause
exit /b 1
