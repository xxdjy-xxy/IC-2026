@echo off
setlocal
set "PATH=D:\Apps\msys64\ucrt64\bin;%PATH%"
if "%~1"=="" goto usage
if not exist "%~1" goto nofile
gcc -Wall -Wextra -g -std=c17 -o "%~dpn1.exe" "%~1"
if errorlevel 1 goto failed
echo [OK] "%~dpn1.exe"
exit /b 0
:usage
echo Usage: build.cmd 01-c\ch01\hello.c
exit /b 1
:nofile
echo [NOT FOUND] %~1
exit /b 1
:failed
echo [COMPILE FAILED]
exit /b 1