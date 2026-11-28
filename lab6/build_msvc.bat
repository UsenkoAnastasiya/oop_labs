@echo off
rem Збірка трьох програм Lab6, Object2, Object3 компілятором Microsoft Visual C++ (cl.exe)
setlocal
cd /d "%~dp0"
if not exist build mkdir build

where cl >nul 2>nul
if errorlevel 1 (
  for /f "usebackq delims=" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -property installationPath`) do call "%%i\VC\Auxiliary\Build\vcvars64.bat"
)

set FLAGS=/nologo /std:c++17 /EHsc /W4 /utf-8 /DUNICODE /D_UNICODE /D_CRT_SECURE_NO_WARNINGS /Icommon
cl %FLAGS% /Fo:build\lab6_ /Fe:build\Lab6.exe Lab6App\*.cpp /link /SUBSYSTEM:WINDOWS
if errorlevel 1 exit /b 1
cl %FLAGS% /Fo:build\obj2_ /Fe:build\Object2.exe Object2\*.cpp /link /SUBSYSTEM:WINDOWS
if errorlevel 1 exit /b 1
cl %FLAGS% /Fo:build\obj3_ /Fe:build\Object3.exe Object3\*.cpp /link /SUBSYSTEM:WINDOWS
if errorlevel 1 exit /b 1
echo Build OK: build\Lab6.exe, build\Object2.exe, build\Object3.exe
