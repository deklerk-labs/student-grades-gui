# Run in Windows PowerShell with Visual Studio 2022 and C++/CLI support.
[CmdletBinding()]
param()

$ErrorActionPreference = 'Stop'
Set-Location (Split-Path -Parent $PSScriptRoot)
$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
if (!(Test-Path $vswhere)) { throw 'Install Visual Studio 2022 Build Tools first.' }
$vs = & $vswhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 Microsoft.VisualStudio.Component.VC.CLI.Support -property installationPath
if (!$vs) { throw 'Install Desktop development with C++ plus C++/CLI support (v143) and .NET Framework 4.8 targeting pack.' }
$msbuild = Join-Path $vs 'MSBuild\Current\Bin\MSBuild.exe'
& $msbuild StudentGradesGui.vcxproj /t:Rebuild /p:Configuration=Release /p:Platform=x64 /m
if ($LASTEXITCODE -ne 0) { throw 'MSBuild failed.' }
if (!(Test-Path 'build/Release/StudentGradesGui.exe')) { throw 'Expected executable not found.' }
Write-Host 'Windows application built: build/Release/StudentGradesGui.exe'
