@echo off
rem Builds usb_free_os_installer.exe with MSYS2 / MinGW-w64 (gcc + windres).
setlocal enabledelayedexpansion
cd /d "%~dp0"

where gcc >nul 2>nul || set "PATH=C:\msys64\ucrt64\bin;%PATH%"

set "SOURCES="
for /r src %%F in (*.c) do set "SOURCES=!SOURCES! "%%F""

windres app.rc -O coff -o app.res.o || exit /b 1
gcc -O2 -Wall -Wextra -Isrc -o usb_free_os_installer.exe !SOURCES! app.res.o -lshell32 -ladvapi32
set "RESULT=%ERRORLEVEL%"
del app.res.o 2>nul

if not "%RESULT%"=="0" (
    echo Build failed.
    exit /b %RESULT%
)
echo Built usb_free_os_installer.exe
