# Measures the idle footprint: starts OpenScreenDraw, waits for it to settle, samples memory and
# the CPU time used over a quiet interval, then quits it with --quit.
param([int]$Settle = 3, [int]$Window = 10)
$ErrorActionPreference = 'Stop'
$exe = Join-Path (Split-Path $PSScriptRoot -Parent) 'OpenScreenDraw.exe'
if (-not (Test-Path $exe)) { throw "Build first: build.cmd" }
$p = Start-Process $exe -PassThru
Start-Sleep -Seconds $Settle
$a = Get-Process -Id $p.Id
$cpu0 = $a.TotalProcessorTime.TotalMilliseconds
Start-Sleep -Seconds $Window
$b = Get-Process -Id $p.Id
[pscustomobject]@{
    'working set (KB)' = [math]::Round($b.WorkingSet64 / 1KB)
    'private (KB)'     = [math]::Round($b.PrivateMemorySize64 / 1KB)
    'threads'          = $b.Threads.Count
    "CPU ms in $Window s" = [math]::Round($b.TotalProcessorTime.TotalMilliseconds - $cpu0, 1)
    'exe size (bytes)' = (Get-Item $exe).Length
} | Format-List
Start-Process $exe -ArgumentList '--quit' -Wait
if (-not $p.WaitForExit(5000)) { throw 'did not quit' }
