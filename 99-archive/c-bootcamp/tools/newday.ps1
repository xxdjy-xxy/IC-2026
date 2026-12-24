<#
.SYNOPSIS
    Create an empty .c file for a given day, with a header comment.

.EXAMPLE
    tools\newday.bat 1 hello        ->  work\d01\hello.c
    tools\newday.bat 18 ringbuf     ->  work\d01\ringbuf.c
#>
[CmdletBinding()]
param(
    [Parameter(Mandatory = $true)]
    [ValidateRange(1, 30)]
    [int]$Day,

    [Parameter(Mandatory = $true)]
    [string]$Name
)

$ErrorActionPreference = 'Stop'

$root   = Split-Path -Parent $PSScriptRoot
$dir    = Join-Path $root (Join-Path 'work' 'd01')
New-Item -ItemType Directory -Path $dir -Force | Out-Null

$file = Join-Path $dir ($Name + '.c')
if (Test-Path -LiteralPath $file) {
    Write-Host "already exists, not overwriting: $file" -ForegroundColor Yellow
    return
}

$rel = "work\d01\$Name.c"

$body = @"
/* Day $Day - $Name
 *
 * build & run:  tools\build.bat $rel
 *
 * Rules:
 *   - ASCII only (no Chinese in source: it breaks Dev-C++ 5.11 and the console)
 *   - must compile with zero warnings under -Wall -Wextra
 */

#include <stdio.h>

int main(void)
{
    printf("Day $Day - $Name\n");
    return 0;
}
"@

Set-Content -LiteralPath $file -Value $body -Encoding ASCII
Write-Host "created: $file" -ForegroundColor Green
Write-Host "run it : tools\build.bat $rel" -ForegroundColor DarkGray
