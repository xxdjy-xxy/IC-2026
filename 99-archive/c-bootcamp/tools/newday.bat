@echo off
rem Create an empty .c file for a given day.
rem Usage:  newday.bat 1 hello      ->  work\d01\hello.c
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0newday.ps1" -Day %1 -Name %2
