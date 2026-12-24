@echo off
rem Run the environment self-check.
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0check.ps1"
pause
