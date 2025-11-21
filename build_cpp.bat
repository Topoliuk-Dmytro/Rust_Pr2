@echo off
REM Компіляція C++ програми для Windows

g++ -std=c++11 -O2 -Wall -o matrix_minor_cpp.exe main.cpp -lpsapi

if %ERRORLEVEL% EQU 0 (
    echo Компіляція успішна! Запустіть: matrix_minor_cpp.exe
) else (
    echo Помилка компіляції!
)

