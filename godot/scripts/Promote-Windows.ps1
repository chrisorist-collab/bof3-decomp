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
