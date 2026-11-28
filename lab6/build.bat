@echo off
rem Збірка трьох програм Lab6, Object2, Object3 компілятором MinGW-w64 (g++).
rem Усі exe-файли потрапляють у спільну папку build\ (як \Debug або \Release у Visual Studio).
setlocal
cd /d "%~dp0"
if not exist build mkdir build

set FLAGS=-std=c++17 -Wall -Wextra -municode -mwindows -static -static-libgcc -static-libstdc++ -finput-charset=UTF-8 -fexec-charset=UTF-8 -Icommon
if /i "%1"=="debug" (set FLAGS=%FLAGS% -g -O0) else (set FLAGS=%FLAGS% -O2)

windres app.rc -O coff -o build\app.res.o
if errorlevel 1 exit /b 1

g++ %FLAGS% Lab6App\*.cpp build\app.res.o -o build\Lab6.exe -luser32 -lgdi32
if errorlevel 1 exit /b 1
g++ %FLAGS% Object2\*.cpp build\app.res.o -o build\Object2.exe -luser32 -lgdi32
if errorlevel 1 exit /b 1
g++ %FLAGS% Object3\*.cpp build\app.res.o -o build\Object3.exe -luser32 -lgdi32
if errorlevel 1 exit /b 1

echo Build OK: build\Lab6.exe, build\Object2.exe, build\Object3.exe
