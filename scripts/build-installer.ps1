[CmdletBinding()]
param(
    [string]$CreatorName = '',
    [switch]$SkipBuild
)
$ErrorActionPreference = 'Stop'
Set-Location (Split-Path -Parent $PSScriptRoot)
if ([string]::IsNullOrWhiteSpace($CreatorName)) {
    $CreatorName = (Get-Content 'installer/creator.txt' -Raw -Encoding UTF8).Trim()
}
$CreatorName = $CreatorName.Trim()
if ($CreatorName -eq 'YOUR_NAME YOUR_SURNAME' -or
    $CreatorName -notmatch "^[\p{L}\p{M}][\p{L}\p{M} .'-]+ [\p{L}\p{M}][\p{L}\p{M} .'-]*$") {
    throw 'Set installer/creator.txt to your real first name and surname or provide -CreatorName "First Last".'
}
$creatorFolder = ($CreatorName -replace '\s+', '_')
if (!$SkipBuild) { & (Join-Path $PSScriptRoot 'build-windows.ps1') }
if (!(Test-Path 'build/Release/StudentGradesGui.exe')) { throw 'Run the Windows build first.' }

$redist = Join-Path (Get-Location) 'build/Release/vc_redist.x64.exe'
if (!(Test-Path $redist)) {
    Invoke-WebRequest -UseBasicParsing -Uri 'https://aka.ms/vs/17/release/vc_redist.x64.exe' -OutFile $redist
}
if ((Get-AuthenticodeSignature $redist).Status -ne 'Valid') {
    throw 'Microsoft Visual C++ redistributable signature validation failed.'
}
Set-Content -Path 'build/Release/creator.txt' -Value $CreatorName -Encoding UTF8
$iscc = Join-Path ${env:ProgramFiles(x86)} 'Inno Setup 6\ISCC.exe'
if (!(Test-Path $iscc)) {
    $cmd = Get-Command ISCC.exe -ErrorAction SilentlyContinue
    if ($cmd) { $iscc = $cmd.Source } else { throw 'Install Inno Setup 6 first.' }
}
& $iscc "/DCreatorName=$CreatorName" "/DCreatorFolder=$creatorFolder" 'installer/StudentGrades.iss'
if ($LASTEXITCODE -ne 0 -or !(Test-Path 'dist/StudentGradesSetup.exe')) {
    throw 'Inno Setup compilation failed.'
}
Write-Host "Installer: dist/StudentGradesSetup.exe"
Write-Host "Default destination: C:\Program Files\VVK\$creatorFolder"
