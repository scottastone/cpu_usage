@echo off

setlocal
set FLAGS=-Wall -Wextra
set OPTIMIZE=-O2
set STATIC=-static
set LIBS=-lpdh
set OUT=cpu_usage.exe
set SRC=src/*.c
set UTILS=utils/*.c

clang %FLAGS% %OPTIMIZE% %STATIC% %LIBS% -o %OUT% %SRC% %UTILS%

set START_TIME=%TIME%
if errorlevel 1 (
    echo Build failed.
    exit /b 1
) else (
    echo Build succeeded. Executable: %OUT%
    exit /b 0
)