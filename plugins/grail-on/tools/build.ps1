param(
    [Parameter(Mandatory=$true)][string]$BuildDirectory,
    [Parameter(Mandatory=$true)][string]$SdkDirectory,
    [Parameter(Mandatory=$true)][string]$VsDevCmd,
    [string]$CompiledTablesDirectory
)
$ErrorActionPreference='Stop'
$sourceRoot=[IO.Path]::GetFullPath((Join-Path $PSScriptRoot '..'))
$buildRoot=[IO.Path]::GetFullPath($BuildDirectory)
$sdkRoot=[IO.Path]::GetFullPath($SdkDirectory)
if($buildRoot -eq $sourceRoot -or $buildRoot.StartsWith($sourceRoot+[IO.Path]::DirectorySeparatorChar,[StringComparison]::OrdinalIgnoreCase)){throw 'Build outside source.'}
if(!(Test-Path -LiteralPath $VsDevCmd) -or !(Test-Path -LiteralPath "$sdkRoot/include/D2RLPlugin/api.h")){throw 'SDK/toolchain missing.'}
New-Item -ItemType Directory -Force -Path $buildRoot | Out-Null
# Keep generated PNG arrays outside source; retain the upstream art files.
$panels=[Text.StringBuilder]::new()
foreach($entry in @(@('grailon_panel_png','stash_tall.png'),@('grailon_panel_lowend_png','stash_tall.lowend.png'))){
    $bytes=[IO.File]::ReadAllBytes((Join-Path $sourceRoot ('src/art/'+$entry[1])))
    [void]$panels.Append("alignas(16) const unsigned char $($entry[0])[] = {`n")
    for($offset=0;$offset -lt $bytes.Length;$offset+=32){
        $end=[Math]::Min($offset+32,$bytes.Length)
        for($index=$offset;$index -lt $end;$index++){
            if($index -gt $offset){[void]$panels.Append(',')}
            [void]$panels.Append('0x').Append($bytes[$index].ToString('x2'))
        }
        if($end -lt $bytes.Length){[void]$panels.Append(',')}
        [void]$panels.Append("`n")
    }
    [void]$panels.Append("};`nconst unsigned char* const $($entry[0])_end = $($entry[0]) + sizeof($($entry[0]));`n`n")
}
[IO.File]::WriteAllText((Join-Path $buildRoot 'embedded_panels.inc'),$panels.ToString(),[Text.UTF8Encoding]::new($false))
$common="/nologo /std:c++20 /permissive- /EHsc /utf-8 /O2 /Ob2 /MT /Brepro /DWIN32_LEAN_AND_MEAN /DNOMINMAX /DUNICODE /D_UNICODE /D_CRT_SECURE_NO_WARNINGS /I`"$sdkRoot\include`" /I`"$buildRoot`""
$testArguments=if($CompiledTablesDirectory){'"'+[IO.Path]::GetFullPath($CompiledTablesDirectory)+'"'}else{''}
$batch=@"
@echo off
setlocal
call "$VsDevCmd" -no_logo -arch=x64 -host_arch=x64
if errorlevel 1 exit /b 1
cd /d "$sourceRoot\src"
cl.exe $common /W3 /DNDEBUG /c plugin.cpp /Fo"$buildRoot\plugin.obj"
if errorlevel 1 exit /b 1
rc.exe /nologo /I"$sdkRoot\include" /I. /fo"$buildRoot\plugin.res" plugin.rc
if errorlevel 1 exit /b 1
link.exe /nologo /DLL /INCREMENTAL:NO /Brepro /OPT:REF /OPT:ICF /DYNAMICBASE /NXCOMPAT /MACHINE:X64 /OUT:"$buildRoot\d2rl-grail-on.dll" "$buildRoot\plugin.obj" "$buildRoot\plugin.res" version.lib shell32.lib ole32.lib uuid.lib user32.lib
if errorlevel 1 exit /b 1
cl.exe $common /W4 /WX "$sourceRoot\tests\store_create_bridge_tests.cpp" /Fo"$buildRoot\bridge-tests.obj" /Fe"$buildRoot\bridge-tests.exe" /link /INCREMENTAL:NO
if errorlevel 1 exit /b 1
"$buildRoot\bridge-tests.exe"
if errorlevel 1 exit /b 1
cl.exe $common /W4 /WX "$sourceRoot\tests\saved_item_bits_tests.cpp" /Fo"$buildRoot\saved-tests.obj" /Fe"$buildRoot\saved-tests.exe" /link /INCREMENTAL:NO
if errorlevel 1 exit /b 1
"$buildRoot\saved-tests.exe"
if errorlevel 1 exit /b 1
cl.exe $common /W3 /DNDEBUG "$sourceRoot\tests\runeword_hint_tests.cpp" /Fo"$buildRoot\hint-tests.obj" /Fe"$buildRoot\hint-tests.exe" /link version.lib shell32.lib ole32.lib uuid.lib user32.lib /INCREMENTAL:NO
if errorlevel 1 exit /b 1
"$buildRoot\hint-tests.exe" $testArguments
exit /b %errorlevel%
"@
$batchPath=Join-Path $buildRoot 'build-release.cmd'
[IO.File]::WriteAllText($batchPath,$batch,[Text.UTF8Encoding]::new($false))
& cmd.exe /d /c $batchPath
if($LASTEXITCODE -ne 0){throw "Build/tests failed ($LASTEXITCODE)."}
$dll=Get-Item -LiteralPath (Join-Path $buildRoot 'd2rl-grail-on.dll')
if($dll.VersionInfo.FileVersion -ne '1.0.0' -or $dll.VersionInfo.ProductVersion -ne '1.0.0' -or $dll.VersionInfo.CompanyName -ne 'Wild Healer'){throw 'Metadata mismatch'}
$dll | Select-Object FullName,@{n='FileVersion';e={$_.VersionInfo.FileVersion}},@{n='ProductVersion';e={$_.VersionInfo.ProductVersion}},@{n='Author';e={$_.VersionInfo.CompanyName}} | Format-List
Get-FileHash -LiteralPath $dll.FullName -Algorithm SHA256
