<#
.SYNOPSIS
    Compile and run C programs with the GCC that ships with Dev-C++ 5.11.

.DESCRIPTION
    Single file :  .\tools\build.ps1 work\d01\hello.c
    Whole folder:  .\tools\build.ps1 work\d15\src        (compiles every .c in it)
    Compile only:  .\tools\build.ps1 work\d01\hello.c -NoRun

    If running .ps1 is blocked by the execution policy, use the wrapper:
        tools\build.bat work\d01\hello.c

.PARAMETER Path
    A .c file, or a directory containing .c files.

.PARAMETER NoRun
    Compile only, do not execute.

.PARAMETER Release
    Use -O2 (needed for the volatile experiment on Day 22).

.PARAMETER Extra
    Extra flags passed to gcc, e.g. -lm
#>
[CmdletBinding()]
param(
    [Parameter(Mandatory = $true, Position = 0)]
    [string]$Path,

    [switch]$NoRun,
    [switch]$Release,
    [string[]]$Extra = @()
)

$ErrorActionPreference = 'Stop'

$GccHome = 'D:\Users\xxy\Dev-Cpp\MinGW64'
$Gcc     = Join-Path $GccHome 'bin\gcc.exe'

if (-not (Test-Path -LiteralPath $Gcc)) {
    throw "gcc not found at: $Gcc   -- edit `$GccHome at the top of this script if Dev-C++ lives elsewhere."
}

$target = (Resolve-Path -LiteralPath $Path).Path

if (Test-Path -LiteralPath $target -PathType Container) {
    $sources = @(Get-ChildItem -LiteralPath $target -Filter '*.c' -File | ForEach-Object { $_.FullName })
    if ($sources.Count -eq 0) { throw "no .c files in: $target" }
    $outExe = Join-Path $target 'app.exe'
}
else {
    $sources = @($target)
    $outExe  = [System.IO.Path]::ChangeExtension($target, '.exe')
}

if ($Release) {
    $flags = @('-std=c11', '-Wall', '-Wextra', '-O2')
}
else {
    $flags = @('-std=c11', '-Wall', '-Wextra', '-g', '-O0')
}

Write-Host ''
Write-Host "  gcc    : $Gcc"          -ForegroundColor DarkGray
Write-Host "  source : $($sources.Count) file(s)" -ForegroundColor DarkGray
Write-Host "  output : $outExe"        -ForegroundColor DarkGray
Write-Host "  flags  : $($flags -join ' ')" -ForegroundColor DarkGray
Write-Host ''

& $Gcc @flags -o $outExe @sources @Extra
if ($LASTEXITCODE -ne 0) {
    Write-Host "BUILD FAILED (gcc exit $LASTEXITCODE)" -ForegroundColor Red
    exit $LASTEXITCODE
}

Write-Host 'BUILD OK' -ForegroundColor Green

if ($NoRun) { return }

Write-Host '-------------------- output --------------------' -ForegroundColor Cyan
& $outExe
$runExit = $LASTEXITCODE
Write-Host '-----------------------------------------------' -ForegroundColor Cyan

if ($runExit -eq 0) {
    Write-Host 'program exit code: 0' -ForegroundColor Green
}
else {
    Write-Host "program exit code: $runExit" -ForegroundColor Yellow
}
