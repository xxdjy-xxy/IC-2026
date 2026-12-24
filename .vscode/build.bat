@echo off
setlocal
set "PATH=D:\Apps\msys64\ucrt64\bin;%PATH%"
if "%~1"=="" (echo [ERROR] no file & exit /b 1)

gcc -Wall -Wextra -g -std=c17 -o "%~dpn1.exe" "%~1"
if errorlevel 1 (
  echo.
  echo [COMPILE FAILED]  see errors above
  exit /b 1
)
echo.
echo [COMPILE OK]  %~dpn1.exe

powershell -NoProfile -ExecutionPolicy Bypass -File "D:\IC-2026\tools\precheck.ps1" -File "%~1"
set CHK=%errorlevel%
if not "%CHK%"=="0" echo [FORMAT WARN]  some printf lines do not end with \n. Fix them before submit.
exit /b 0