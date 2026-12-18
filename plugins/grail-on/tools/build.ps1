param([Parameter(Mandatory=$true)][string]$BuildDirectory)
$ErrorActionPreference='Stop'
$sourceRoot=[IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))
cmake --preset windows-x64-release -S $sourceRoot -B ([IO.Path]::GetFullPath($BuildDirectory))
if($LASTEXITCODE){throw 'CMake configure failed'}
cmake --build ([IO.Path]::GetFullPath($BuildDirectory))
if($LASTEXITCODE){throw 'Release build failed'}
ctest --test-dir ([IO.Path]::GetFullPath($BuildDirectory)) --output-on-failure
if($LASTEXITCODE){throw 'Tests failed'}
