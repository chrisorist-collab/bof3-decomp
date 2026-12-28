$ErrorActionPreference='Stop'
$repo=(Resolve-Path (Join-Path $PSScriptRoot '../..')).Path
$build=(Resolve-Path "$repo/godot/build").Path
$package=(Resolve-Path "$build/staging/package").Path
if($package -ne "$build\staging\package"){throw 'Unexpected staging path'}
$current=Join-Path $build 'current'
$previous=Join-Path $build 'current.previous'
$manifest=Get-Content -LiteralPath "$package/build-manifest.json" -Raw | ConvertFrom-Json
foreach($f in $manifest.files){
 $file=(Resolve-Path -LiteralPath (Join-Path $package $f.path)).Path
 if(!$file.StartsWith($package+'\',[StringComparison]::OrdinalIgnoreCase) -or (Get-FileHash -LiteralPath $file).Hash -ne $f.sha256){throw "Staged file mismatch: $($f.path)"}
}
if(Test-Path -LiteralPath $previous){throw 'A previous promotion was interrupted; inspect current.previous before proceeding.'}
$projectBin=Join-Path $repo 'godot/project/bin'
$stagedBin=Join-Path $build 'staging/game-project/bin'
$dlls=@('bof3_host.debug.dll','bof3_host.release.dll','bof3_runtime.dll','bof3_game_hosted.dll','libcrypto-3-x64.dll')
# Probe every loaded DLL before replacing any. Godot must be closed during promotion.
foreach($name in $dlls){
 $source=Join-Path $stagedBin $name
 if(!(Test-Path -LiteralPath $source)){throw "Missing staged runtime: $name"}
 $target=Join-Path $projectBin $name
 if(Test-Path -LiteralPath $target){
  try {$handle=[IO.File]::Open($target,[IO.FileMode]::Open,[IO.FileAccess]::ReadWrite,[IO.FileShare]::None);$handle.Dispose()}
  catch {throw "Close Godot and the running game before promoting: $name"}
 }
}
if(Test-Path -LiteralPath $current){
 $resolved=(Resolve-Path -LiteralPath $current).Path
 if($resolved -ne $current -or (Get-Item -LiteralPath $current).Attributes -band [IO.FileAttributes]::ReparsePoint){throw 'Unexpected current location'}
 Move-Item -LiteralPath $current -Destination $previous
}
try{
 Move-Item -LiteralPath $package -Destination $current
 foreach($f in $manifest.files){
   if((Get-FileHash -LiteralPath (Join-Path $current $f.path)).Hash -ne $f.sha256){throw "Promotion mismatch: $($f.path)"}
 }
 New-Item -ItemType Directory -Force $projectBin | Out-Null
 foreach($name in $dlls){Copy-Item -LiteralPath (Join-Path $stagedBin $name) -Destination $projectBin -Force}
}catch{
 if(Test-Path -LiteralPath $current){Move-Item -LiteralPath $current -Destination $package}
 if(Test-Path -LiteralPath $previous){Move-Item -LiteralPath $previous -Destination $current}
 throw
}
if(Test-Path -LiteralPath $previous){
 $resolved=(Resolve-Path -LiteralPath $previous).Path
 if($resolved -ne $previous -or (Get-Item -LiteralPath $previous).Attributes -band [IO.FileAttributes]::ReparsePoint){throw 'Unexpected previous location'}
 Remove-Item -LiteralPath $resolved -Recurse -Force
}
Write-Host "Verified current protocol $($manifest.protocol) at $current"
