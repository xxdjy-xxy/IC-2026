@echo off
rem Wrapper so you can run this without changing PowerShell's execution policy.
rem Usage:  build.bat work\d01\hello.c
rem         build.bat work\d15\sort_project -Release
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0build.ps1" %*
