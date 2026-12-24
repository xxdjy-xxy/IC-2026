<#
.SYNOPSIS
    Check that the C toolchain (gcc / gdb / make) is ready.

.DESCRIPTION
    Run:   tools\check.bat
    or:    powershell -NoProfile -ExecutionPolicy Bypass -File tools\check.ps1

    Compiles and runs a tiny probe program, so a green result means the whole
    "write -> compile -> run" loop works, not just that a file exists.
#>
[CmdletBinding()]
param()

$ErrorActionPreference = 'Continue'

$GccHome = 'D:\Users\xxy\Dev-Cpp\MinGW64'
$bin     = Join-Path $GccHome 'bin'

Write-Host ''
Write-Host '==== C toolchain self-check ====' -ForegroundColor Cyan
Write-Host ''

function Test-Tool {
    param([string]$Name, [string]$Exe, [string]$VersionArg = '--version')

    $path = Join-Path $bin $Exe
    if (-not (Test-Path -LiteralPath $path)) {
        Write-Host ("  [X]  {0,-6} missing: {1}" -f $Name, $path) -ForegroundColor Red
        return $null
    }

    $ver = (& $path $VersionArg 2>&1 | Select-Object -First 1)
    Write-Host ("  [OK] {0,-6} {1}" -f $Name, $ver) -ForegroundColor Green
    return $path
}

$gcc = Test-Tool -Name 'gcc'  -Exe 'gcc.exe'
$null = Test-Tool -Name 'gdb' -Exe 'gdb.exe'
$null = Test-Tool -Name 'make' -Exe 'mingw32-make.exe'

if (-not $gcc) {
    Write-Host ''
    Write-Host '  gcc not found. Edit $GccHome at the top of tools\build.ps1 and tools\check.ps1' -ForegroundColor Yellow
    Write-Host '  so that it points to your Dev-C++ MinGW64 folder.' -ForegroundColor Yellow
    exit 1
}

Write-Host ''
Write-Host '---- compile + run probe ----' -ForegroundColor Cyan

$tmpDir = Join-Path $env:TEMP ('c-check-' + [guid]::NewGuid().ToString('N').Substring(0, 8))
New-Item -ItemType Directory -Path $tmpDir -Force | Out-Null
$src = Join-Path $tmpDir 'probe.c'
$exe = Join-Path $tmpDir 'probe.exe'

@'
#include <stdio.h>
#include <limits.h>
int main(void)
{
    printf("__STDC_VERSION__ = %ldL  (201112 = C11)\n", (long)__STDC_VERSION__);
    printf("sizeof(void*)    = %d   (8 = 64-bit build)\n", (int)sizeof(void*));
    printf("INT_MAX          = %d\n", INT_MAX);
    return 0;
}
'@ | Set-Content -LiteralPath $src -Encoding ASCII

& $gcc '-std=c11' '-Wall' '-Wextra' '-o' $exe $src
if ($LASTEXITCODE -ne 0) {
    Write-Host '  [X] compile failed' -ForegroundColor Red
    Remove-Item -LiteralPath $tmpDir -Recurse -Force -ErrorAction SilentlyContinue
    exit 1
}

& $exe
Write-Host '  [OK] compile + run works' -ForegroundColor Green
Remove-Item -LiteralPath $tmpDir -Recurse -Force -ErrorAction SilentlyContinue

Write-Host ''
Write-Host '---- two settings to confirm inside Dev-C++ ----' -ForegroundColor Cyan
Write-Host '  1) Tools -> Compiler Options -> tick "add the following commands when calling the compiler"'
Write-Host '     and type:   -std=c11 -Wall -Wextra'
Write-Host '  2) keep source files ASCII-only (Chinese in .c breaks Dev-C++ 5.11 and the console)'
Write-Host ''
Write-Host '  All good. Open week1.md and start Day 1.' -ForegroundColor Green
Write-Host ''
