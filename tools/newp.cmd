@echo off
if "%~1"=="" (
  echo Usage: newp 1013
  exit /b 1
)
powershell -NoProfile -ExecutionPolicy Bypass -File "D:\IC-2026\tools\newprob.ps1" -Num %~1