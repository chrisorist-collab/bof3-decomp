param([switch]$Check)
$ErrorActionPreference='Stop'
foreach($name in @('disc_media.gd','area_program.gd','area_load_addresses.json','area_codec.gd','area_manifest.gd','area_catalog.json')){
 $source=Join-Path $PSScriptRoot "area-editor/$name"
 $target=Join-Path $PSScriptRoot "project/$name"
 if($Check){
  if(!(Test-Path $target) -or (Get-FileHash $source).Hash -ne (Get-FileHash $target).Hash){throw "Shared AREA library out of sync: $name"}
 } else { Copy-Item -LiteralPath $source -Destination $target }
}
