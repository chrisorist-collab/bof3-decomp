# Subsystems

Which part of `src/` does which job, which records and headers it owns, and how much readability debt it holds. The path rules are in [layout](layout.md). The metrics are defined by `tools/checks/quality.py` (see its module docstring); `tools/README.md` lists the commands.

## Map

Every `src/` directory belongs to one row (the engine rows follow `src/engine/<module>`), except `overlays/area/area175` to `area185`: the Area row and the Fairy Village row both name them. A `Name.inc.c` shared body sits at the folder named in its row.

| Subsystem        | `src/` directories                                                                  | Main records                                                                                               | Headers that declare them                                                                   | Shared helpers                                                                       |
| ---------------- | ----------------------------------------------------------------------------------- | ---------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------ |
| System           | `engine/sys`                                                                        | `ScratchPad`, `Thread`, `InterruptHooks`, `GameRequest`                                                    | `sys/*.h`, `slus/system.h`                                                                  | `common/util.h`, `common/geometry.h`, `platform/*.h`                                 |
| Input            | `engine/input`                                                                      | none                                                                                                       | `slus/system.h`                                                                             | `platform/*.h`                                                                       |
| Disc             | `engine/cd`                                                                         | none                                                                                                       | `sys/cd.h`, `sys/lz77.h`                                                                    | `platform/psx/psyq/*.h`                                                              |
| EMI              | `engine/emi`                                                                        | `EMILoaderState`                                                                                           | `sys/emi.h`                                                                                 | `platform/psx/psyq/*.h`                                                              |
| Graphics         | `engine/gfx`                                                                        | `PaletteFade`                                                                                              | `gfx/*.h`                                                                                   | `platform/psx/psyq/*.h`                                                              |
| Sound            | `engine/sound`                                                                      | `XAState`                                                                                                  | `slus/sound.h`, `audio/*.h`                                                                 | `platform/psx/psyq/*.h`                                                              |
| SDK              | `engine/sdk`                                                                        | none                                                                                                       | `platform/psx/psyq/*.h`                                                                     | `platform/psx/psyq/*.h`                                                              |
| Actor            | `engine/actor`                                                                      | `Actor`, `SpawnedActor`                                                                                    | `sys/actor.h`, `slus/actor.h`, `game/spawn.h`                                               | `common/util.h`                                                                      |
| Area engine      | `engine/area`                                                                       | `Encounter`                                                                                                | `slus/area.h`, `game/enemy.h`                                                               | `common/facing.h`                                                                    |
| Camera           | `engine/camera`                                                                     | none                                                                                                       | `slus/area.h`                                                                               | none                                                                                 |
| World map        | `engine/worldmap`                                                                   | none                                                                                                       | `slus/area.h`                                                                               | none                                                                                 |
| UI               | `engine/ui`                                                                         | `TextCommand`                                                                                              | `slus/ui.h`, `game/text.h`                                                                  | `shared/*.h`                                                                         |
| Party            | `engine/party`                                                                      | `Character`, `Enemy`, `Item`, `Ability`, `Gene`                                                            | `slus/party.h`, `game/character.h`, `game/item.h`, `game/ability.h`                         | `common/util.h`                                                                      |
| Game state       | `engine/state`                                                                      | `SceneEventMode`, `Fairy`                                                                                  | `slus/exports.h`, `game/functions.h`, `game/game.h`, `game/fairy.h`                         | the executable's helpers                                                             |
| Engine images    | `engine/slus`, `engine/game`                                                        | none                                                                                                       | `engine/slus/slus.h`, `slus/data.h`, `slus/functions.h`                                     | named source units and data tables of the two images                                 |
| Shared bodies    | `shared`                                                                            | none                                                                                                       | the `Name.h` bodies themselves, `shared/etc.h`                                              | used by two or more overlay groups                                                   |
| Area             | `overlays/area` (`area<NNN>/<slot>`; `area175` to `area185` count as Fairy Village) | `AreaActorDef`, `AreaMapBundle`, `AreaLoad`, `AreaVertex`, `AreaTrail`, `WorldMapMarker`, `Fishing*`       | `area/area.h`, `area/map.h`, `area/fishing.h`, `overlays/area/area.h`, `area<NNN>_<slot>.h` | `overlays/area/Actor_*.h`, `Area_*.h`                                                |
| Battle           | `overlays/battle` (`battle`, `batl_end`, `batl_ovr`)                                | `BattleWork`, `BattleEffect`, `EnemyBattler`, `BattlePanel`, `BattleSelection`, `BattleDrops`              | `battle/records.h`, `battle/handlers.h`, `overlays/battle/battle.h`, `battle_<slot>.h`      | `Battle_*.h` in the image folders                                                    |
| Battle magic     | `overlays/bmagic` (`magic<NNN>`)                                                    | `MagicModule`, `BMagicEffect`, `TrailPoint`, `MagicModuleStepHandlers`                                     | `battle/bmagic.h`, `battle/handlers.h`, `overlays/bmagic/bmagic.h`                          | `overlays/bmagic/Effect_*.h`, `BMagic_*.h`                                           |
| Boss             | `overlays/boss` (`boss<NNN>`)                                                       | `Boss054ModeHandlers`, `Boss055ScriptIds`                                                                  | `overlays/boss/boss.h`, `battle/records.h`, `boss<NNN>_<slot>.h`                            | `overlays/boss/Boss_*.h`                                                             |
| Fairy Village    | `overlays/commu` (`commu00` to `commu05`), `overlays/area/area175` to `area185`     | `FairyVillage`, `FairyVariant`, `Fairy`, `FairyGift`                                                       | `game/fairy.h`, `commu00_00.h`                                                              | `overlays/commu/Commu_*.h`, `Fairy_*.h`, `overlays/area/Fairy*.h` (28 answer bodies) |
| Menu             | `overlays/menu` (`bate`, `shisu`, `shop`, `sisyou`, `start`)                        | `MenuPanelTask`, `MenuChoicePanel`, `SaveSlotRow`, `MenuListPanel`, `SaveFile`, `GameClock`, `MasterSkill` | `menu/*.h`, `bate_00.h`, `shop_00.h`, `sisyou_00.h`, `start_<slot>.h`                       | `overlays/menu/Menu_*.h`, `Char_*.h`, `Item_*.h`                                     |
| Player character | `overlays/plchar`                                                                   | `Actor`, `ActorFlags`, `ActorRange`                                                                        | `sys/actor.h`, `overlays/plchar/plchar.h`                                                   | `overlays/plchar/Char_*.h`                                                           |
| Scenario         | `overlays/scenario` (`scena<NN>`, `sce<NN>ef<N>`)                                   | `ScenarioState`, `PartyState`, `SceneRequest`, `SceneEffect`, `OverlayHeader`                              | `scenario/*.h`, `overlays/scenario/scenario.h`, `scena<NN>_<slot>.h`                        | `overlays/scenario/Scene_*.h`                                                        |
| Title            | `overlays/title` (`game`)                                                           | `InputFlags`, `GameUIBannerState`                                                                          | `game_01.h`, `menu/gameui.h`                                                                | the executable's helpers                                                             |
| Logo             | `logo`                                                                              | none of its own                                                                                            | `logo/logo.h`, `sys/*.h`                                                                    | `platform/*.h`, `platform/psx/psyq/*.h`                                              |

The Menu row's `shop` folder keeps the disc name SHOP.EMI, which is not only the shop. Its `g_MenuScreenStepHandlers` run
the town screens a field actor or `Scene_RunInn` opens: buying and selling (`Shop_`), the inn with its save screen
(`SAVE_`), inoculations, the party swap and skill ink. Its panels (`Menu_`) are shared with the START, BATE and
SHISU overlays.

## Debt

`tools/checks/quality.py --markdown --update` rewrites the table, and the quality gate rejects a stale table; run it before committing a change that moves a count (or in its own pull request when refreshing a stale table). `addr` counts matched functions still named `func_<ADDR>`; `names` counts `D_` and `unk_` tokens and `FIELD(...)` offset accesses in matched bodies.

<!-- quality:begin (tools/checks/quality.py --markdown) -->

| Subsystem        | Matched functions | `addr` | `names` | `casts` | `harmful` | `twins` | `pasted` |
| ---------------- | ----------------: | -----: | ------: | ------: | --------: | ------: | -------: |
| System           |                40 |      0 |       0 |       3 |         5 |       0 |        0 |
| Input            |                 1 |      0 |       0 |       0 |         0 |       0 |        0 |
| Disc             |                11 |      0 |       0 |       0 |         0 |       0 |        0 |
| EMI              |                29 |      0 |       6 |       3 |         2 |       0 |        0 |
| Graphics         |                49 |      0 |       0 |       5 |         6 |       0 |        0 |
| Sound            |                57 |      0 |      15 |       7 |         5 |       0 |        0 |
| SDK              |                 6 |      0 |       3 |       0 |         0 |       0 |        0 |
| Actor            |               228 |      0 |       1 |      33 |        12 |       0 |        0 |
| Area engine      |               239 |      0 |       0 |      55 |        25 |       0 |        0 |
| Camera           |                20 |      0 |       0 |       0 |         0 |       0 |        0 |
| World map        |                10 |      0 |       0 |       0 |         0 |       0 |        0 |
| UI               |               138 |      0 |       0 |      10 |         6 |       0 |        0 |
| Party            |               161 |      0 |       1 |       5 |        10 |       0 |        0 |
| Game state       |               171 |      0 |       7 |      22 |         5 |       0 |        0 |
| Engine images    |                 0 |      0 |       0 |       0 |         0 |       0 |        0 |
| Logo             |                12 |      0 |       1 |       0 |         0 |       0 |        0 |
| Shared bodies    |                26 |      0 |       1 |       0 |         0 |       0 |        0 |
| Area             |              2836 |      0 |      11 |      20 |        38 |       0 |        0 |
| Battle           |               964 |      0 |       7 |      14 |        46 |       0 |        0 |
| Battle magic     |              1881 |      0 |      13 |       2 |         2 |       0 |        0 |
| Boss             |               698 |      0 |      10 |       3 |         0 |       0 |        0 |
| Fairy Village    |               274 |      0 |       0 |       4 |         3 |       0 |        0 |
| Menu             |               725 |      0 |      38 |      26 |        24 |       0 |        0 |
| Player character |               251 |      0 |       0 |       0 |         1 |       0 |        0 |
| Scenario         |              1277 |      0 |      17 |       3 |         2 |       0 |        0 |
| Title            |                20 |      0 |       0 |       0 |         0 |       0 |        0 |
| Total            |             10124 |      0 |     131 |     215 |       192 |       0 |        0 |

<!-- quality:end -->
