# Launch Guitar Rig 6 (ASIO4ALL) with stale lock cleanup.
$lock = Join-Path $env:LOCALAPPDATA 'Native Instruments\Guitar Rig 6\Database\gr6dbLock'
if (Test-Path $lock) { Remove-Item -Force $lock }
$exe = 'C:\Program Files\Native Instruments\Guitar Rig 6\Guitar Rig 6.exe'
Start-Process -FilePath $exe
Write-Host "Started Guitar Rig 6"
