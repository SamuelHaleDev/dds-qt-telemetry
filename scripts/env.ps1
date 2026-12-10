# Dot-source this in a PowerShell window before running the programs:
#   . .\scripts\env.ps1
# It puts the Cyclone DDS and Qt DLLs on PATH for this window only.
$root = Split-Path -Parent $PSScriptRoot
$env:PATH = "$root\.deps\install\bin;C:\Qt\6.8.3\msvc2022_64\bin;$env:PATH"
Write-Host "DDS and Qt added to PATH for this window."
