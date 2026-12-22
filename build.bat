@echo off
setlocal enabledelayedexpansion
cd /d "%~dp0"

where gcc >nul 2>nul || set "PATH=C:\msys64\ucrt64\bin;%PATH%"
if not exist build mkdir build

set "SOURCES="
for /r src %%F in (*.c) do set "SOURCES=!SOURCES! "%%F""

windres --include-dir assets assets\app.rc -O coff -o build\app.res.o || exit /b 1
gcc -O2 -Wall -Wextra -Isrc -o build\usb_free_os_installer.exe !SOURCES! build\app.res.o -lshell32 -ladvapi32 -lvirtdisk
set "RESULT=%ERRORLEVEL%"
del build\app.res.o 2>nul

if not "%RESULT%"=="0" (
    echo Build failed.
    exit /b %RESULT%
)
echo Built build\usb_free_os_installer.exe
