param([switch]$Check,[switch]$SeparateEditor)
$ErrorActionPreference='Stop'
foreach($name in @('disc_media.gd','area_identity.gd','area_program.gd','area_load_addresses.json','area_codec.gd','area_manifest.gd','world_order.gd','area_catalog.json','scene_records.gd','scene_effects.gd','asset_inventory.gd','composite_document.gd','composite_native.gd','native_mesh.gd','borrowed_material.gd','native_corner_recipe.gd','terrain_paint.gd','blank_area.gd','native_tiles.gd','native_rotation.gd','vegetation_collision.gd','reference_fidelity.gd','water_source.gd','pool_source.gd','cliff_builder.gd','room_builder.gd','room_source.gd')){
 $source=Join-Path $PSScriptRoot "area-editor/$name"
 $target=Join-Path $PSScriptRoot "project/$name"
 if($Check){
  if(!(Test-Path -LiteralPath $source) -or !(Test-Path -LiteralPath $target)){throw "Missing AREA library file: $name"}
  # Standalone-only edits remain distinct until qualified for online runtime.
  if($SeparateEditor -and $name -in @('area_codec.gd','area_manifest.gd','composite_document.gd','composite_native.gd','borrowed_material.gd','blank_area.gd','room_builder.gd','room_source.gd')){continue}
  if((Get-FileHash $source).Hash -ne (Get-FileHash $target).Hash){throw "Shared AREA library out of sync: $name"}
 } else { Copy-Item -LiteralPath $source -Destination $target }
}

# Keep the native, independently verified donor catalog derived from the shared
# source catalog. Only identities, paths, sizes, and hashes are generated.
$catalog=Get-Content -LiteralPath (Join-Path $PSScriptRoot 'area-editor/area_catalog.json') -Raw | ConvertFrom-Json
$lines=@('#pragma once','// Generated from the existing verified AREA catalog; paths and SHA-1 only.','struct AreaDonorCatalog { const char* path; const char* sha1; unsigned size; };','static constexpr AreaDonorCatalog kAreaDonorCatalog[] = {')
foreach($n in 0..199){
 $row=$catalog.PSObject.Properties[[string]$n].Value
 if(!$row -or $row.sha1 -notmatch '^[0-9a-f]{40}$' -or $row.path -notmatch '^BIN/WORLD[0-9]{2}/AREA[0-9]{3}\.EMI$'){throw "Invalid donor catalog row $n"}
 $lines+=('  {"'+$row.path+'", "'+$row.sha1+'", '+$row.size+'},')
}
$lines+='};'
$addresses=Get-Content -LiteralPath (Join-Path $PSScriptRoot 'area-editor/area_load_addresses.json') -Raw | ConvertFrom-Json
$lines+='static constexpr unsigned kAreaLoadAddresses[] = {'
foreach($n in 0..199){$address=$addresses.PSObject.Properties[[string]$n].Value;if(!$address){throw "Missing original AreaLoad address $n"};$lines+=('  '+$address+'u,')}
$lines+='};'
$expected=($lines -join "`n")+"`n"
$header=Join-Path $PSScriptRoot 'runtime/area_donor_catalog.h'
if($Check){
 if(![IO.File]::Exists($header) -or [IO.File]::ReadAllText($header).Replace("`r`n","`n") -cne $expected){throw 'Native donor catalog out of sync'}
}else{[IO.File]::WriteAllText($header,$expected,[Text.UTF8Encoding]::new($false))}
