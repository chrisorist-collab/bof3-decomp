param([string]$Godot=$env:BOF3_GODOT,[string]$Template=$env:BOF3_GODOT_TEMPLATE)
$ErrorActionPreference='Stop'
$repo=(Resolve-Path (Join-Path $PSScriptRoot '../..')).Path
$build=Join-Path $repo 'godot/build'
$stage=Join-Path $build 'editor-staging'
$current=Join-Path $build 'editor-current'
if(!$Godot){$Godot=Join-Path (Split-Path $repo -Parent) 'godot48/Godot_v4.8-stable_win64_console.exe'}
if(!$Template){$Template=Join-Path (Split-Path $Godot -Parent) 'windows_release_x86_64.exe'}
$Godot=(Resolve-Path -LiteralPath $Godot).Path;$Template=(Resolve-Path -LiteralPath $Template).Path
function Run([string]$exe,[string[]]$argv){& $exe @argv;if($LASTEXITCODE -ne 0){throw "$exe exited $LASTEXITCODE"}}
Push-Location $repo
$oldSettings=$env:BOF3_EDITOR_SETTINGS_PATH
try {
 if((git status --porcelain)){throw 'Commit or stash source changes before producing a revision-bound editor build.'}
 $commit=(git rev-parse HEAD).Trim()
 New-Item -ItemType Directory -Force $build|Out-Null
 if(Test-Path -LiteralPath $stage){
  $expected=Join-Path (Resolve-Path -LiteralPath $build).Path 'editor-staging'
  $actual=(Resolve-Path -LiteralPath $stage).Path
  if($actual -ne $expected -or ((Get-Item -LiteralPath $actual).Attributes -band [IO.FileAttributes]::ReparsePoint)){throw 'Unsafe editor stage path.'}
  Remove-Item -LiteralPath $actual -Recurse -Force
 }
 New-Item -ItemType Directory -Force "$stage/project","$stage/package"|Out-Null
 Get-ChildItem -LiteralPath 'godot/area-editor' -File|Where-Object {$_.Extension -in @('.gd','.uid','.tscn','.json','.gdextension','.godot','.cfg') -and $_.Name -ne 'override.cfg'}|ForEach-Object {Copy-Item -LiteralPath $_.FullName -Destination "$stage/project"}
 $preset="$stage/project/export_presets.cfg";[IO.File]::WriteAllText($preset,[IO.File]::ReadAllText($preset).Replace('custom_template/release=""','custom_template/release="'+$Template.Replace('\','/')+'"'))
 $env:BOF3_EDITOR_SETTINGS_PATH="$stage/smoke-prefs.cfg"
 Run $Godot @('--headless','--path',"$stage/project",'--editor','--import','--quit')
 Run $Godot @('--headless','--path',"$stage/project",'--export-release','Windows x64',"$stage/package/BOF3-Area-Editor-Standalone.exe")
 $proc=Start-Process -FilePath "$stage/package/BOF3-Area-Editor-Standalone.exe" -ArgumentList '--headless --quit-after 60' -WindowStyle Hidden -PassThru -RedirectStandardOutput "$stage/smoke.log" -RedirectStandardError "$stage/smoke.err"
 if(!$proc.WaitForExit(60000)){$proc.Kill();throw 'Editor smoke timeout.'};$proc.WaitForExit();if($proc.ExitCode -ne 0){throw "Editor smoke exited $($proc.ExitCode)"}
 if((git status --porcelain) -or (git rev-parse HEAD).Trim() -ne $commit){throw 'Source changed during the build.'}
 Copy-Item -LiteralPath 'godot/AREA-EDITOR-STANDALONE.md' -Destination "$stage/package"
 $exeHash=(Get-FileHash -LiteralPath "$stage/package/BOF3-Area-Editor-Standalone.exe").Hash
 $runtimeManifest='godot/build/current/build-manifest.json';$runtimeCommit=$null;$runtimeProtocol=$null
 if(Test-Path -LiteralPath $runtimeManifest){$runtime=Get-Content -LiteralPath $runtimeManifest -Raw|ConvertFrom-Json;$runtimeCommit=$runtime.commit;$runtimeProtocol=$runtime.protocol}
 @{commit=$commit;standalone_only=$true;multiplayer_qualification='deferred';editor_sha256=$exeHash;current_game_protocol=$runtimeProtocol;current_game_commit=$runtimeCommit;built_at=(Get-Date).ToUniversalTime().ToString('o')}|ConvertTo-Json | Set-Content "$stage/package/editor-build-manifest.json"
 if(Test-Path -LiteralPath $current){$resolved=(Resolve-Path -LiteralPath $current).Path;if($resolved -ne (Join-Path (Resolve-Path -LiteralPath $build).Path 'editor-current') -or ((Get-Item -LiteralPath $resolved).Attributes -band [IO.FileAttributes]::ReparsePoint)){throw 'Unsafe editor destination.'}}
 New-Item -ItemType Directory -Force $current|Out-Null
 # Copy only this standalone product. The existing game/server package remains unchanged.
 foreach($name in @('BOF3-Area-Editor-Standalone.exe','AREA-EDITOR-STANDALONE.md','editor-build-manifest.json')){Copy-Item -LiteralPath "$stage/package/$name" -Destination "$current/$name" -Force}
 if((Get-FileHash -LiteralPath "$current/BOF3-Area-Editor-Standalone.exe").Hash -ne $exeHash){throw 'Installed editor hash mismatch.'}
 Write-Host "Standalone editor ready: $current/BOF3-Area-Editor-Standalone.exe"
} finally {$env:BOF3_EDITOR_SETTINGS_PATH=$oldSettings;Pop-Location}
