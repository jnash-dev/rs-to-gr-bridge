# Restart-VBCableDevice.ps1
# Restarts VB-Audio Virtual Cable device so control-panel latency changes take effect WITHOUT reboot.
# Self-elevates to Administrator. This will briefly interrupt CABLE audio.

$principal = New-Object Security.Principal.WindowsPrincipal([Security.Principal.WindowsIdentity]::GetCurrent())
if (-not $principal.IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)) {
    $args = "-NoProfile -ExecutionPolicy Bypass -File `"$PSCommandPath`""
    Start-Process powershell -Verb RunAs -Wait -ArgumentList $args
    exit $LASTEXITCODE
}

$dev = Get-PnpDevice -FriendlyName 'VB-Audio Virtual Cable' -Class MEDIA -ErrorAction Stop | Select-Object -First 1
if (-not $dev) { throw "VB-Audio Virtual Cable device not found" }
$id = $dev.InstanceId
Write-Host "Restarting: $($dev.FriendlyName) ($id)"

& pnputil /restart-device "$id"
$ok = ($LASTEXITCODE -eq 0)
if (-not $ok) {
    Write-Host "restart-device failed, trying disable/enable..."
    & pnputil /disable-device "$id"
    $d = $LASTEXITCODE
    Start-Sleep -Seconds 1
    & pnputil /enable-device "$id"
    $e = $LASTEXITCODE
    $ok = ($d -eq 0 -and $e -eq 0)
}

Start-Sleep -Seconds 2
$status = (Get-PnpDevice -InstanceId $id).Status
Write-Host "Status: $status"
if (-not $ok) {
    Write-Warning "Device restart did NOT complete (status shows $status but a reboot/pending operation may still be required). The latency change may not have applied."
} elseif ($status -ne 'OK') {
    Write-Warning "Device status is $status (may need GR6/bridge restart or manual check)."
} else {
    Write-Host "Done. Reopen GR6/bridge if they were using CABLE."
}
