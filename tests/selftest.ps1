# Runs the built-in end-to-end self-test: draws with posted mouse messages (the real mouse is not
# moved), reads pixels back from the screen with CAPTUREBLT (what a screen capture sees), checks
# undo, pass-through, clear, highlighter blending and the laser fade. Needs an interactive desktop.
$ErrorActionPreference = 'Stop'
$root = Split-Path $PSScriptRoot -Parent
$exe = Join-Path $root 'OpenScreenDraw.exe'
$log = Join-Path $root 'selftest.log'
if (-not (Test-Path $exe)) { throw "Build first: build.cmd" }
Remove-Item $log -ErrorAction Ignore
$p = Start-Process $exe -ArgumentList '--selftest' -PassThru
if (-not $p.WaitForExit(60000)) { Stop-Process -Id $p.Id; throw 'self-test timed out after 60 s' }
if (Test-Path $log) { Get-Content $log } else { Write-Host 'no selftest.log written' }
if ($p.ExitCode -ne 0) { throw "self-test failed, exit code $($p.ExitCode)" }
Write-Host 'self-test passed'
