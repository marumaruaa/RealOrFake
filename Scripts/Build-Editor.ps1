param([string]$EngineRoot = $env:UE_ROOT)
$ErrorActionPreference = 'Stop'
if (-not $EngineRoot) { throw 'Set UE_ROOT or pass -EngineRoot with the Unreal Engine 5.8.4 installation folder.' }
$version = Get-Content (Join-Path $EngineRoot 'Engine/Build/Build.version') -Raw | ConvertFrom-Json
if ("$($version.MajorVersion).$($version.MinorVersion).$($version.PatchVersion)" -ne '5.8.4') {
    throw 'This project requires UE 5.8.4. Do not upgrade automatically.'
}
$project = Join-Path (Split-Path $PSScriptRoot -Parent) 'RealOrFake.uproject'
& (Join-Path $EngineRoot 'Engine/Build/BatchFiles/Build.bat') RealOrFakeEditor Win64 Development "-Project=$project" -WaitMutex -NoHotReloadFromIDE
if ($LASTEXITCODE -ne 0) { throw "Editor build failed with exit code $LASTEXITCODE" }
