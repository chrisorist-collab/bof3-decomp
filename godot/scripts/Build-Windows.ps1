param(
 [string]$Godot = $env:BOF3_GODOT,
 [string]$Template = $env:BOF3_GODOT_TEMPLATE,
 [string]$ClassicRoot = $env:BOF3_CLASSIC_ROOT,
 [string]$Media = $env:BOF3_ONLINE_MEDIA,
 [switch]$StageOnly,
 [int]$Jobs = 8
)
$ErrorActionPreference='Stop'
$repo=(Resolve-Path (Join-Path $PSScriptRoot '../..')).Path
$build=Join-Path $repo 'godot/build'
$stage=Join-Path $build 'staging'
$package=Join-Path $stage 'package'
$bin=Join-Path $repo 'godot/project/bin'
if(!$Godot){$Godot=Join-Path (Split-Path $repo -Parent) 'godot48/Godot_v4.8-stable_win64_console.exe'}
if(!$Template){$Template=Join-Path (Split-Path $Godot -Parent) 'windows_release_x86_64.exe'}
if(!$ClassicRoot){$ClassicRoot=Join-Path (Split-Path $repo -Parent) 'classic'}
$Godot=(Resolve-Path -LiteralPath $Godot).Path
$Template=(Resolve-Path -LiteralPath $Template).Path
$classic=(Resolve-Path -LiteralPath $ClassicRoot).Path
function Run([string]$exe,[string[]]$argsList) {
 & $exe @argsList
 if($LASTEXITCODE -ne 0){throw "$exe failed: $LASTEXITCODE"}
}
function Remove-Staging {
 if(Test-Path -LiteralPath $stage){
  $real=(Resolve-Path -LiteralPath $stage).Path
  if($real -ne (Join-Path (Resolve-Path -LiteralPath $build).Path 'staging') -or (Get-Item -LiteralPath $real).Attributes -band [IO.FileAttributes]::ReparsePoint){throw 'Unsafe staging path'}
  Remove-Item -LiteralPath $real -Recurse -Force
 }
}
$cmake=(Get-Command cmake.exe -ErrorAction SilentlyContinue).Source
if(!$cmake){throw 'Run Build-Windows.bat, or open an x64 Visual Studio Developer PowerShell with CMake and Ninja.'}
if(!(Get-Command cl.exe -ErrorAction SilentlyContinue)){throw 'x64 MSVC Developer environment required'}
if((& git -C $classic rev-parse HEAD).Trim() -ne '95718672cd36eeeb10e1e570a7255a75f9558ba4'){throw 'Classic dependency must be at the pinned revision documented in godot/README.md.'}
$version=(& $Godot --version | Select-Object -First 1)
if($version -notlike '4.8.stable*'){throw "Expected Godot 4.8 stable, got $version"}
$python=Join-Path $classic 'build/py/Scripts/python.exe'
if(!(Test-Path -LiteralPath $python)){throw 'Install the pinned Classic Python environment using godot/README.md.'}
Push-Location $repo
try {
 & (Join-Path $repo 'godot/sync-area-library.ps1') -Check
 New-Item -ItemType Directory -Force $build,$bin | Out-Null
 Remove-Staging
 New-Item -ItemType Directory "$stage/game-project/bin","$stage/editor-project","$package/runtime/bin","$package/licenses" | Out-Null
 foreach($mode in @('debug','release')){
  $type=if($mode -eq 'debug'){'Debug'}else{'Release'}
  Run $cmake @('-S',$repo,'-B',"$repo/build/godot-$mode",'-G','Ninja','-DBUILD_GODOT_EXTENSION=ON',"-DGODOTCPP_TARGET=template_$mode","-DCMAKE_BUILD_TYPE=$type","-Dhost_bin=$bin")
  Run $cmake @('--build',"$repo/build/godot-$mode",'--target','bof3_host','--parallel',"$Jobs")
 }
 Push-Location $classic
 try {
  Run $cmake @('--preset','windows-x64-msvc','-B','build/godot',"-DPython3_EXECUTABLE=$python","-DFETCHCONTENT_SOURCE_DIR_DECOMP=$repo","-DCMAKE_PROJECT_bof3-classic_INCLUDE=$repo/godot/runtime/classic.cmake","-DBOF3_GODOT_RUNTIME_BIN=$bin")
  Run $cmake @('--build','build/godot','--target','bof3_runtime','bof3_game_hosted','--parallel',"$Jobs")
 } finally {Pop-Location}
 foreach($name in @('bof3_host.debug.dll','bof3_host.release.dll','bof3_runtime.dll','bof3_game_hosted.dll','libcrypto-3-x64.dll')){
  Copy-Item -LiteralPath (Join-Path $bin $name) -Destination "$stage/game-project/bin"
 }
 foreach($pair in @(@('project','game-project'),@('area-editor','editor-project'))){
  $src=Join-Path $repo ('godot/'+$pair[0]);$dest=Join-Path $stage $pair[1]
  Get-ChildItem -LiteralPath $src -File | Where-Object {$_.Extension -in @('.gd','.uid','.tscn','.json','.gdextension','.godot','.cfg') -and $_.Name -ne 'override.cfg'} | ForEach-Object {Copy-Item -LiteralPath $_.FullName -Destination $dest}
  $preset=Join-Path $dest 'export_presets.cfg'
  $config=[IO.File]::ReadAllText($preset).Replace('custom_template/release=""','custom_template/release="'+$Template.Replace('\','/')+'"')
  [IO.File]::WriteAllText($preset,$config)
 }
 Run $Godot @('--headless','--editor','--path',"$stage/game-project",'--quit-after','120')
 Run $Godot @('--headless','--path',"$stage/game-project",'--','--smoke-test')
 Run $Godot @('--headless','--path',"$stage/game-project",'--export-release','Windows x64',"$package/runtime/BOF3-Online-Playtest.exe")
 Run $Godot @('--headless','--path',"$stage/editor-project",'--export-release','Windows x64',"$package/BOF3-Area-Editor-Preview.exe")
 foreach($name in @('bof3_runtime.dll','bof3_game_hosted.dll','libcrypto-3-x64.dll')){
  Copy-Item -LiteralPath (Join-Path $bin $name) -Destination "$package/runtime/bin" -Force
 }
 if(!(Test-Path "$package/runtime/bof3_host.release.dll")){Copy-Item -LiteralPath "$bin/bof3_host.release.dll" -Destination "$package/runtime"}
 Copy-Item -LiteralPath "$PSScriptRoot/Play BOF3.bat","$PSScriptRoot/Start ONLINE Server.bat" -Destination $package
 Copy-Item -LiteralPath "$repo/godot/Windows-Quickstart.txt" -Destination "$package/QUICKSTART.txt"
 Copy-Item -LiteralPath "$repo/LICENSE" -Destination "$package/licenses/Decomp-LICENSE.txt"
 Copy-Item -LiteralPath "$repo/NOTICE" -Destination "$package/licenses/Decomp-NOTICE.txt"
 foreach($name in @('LICENSE','NOTICE','NOTICE-game')){Copy-Item -LiteralPath (Join-Path $classic $name) -Destination ("$package/licenses/Classic-"+$name+'.txt')}
 Copy-Item -LiteralPath "$repo/godot/godot-cpp/LICENSE.md" -Destination "$package/licenses/godot-cpp-LICENSE.txt"
 Get-ChildItem -LiteralPath "$repo/godot/licenses" -File | ForEach-Object {Copy-Item -LiteralPath $_.FullName -Destination "$package/licenses"}
 $sslLicense=Join-Path $env:ProgramFiles 'Git/mingw64/share/licenses/openssl/LICENSE'
 if(Test-Path -LiteralPath $sslLicense){Copy-Item -LiteralPath $sslLicense -Destination "$package/licenses/OpenSSL-LICENSE.txt"}else{throw 'Provide OpenSSL license notice from the installed provider.'}
 $hashes=Get-ChildItem -LiteralPath $package -File -Recurse | ForEach-Object {[ordered]@{path=$_.FullName.Substring($package.Length+1).Replace('\','/');sha256=(Get-FileHash -LiteralPath $_.FullName).Hash.ToLowerInvariant()}}
 $protocol=[int]([regex]::Match([IO.File]::ReadAllText("$repo/godot/project/online_protocol.gd"),'const VERSION := (\d+)').Groups[1].Value)
 $manifest=[ordered]@{commit=(& git rev-parse HEAD).Trim();dirty=[bool](& git status --porcelain);protocol=$protocol;godot=$version;classic=(& git -C $classic rev-parse HEAD).Trim();godot_cpp='7d69bf214ce5f4bd2a75ce9047f606bdd536e679';template_sha256=(Get-FileHash -LiteralPath $Template).Hash.ToLowerInvariant();files=@($hashes)}
 $manifest | ConvertTo-Json -Depth 6 | Set-Content -LiteralPath "$package/build-manifest.json" -Encoding UTF8
 Run "$package/runtime/BOF3-Online-Playtest.exe" @('--headless','--','--smoke-test')
 Run "$package/BOF3-Area-Editor-Preview.exe" @('--headless','--quit-after','60')
 if($Media){
  $mediaPath=(Resolve-Path -LiteralPath $Media).Path
  $check=Join-Path $stage 'codec-check'
  New-Item -ItemType Directory $check | Out-Null
  Run $Godot @('--headless','--path',"$stage/editor-project",'--script','res://test_codec.gd','--',$mediaPath,$check)
  Run $Godot @('--headless','--path',"$stage/editor-project",'--script','res://test_actor_edit.gd','--',$mediaPath,$check)
  Run $Godot @('--headless','--path',"$stage/editor-project",'--script','res://test_weld.gd','--',$mediaPath)
 }
 if(!$StageOnly){& "$PSScriptRoot/Promote-Windows.ps1"}
 Write-Host 'BOF3 Windows build ready.'
} finally {Pop-Location}
