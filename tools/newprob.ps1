param([Parameter(Mandatory=$true)][string]$Num)

$n = 0
if(-not [int]::TryParse($Num, [ref]$n)){
    Write-Host "[ERROR] need a problem number, e.g.  newp 1013" -ForegroundColor Red
    exit 1
}

$title = "problem $n"
$db = 'D:\IC-2026\tools\problems.json'
if(Test-Path $db){
    try {
        $json = Get-Content -LiteralPath $db -Raw -Encoding UTF8 | ConvertFrom-Json
        $v = $json."$n"
        if($v){ $title = $v[0] }
    } catch {}
}

$ch = [math]::Floor($n / 100) - 9
if($ch -lt 1){ $ch = 1 }
$dir  = "D:\IC-2026\01-c\ch{0:D2}" -f [int]$ch
New-Item -ItemType Directory -Force -Path $dir | Out-Null

$file = Join-Path $dir ("p{0}.c" -f $n)

if(Test-Path $file){
    Write-Host "[exists] $file" -ForegroundColor Yellow
} else {
    $tpl = Get-Content -LiteralPath 'D:\IC-2026\01-c\template.c' -Raw -Encoding UTF8
    $header = "/* $n  $title */`r`n`r`n"
    [IO.File]::WriteAllText($file, ($header + $tpl), (New-Object System.Text.UTF8Encoding($false)))
    Write-Host "[created] $file" -ForegroundColor Green
    Write-Host "          $title" -ForegroundColor DarkGray
}

Start-Process 'D:\Apps\VSCode\Code.exe' -ArgumentList $file