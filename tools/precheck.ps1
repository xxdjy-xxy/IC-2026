param([Parameter(Mandatory=$true)][string]$File)

if(-not (Test-Path -LiteralPath $File)){
    Write-Host "[ERROR] file not found: $File" -ForegroundColor Red
    exit 1
}

$lines = Get-Content -LiteralPath $File
$problems = New-Object System.Collections.ArrayList

for($i=0; $i -lt $lines.Count; $i++){
    $raw = $lines[$i]
    $n = $i + 1
    if($raw -match '^\s*(//|/\*)'){ continue }
    if($raw -notmatch 'printf\s*\('){ continue }
    if($raw -match 'printf\s*\(\s*"((?:[^"\\]|\\.)*)"'){
        $fmt = $Matches[1]
        if($fmt -notmatch '\\n'){
            [void]$problems.Add("L$n  no \n  |  " + $raw.Trim())
        }
    }
}

Write-Host ""
Write-Host "==== precheck ====" -ForegroundColor Cyan
Write-Host ("file: " + $File)
Write-Host ""
Write-Host "--- all printf lines ---" -ForegroundColor Yellow
for($i=0; $i -lt $lines.Count; $i++){
    if($lines[$i] -match 'printf\s*\('){
        Write-Host ("L{0}: {1}" -f ($i+1), $lines[$i].Trim())
    }
}
Write-Host ""

if($problems.Count -eq 0){
    Write-Host "[OK] every printf format string ends with \n" -ForegroundColor Green
    Write-Host "     now compare with sample output char by char" -ForegroundColor DarkGray
    exit 0
}

Write-Host ("[WARN] " + $problems.Count + " printf line(s) missing \n:") -ForegroundColor Red
foreach($p in $problems){ Write-Host ("  " + $p) -ForegroundColor Red }
Write-Host ""
Write-Host "If one of them is a debug print, delete it or use fprintf(stderr,...)" -ForegroundColor DarkGray
exit 1