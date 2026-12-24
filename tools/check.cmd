@echo off
if "%~1"=="" (
  echo Usage: check.cmd p1090.c
  echo   ?????????????? 01-c\ch01 ??
  exit /b 1
)
set "TARGET=%~1"
if not exist "%TARGET%" if exist "D:\IC-2026\01-c\ch01\%~1" set "TARGET=D:\IC-2026\01-c\ch01\%~1"
powershell -NoProfile -ExecutionPolicy Bypass -File "D:\IC-2026\tools\precheck.ps1" -File "%TARGET%"