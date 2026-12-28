param(
 [Parameter(Mandatory=$true)][ValidateSet('Server','Client')][string]$Mode,
 [string]$OrderFile,
 [string]$Media,
 [switch]$StartBlank,
 [switch]$ValidateOnly
)
$ErrorActionPreference='Stop'
$root=(Resolve-Path -LiteralPath $PSScriptRoot).Path
if(!$OrderFile){
 Add-Type -AssemblyName System.Windows.Forms
 $picker=New-Object Windows.Forms.OpenFileDialog
 $picker.Title='Choose portable ONLINE world-order.json'
 $picker.Filter='BOF3 world order (world-order.json)|world-order.json|JSON (*.json)|*.json'
 $picker.InitialDirectory=$root
 if($picker.ShowDialog() -ne [Windows.Forms.DialogResult]::OK){exit 0}
 $OrderFile=$picker.FileName
}
$order=(Resolve-Path -LiteralPath $OrderFile).Path
$doc=Get-Content -LiteralPath $order -Raw | ConvertFrom-Json
if($doc.format -ne 'BOF3-WORLD-ORDER' -or $doc.version -ne 1 -or $doc.serial -ne 'SLUS-00422' -or $doc.world_digest -notmatch '^[0-9a-f]{64}$'){throw 'Invalid world order. Export it from Mod stack first.'}
if(!$Media -and (Test-Path -LiteralPath "$root\starter-media.txt")){
 $Media=(Get-Content -LiteralPath "$root\starter-media.txt" -TotalCount 1)
}
if($Media -and !(Test-Path -LiteralPath $Media)){$Media=''}
if($Mode -eq 'Server' -and !$Media -and !$ValidateOnly){
 Add-Type -AssemblyName System.Windows.Forms
 $folder=New-Object Windows.Forms.FolderBrowserDialog
 $folder.Description='Select your extracted original US BOF3 disc folder (Cancel to choose CUE/BIN)'
 if($folder.ShowDialog() -eq [Windows.Forms.DialogResult]::OK){$Media=$folder.SelectedPath}
 else {
  $disc=New-Object Windows.Forms.OpenFileDialog
  $disc.Title='Select your original US BOF3 CUE or BIN'
  $disc.Filter='Disc images (*.cue;*.bin)|*.cue;*.bin'
  if($disc.ShowDialog() -ne [Windows.Forms.DialogResult]::OK){exit 0}
  $Media=$disc.FileName
 }
}
$env:BOF3_ONLINE_ORDER_FILE=$order
$env:BOF3_ONLINE_MODS=''
$env:BOF3_ONLINE_MODS_ROOT=''
$env:BOF3_ONLINE_PORT='7002'
$env:BOF3_ONLINE_PLAYTEST=''
$env:BOF3_ONLINE_PLAYTEST_AREA=''
$env:BOF3_ONLINE_STARTER_PREVIOUS_ROOT=''
$env:BOF3_ONLINE_START_AREA=if($StartBlank){'9'}else{''}
$worldDir=Join-Path $env:LOCALAPPDATA ('BOF3-Online-ModStack\worlds\'+$doc.world_digest)
$env:BOF3_ONLINE_ACCOUNT_DIR=Join-Path $worldDir 'accounts'
$env:BOF3_ONLINE_CERT=Join-Path $env:BOF3_ONLINE_ACCOUNT_DIR 'server.crt'
$env:BOF3_ONLINE_RECENT_FILE=Join-Path $worldDir 'recent.json'
$env:BOF3_ONLINE_MEDIA=$Media
if($ValidateOnly){Write-Output "Validated launcher configuration. Mode=$Mode Port=7002 World=$($doc.world_digest)";exit 0}
$game=Join-Path $root 'runtime\BOF3-Online-Playtest.exe'
if(!(Test-Path -LiteralPath $game)){throw 'Missing consolidated runtime.'}
Set-Location -LiteralPath $root
if($Mode -eq 'Server'){
 Write-Host "Starting ONLINE mod stack on port 7002. The game verifies the full portable manifest."
 & $game --headless -- --online-server
 exit $LASTEXITCODE
}
if($Media){Start-Process -FilePath $game -ArgumentList @('--',"`"$Media`"") -PassThru | Out-Null}
else{Start-Process -FilePath $game -PassThru | Out-Null}
