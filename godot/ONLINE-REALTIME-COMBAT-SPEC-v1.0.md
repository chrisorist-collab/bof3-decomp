# Breath of Fire III ONLINE — Real-Time Combat Revision
**Final v1.0 — design approved by Chris on December 27, 2026 (local time)**  
**Project:** BOF3 Decomp – Godot | **Mode:** ONLINE multiplayer only  
**Design references:** Original BOF3 combat/UI, PSO Episode I & II combat research, supplied PSO gameplay HUD image, and the approved BOF3 real-time combat HUD mockup

## 1. Objective

Bridge Breath of Fire III's recognizable combat, characters, abilities and presentation with Phantasy Star Online's real-time action rhythm. Players and enemies make independent decisions at any time, rather than waiting for a shared turn. Timed attack combos, cooldowns, persistent target selection and accessible shortcuts provide the responsiveness of an action RPG without losing BOF3's identity.

The goal is **BOF3 combat redesigned for real-time cooperative play**, not a port of PSO's combat rules or visual assets.

### Agreed requirements

- All combatants can initiate actions independently whenever their own action state and cooldown permit. No turn order, turn lock-in, shared ready timer or wait for another player.
- Every attack or combat ability has a cooldown. Ordinary weapon attacks have the shortest cooldown and support PSO-style timed combos.
- Attacks, spells/skills and items can be assigned to shortcuts.
- The D-pad selects and maintains a focused target. Attacking and casting use that target according to the action's eligible target type.
- Healing and recovery default to the caster unless a friendly ally is focused.
- **R1 opens the native BOF3 battle menu** for the full item and learned spell/skill lists. There is **no dedicated Select-button spell shortcut**.
- Opening menus, browsing spells/items or remapping shortcuts does not pause, slow or otherwise suspend the real-time encounter.
- Players configure their combat mappings in the normal MENU outside battle; they can quickly remap spells and items from their respective lists during battle.
- Redesign the HUD using BOF3's original visual language and the spatial organization of the supplied PSO reference.
- Keep the original single-player turn-based game intact. New combat is an ONLINE feature, isolated from retail offline rules.
- Retain BOF3's original formations, battle positions, camera and native attack movement; no free movement in the battle arena. Do not invent or ship new combatant walking, running or other character animation assets.
- Six configurable shortcuts: three visible slots in each of two banks.
- One regular Attack shortcut with a timed three-stage combo; no separate Normal/Heavy/Special input system.
- Agility affects actor recovery only, not individual cooldown duration.
- Show the currently focused enemy or ally's HP bar with exact current/max HP in the target panel. Other allies have compact health bars with no exact HP numbers until focused.
- Implement the approved BOF3 HUD mockup as the visual target, retaining its compact layout, framed panels, colors and native pixel-art aesthetic.

## 2. Battle presentation and movement

**Confirmed design:** retain BOF3's existing isometric battle scene, party/enemy positions, formation logic, battle camera, character sprites, spell effects and native attack animations. Replace the turn scheduler with concurrent actor actions. An initiating character performs its native attack movement toward its target and returns to its assigned battle position. Players do not freely move around the battle arena.

**Asset constraint:** BOF3 does not provide the battle locomotion animations needed for an unrestricted arena. Free movement would require inventing and distributing character animation assets, which is outside the authorized project design. Reuse the user-owned disc's existing idle, attack, casting, reaction, KO and return-to-position animation data. Native attack movement is action-driven, not player-controlled locomotion. No invented combatant animations or distributed game assets. Additional original UI-only graphics may be created where necessary to match BOF3's aesthetic; the concept image is a design reference, not a shipped texture or asset sheet.

Requirements:

- Keep field encounters and shared battle joining recognizable rather than automatically replacing them with seamless field combat.
- Combat remains real time while any character is moving, animating, casting, cooling down or browsing a menu.
- An animation belonging to one actor must not lock the entire fight. Different actors can attack, react, cast and recover concurrently.
- Keep the native party/enemy visibility and camera coherent, including when a guest joins an existing encounter.
- If two simultaneous visual effects would otherwise conflict, resolve the gameplay correctly at their intended times and coordinate presentation without reverting to a global turn queue. Do not fast-forward the guest render loop to handle concurrent events.

**Not in the initial agreed scope:** free-movement melee spacing/dodging, a stamina system, weapon switching during battle, PvP, changing character stats or replacing the original spell library. These can be discussed separately.

## 3. Independent real-time combat

### 3.1 Actor and action state

Each combatant (player, ally, enemy) owns its own action lifecycle. All actors share the encounter clock, but not an action slot.

```text
Ready -> startup / wind-up -> impact or cast release -> recovery -> Ready
          |                     |
          +--> interruption     +--> effect applied; cannot be applied twice

Any eligible state -> hurt / disabled / KO -> appropriate recovery or defeat

Cooldowns tick independently throughout the encounter.
```

An action can start when:

1. The actor is alive and able to use it under native status rules.
2. Its action lock/recovery has ended, or it is accepting a valid timed combo continuation.
3. The action is ready and the actor has the necessary AP, item or equipment.
4. A valid target exists or the ability has a valid self/group target rule.

There is no global attack lock. A player waiting for their own cooldown does not impede their ally or enemy. Enemies use the same readiness principles, independent AI decision intervals and data-driven attack cooldowns. Reuse native enemy behavior, spell selection and target eligibility where they are applicable; remove the turn-order dependency rather than replace enemy personalities with a uniform attack timer.

### 3.2 Cooldowns versus animation recovery

Cooldown is how long an action remains unavailable. Recovery is when its actor can begin a new action. Both have a purpose:

- Each ability has an **individual cooldown**, unless we deliberately define a shared cooldown group for equivalent abilities.
- An actor cannot start another ordinary action during their own startup/release/recovery just because its icon is ready.
- Other actors remain free to act at all times.
- Cooldown continues while menus are open, while another ability is used, and while other actors take damage.
- Cooldowns use authoritative simulation time, not rendering frames.
- Recommended initial resource policy: reserve the action/AP/item on acceptance, debit at the actual committed release/impact, and begin its cooldown once committed. Interruption before release does not apply a phantom effect or double-charge; use a short interruption recovery. Interruption after release does not undo a committed action. Native exceptions may need their own rules.
- An unavailable action visibly indicates why: cooldown, insufficient AP, zero stock, invalid target, incompatible state or ongoing recovery.

### Proposed pacing for the first tuning pass (not final values)

| Category | Suggested starting cooldown / timing | Purpose |
|---|---|---|
| Normal attack | Short wind-up/strike/recovery; a distinct short chain-link window; about 0.6–1.0 s after the combo ends | Reliable, frequent baseline action |
| Basic damage skill/spell | Approximately 3–5 s | More power or utility, limited by AP and timing |
| Healing/support | Approximately 3–6 s | Responsive rescue without unlimited instant sustain |
| Major or high-impact ability | Approximately 8–15 s | Meaningful timing and commitment |
| Consumable | Approximately 2–4 s, with individual/group policy to be decided | Prevent continuous spam while retaining emergency use |
| Enemy attacks | Species/action-specific values, no global enemy turn | Readable opportunities to counter, heal or act |

Use native animation durations to determine practical cooldown floors. Each value is editable in a balance table; do not assign a universal delay to every native ability. **Confirmed Agility rule:** higher Agility shortens the actor's action recovery only. It does not change any ability's cooldown clock, startup, hit marker or damage. The recovery scaling curve and minimum recovery are tuning parameters; preserve enough recovery for the native animation to resolve and prevent overlapping actions from the same actor. Agility can therefore make characters ready for a different available action sooner, but never bypass the original ability's cooldown.

## 4. Regular attacks: PSO-inspired combo mechanics

### 4.1 Baseline

A regular attack starts at combo stage 1. The player can time additional attack presses after the relevant physical strike to chain to stages 2 and 3. Each stage preserves the character's original weapon animation and hit logic. A stage may contain multiple native hit events.

```text
Attack press -> Stage 1 strike -> link window
                         + valid press -> Stage 2 strike -> link window
                                                   + valid press -> Stage 3 strike
                                                                  -> final recovery + cooldown
                         + no link -> finish current animation -> final recovery + cooldown
```

- Do not execute a continuous auto-attack simply because the button is held; the defining feature is deliberate timing.
- Pressing too early or too late must not guarantee a continuation. Give visual feedback for successful chaining and a clear opportunity to learn the timing.
- Link windows are motion/weapon-specific and must be independent of frame rate. A short bounded input buffer within the valid window may compensate for controller latency, not turn the system into a spam mechanic.
- Each link has its own minimum strike/recovery interval; the normal attack's final cooldown applies after the chain ends. This avoids a cooldown between valid combo links while preventing infinite chaining.
- A player may stop after stage 1 or 2 to prepare for another action. A completed chain stops at stage 3.
- If the target dies or becomes invalid before a subsequent strike, stop the old target's pending links safely; do not redirect an already committed hit to a different target.
- A hit reaction, incapacitating status or KO may interrupt the chain according to an explicitly defined per-action rule.

### 4.2 Damage and balance

Preserve BOF3's own physical formulas, stats, weapons, criticals, effects and defenses. The PSO reference is the **timed sequence and rhythm**, not mandatory reuse of PSO's ATP/ATA formulas. A three-stage combination should feel more rewarding than isolated hits, but total damage per second must be tuned against BOF3 enemy HP and native abilities.

**Confirmed combo model:** one regular Attack assignment, repeated through three timely inputs. Native BOF3 skills/spells provide stronger alternatives. Normal/Heavy/Special are not separate combo inputs. Optionally increase reliability of later links, inspired by PSO. Per-stage damage/accuracy coefficients remain playtest tuning variables and must not simply triple the original turn-based damage output without testing.

## 5. Target focus and combat controls

### 5.1 Persistent focus

The D-pad navigates targeting in the normal combat HUD. A target remains selected across successful attacks, cooldowns, casts, palette changes and menu opening/closing until the player chooses another target or its eligibility changes.

Recommended D-pad mapping (subject to controller review):

| Input | Default combat behavior |
|---|---|
| D-pad Left/Right | Cycle eligible targets within the focused group |
| D-pad Up | Select/cycle friendly party targets |
| D-pad Down | Return to enemy targeting |
| Face button(s) | Execute their assigned shortcuts |
| R1 | Open/close the native battle command menu |
| L1 | Switch between shortcut banks 1 and 2 |
| Select | No dedicated spell-list binding in this design |

When a native menu or remapping chooser is open, the D-pad navigates that UI rather than changing combat focus. On closing the menu, focus is restored. Cross, Square and Triangle execute the three visible shortcut slots. L1 selects the other bank (initial implementation default: toggle); Circle retains cancel/context behavior. Native menu confirm/cancel compatibility and the final bank gesture can be tuned during controller playtesting.

### 5.2 Action targeting rules

| Action type | Focused target | Result |
|---|---|---|
| Regular attack / hostile single-target spell | Valid hostile | Attack focused enemy |
| Regular attack / hostile single-target spell | Friendly or no valid hostile | Require/select a valid hostile target; do not harm an ally |
| Single-target healing/recovery | Valid friendly ally | Apply to focused ally |
| Single-target healing/recovery | Enemy focus or no friendly focus | Apply to caster without clearing prior enemy focus |
| Self-only ability | Any focus | Apply to caster |
| Native group/all-target action | Eligible group | Use original ability's target scope |
| Revive or KO-specific recovery | Eligible defeated ally | Apply to selected defeated ally; do not revive enemies |

The focused ally can include the caster. An explicitly focused ally must satisfy native eligibility (e.g. cannot be healed if the spell cannot affect that state). Do not silently heal a different ally when the chosen one becomes invalid. A resurrection action must allow selection of a downed party member even though ordinary living-target filters exclude them.

Focus is represented by stable battle actor identity, not sprite index, character name or party slot alone. Identical character selections, guest joins and rearranged party positions must not break it. A defeated/removed hostile focus may move to the next living hostile on a new input; do not unexpectedly retarget a pending committed action. Show a distinct BOF3-style target marker on the actual selected actor and target details in the HUD.

## 6. Battle HUD — BOF3 visual language, PSO layout

### Reference image analysis

The supplied PSO gameplay image places the local player's health/technique resource prominently in the upper-left, compact party data below it, the current target's identity/type in the lower-left, and contextual controller actions in a compact cluster in the lower-right. The environment and combatants occupy the center. A minimap is in the upper-right.

Use that **information hierarchy**, not PSO's futuristic cyan outlines, hexagonal art, characters or imported icons. Preserve BOF3's pixel-art style, font, menu framing, border proportions, colors, cursor sound and visual clarity. Use original legally accessed local BOF3 graphics by reference where suitable; design additional matching artwork when the native game lacks a cooldown/shortcut element.

### Approved visual reference

**Chris approved the following BOF3-specific HUD on December 27, 2026.** This supersedes the earlier text wireframe. Use the attached `BOF3-Real-Time-Combat-HUD-Mockup.png` as the implementation's visual target. It is a concept based on an actual two-player battle screenshot, not an implemented UI or a package of production art.

![Approved BOF3 real-time combat HUD mockup](BOF3-Real-Time-Combat-HUD-Mockup.png)

- Top-left: prominent local character HP and AP with green/blue bars and numbers; smaller name and unnumbered ally status bars directly below.
- Bottom-left: focused combatant panel with name and exact current/max HP, accompanied by a clear yellow focus marker above the selected actor.
- Bottom-right: three individually framed controller actions, Triangle, Square and Cross, with action names, AP cost or item count, cooldown progress/time and a three-stage Attack combo indicator. `L1 BANK 1/2` and `R1 MENU` occupy the compact footer.
- This example shows Heal, Fire and Attack; they are illustrative assignments, not compulsory fixed actions.
- Keep the center battlefield visible. Preserve BOF3's original perspective, colors, border treatment and typography. No additional minimap or arena movement controls are required.

Implement with native BOF3 UI components and original UI-only artwork as needed, not by reproducing the entire mocked screenshot in the game. The screenshot is the approved composition; example names and stats are dynamic runtime values.

| HUD region | Information |
|---|---|
| Upper-left | Local portrait, name, level, HP/AP with BOF3-styled bars and readable numbers |
| Below local player | Compact ally portrait/name, HP/AP bars, KO/status indicators; no exact non-focused ally HP numbers |
| Battlefield | Small, high-contrast focus marker; native hit/miss/damage, spell and status effects |
| Lower-left | Focused enemy/ally name, identity/attribute if applicable, native status information, HP bar with exact current/max HP |
| Lower-right | Controller shortcut cluster: action icon/name, availability, cooldown progress, AP cost or item count, combo prompt |
| Upper-right | Optional encounter/join information; no minimap is needed for the confirmed formation-based battle model. |

Do not obscure battle sprites, spell effects or native damage numbers with permanent oversized panels. Use readable alpha, native framing and stable layout at common resolutions, including 4:3. **Confirmed HP visibility:** display a target's health bar and exact current/max HP only while that enemy or ally is focused. Non-focused allies retain compact unnumbered HP bars; non-focused enemies have no persistent health-bar clutter. The local player's own resource display retains its ordinary HP/AP readings for combat planning. Switching focus immediately updates the target panel to the new target and removes the previous target's numeric display. Preserve all ordinary BOF3 damage, targeting and ability mechanics, including Examine/learning where applicable; displaying focused HP does not change an ability or enemy behavior.

### Cooldown and combo feedback

- Available shortcut: normal saturated icon and readable label.
- Cooling down: a visually distinct progress fill or sweep plus optional remaining time.
- Insufficient AP or zero item stock: greyed shortcut with cost/count visible, not deceptively shown ready.
- Combo: small stage marker and brief pulse within the attack button's valid timing window. Avoid a large distracting meter across the battlefield.
- Friendly targeting: clear marker/panel that cannot be mistaken for an enemy.
- Remapping: show the exact slot and bank being changed, then return directly to combat.

## 7. Shortcut setup and live battle menu

### Outside battle

Add a native-styled **Combat Mapping** screen to the existing in-game MENU. Players can bind eligible learned spells/skills, attack and item types to available shortcut slots. Store mappings per authenticated ONLINE character/account, not per battle host or globally across all players. Configuration changes do not consume resources or affect offline saves.

**Confirmed palette and visual control layout:** three visible action slots and two banks, for six configurable assignments. Cross/Square/Triangle execute the three slots, L1 selects the other bank, and Circle is reserved for cancel/contextual navigation. Use toggle as the initial bank-switch behavior and verify the gesture and native confirm/cancel interaction in controller playtests. The three-by-two capacity, action positions and native-styled HUD are fixed.

### During battle

Press **R1** to bring up the default native battle command menu adapted for real-time use. Include full item and learned spell/skill lists, with access to the native action details and target requirements. Remain in the encounter while browsing. No Select binding.

Menu behavior:

1. Open a native BOF3 framed menu or submenu without darkening/pausing the entire simulation.
2. Highlight an item or spell to see AP cost, remaining items, availability and affected target scope.
3. Confirm to perform it immediately if eligible; close or collapse the menu according to the chosen interaction policy. Never repeatedly confirm because a button was held.
4. Alternatively select **Assign shortcut** (recommend a single prompted button, e.g. Square while browsing), choose the destination shortcut/bank, and confirm. This does not use the item, spend AP or start a cooldown.
5. Updating a mapping does not reset the ability's cooldown. If the ability was cooling down, the new slot shows the remaining cooldown.
6. Cancel returns one submenu at a time, then to the combat HUD. D-pad targeting resumes only after the menu closes.

An item binding represents the item type, not a fragile inventory row that could change as items are consumed. Spell/skill binding represents its native action ID. If a mapped action becomes unavailable, keep the mapping and show its disabled state. A player may remap while taking damage, provided native incapacitation/input rules permit it; the menu confers no protection.

## 8. Preserve BOF3 mechanics and account ownership

Use native BOF3 damage calculations, character stats, AP, learned spells, skills, equipment, elemental attributes, resistances, criticals, status rules, death/revival, Examining/learning enemy skills, and victory/escape/defeat behavior as the starting point. Audit turn-dependent effects rather than discard them:

- Translate status durations, poison/regeneration, buffs and turn-timed triggers into a defined real-time tick/duration policy. Preserve their purpose and relative balance.
- Review Defend, formations, counterattacks, AI wait behavior, dragon transformations, fusion and exceptional scripted/boss actions individually. They cannot automatically inherit a generic attack cooldown.
- Use existing native effect and animation implementations where possible, but decouple their action-specific completion from global turn progression.
- Keep battle host loot ownership and shared EXP per the current BOF3 ONLINE rules: the host gets zenny and item drops; each participant receives native individual EXP/level progression, AP costs and item consumption. No PSO loot/EXP rules are imported.
- Preserve normal result presentation: both host and guest receive the final EXP/reward display appropriate to them, battle music transitions normally, and each returns to their own field position after final save acknowledgment.

Exact balance changes and transformed-character/boss/large-party scope should be specified before those variants are admitted to the new combat mode.

## 9. ONLINE multiplayer integration

The current project already supports a starter/host-driven shared battle with per-player choices, native local rendering and server-owned account saves. Its old command-boundary/round-lock protocol must not dictate the new real-time design.

**Recommended initial authority model:** retain the existing encounter host as combat-state authority and the server as battle membership/account-save authority. Each player owns input, shortcut configuration, cursor and local presentation. The host validates and resolves actions from any admitted participant without waiting on their neighbor.

If we later move combat authority to the server, treat that as an explicit architecture change. Do not require it merely to prove the first real-time design.

### Real-time events and snapshots

- Host assigns all combatants stable encounter IDs; action requests carry actor ID, unique action/strike sequence, ability/target IDs and estimated simulation tick.
- Host schedules independent actor action state, cooldown and effect events on one battle clock. On simultaneous impacts, resolve an explicitly defined deterministic order; presentation may overlap.
- Replicate authoritative committed outcomes, current HP/AP, statuses, actor poses, cooldown end-ticks, action stage and join/leave/result state. Clients render their own native battle view and can give immediate non-authoritative input feedback.
- Unique outcome IDs prevent repeated network packets from dealing duplicate damage, spending inventory twice or awarding EXP twice.
- No shared turn barrier, lock-in timeout, forced Defend, or global fast-forward.
- A late join takes a consistent live encounter snapshot plus subsequent events; use a safe actor insertion point, not a wait for a nonexistent next turn. The current combatants continue. The joining guest must receive actual current enemy HP and statuses, their own actor state, correct formation/sprite ownership and camera.
- If either client loses focus, pauses input or opens a menu, networking and the encounter continue for other participants.
- On disconnect, apply a documented survivor/recovery policy, commit each participant's already accepted costs and preserve the last safe field position; no double finalization. Stable persistent state must not resume inside a vanished live battle.

### Save and protocol compatibility

The original round-based save trigger needs to become event/checkpoint-based: journal committed persistent HP/AP/inventory changes and periodically save an authoritative checkpoint, including interruptions, so no completed resource transaction goes missing. On final result, complete the existing per-account final-save contract before restoring normal field control. Save no temporary mid-combat animation or cooldown state as a retail memory-card dependency.

Introduce a versioned ONLINE combat-mode capability/protocol, preserving the standard Godot entry point and server port 7000. Mismatched clients must not participate in incompatible battle modes. Prior editor-only and custom-area playability deferrals are separate; do not treat this spec as admission or release approval.

## 10. Development phases and joint review points

| Phase | Work and review |
|---|---|
| **A — design lock and HUD mockup (complete)** | Core native formation/no new combatant animation assets, six-slot palette, single-attack combo, Agility recovery, focused HP display and the BOF3-styled HUD visual reference are approved. Controller navigation and exact gesture timing are implementation tuning. |
| **B — single-player ONLINE combat prototype** | One regular enemy/character encounter in the existing scene, independent player/enemy action clocks, three-stage timed attack, cooldown and reaction. Keep native offline combat untouched. |
| **C — action and menu system** | Native abilities/items, AP/cost, persistent enemy/ally focus, live R1 menus and quick remapping, saved mapping profile, native-styled HUD. |
| **D — two-player shared battle** | Simultaneous attacks, healing and different targets, local render parity, live join, disconnect, victory/escape/defeat and authoritative per-account results. |
| **E — native mechanic and balance coverage** | Skill families, magic, status timing, enemy AI, Agility, Examine/learning, formation, transformations and appropriate special encounters; compare against original gameplay and tune real-time pacing. |
| **F — qualification** | Focused regression of affected mechanics, actual visual/controller/keyboard tests, original offline behavior, account claims, matching client/server protocol and build installation. |

Use targeted regressions for candidates actually affected by each change. At the end of each design milestone, show Chris an actual screenshot or short playable demonstration and solicit feedback on the mechanics/art. Do not infer approval of the next unresolved design choice from a successful test of the prior feature.

### Initial acceptance scenarios

- Two players independently attack while two enemies execute their own cooldown-based skills. No player waits for the other's input.
- Valid three-hit combo, early/late press, stopping at stage 1/2, interruption and no fourth link. Verify identical behavior across different rendering refresh rates.
- Change target with D-pad; keep target through repeated attacks and spell casting. Exact HP current/max and bar appear for the focused enemy or ally only; non-focused party bars remain unnumbered. Heal defaults to self with hostile focus; focused friendly receives Heal, while the caster retains correct target context.
- Compare actors with different Agility: only recovery duration changes; the same ability's cooldown end-tick remains identical. The attack cannot be restarted before its own cooldown, even if recovery ends.
- R1 full battle menu opens while enemies continue attacking. Select item/spell, remap shortcut without consuming anything, and cancel without changing focus. Verify depleted AP/stock and cooldown display.
- Cast and attack concurrently on different actors. Validate simultaneous impacts, KO before release, revival and no duplicate resources or effects.
- Join a partially progressed fight with existing damage and timers. Verify guest sprite/position, two-party formation, normal frame pace, music and full result screens.
- Native host-only loot, individual EXP, separate inventories/AP and account save/reconnect. Existing offline New Game/Load and original turn-based combat unchanged.
- Controller and keyboard remap usability; 4:3 and widescreen HUD; both clients' visual comparison against the approved mockup; original disc files untouched. Verify no new combatant animation data is shipped and native action movement remains formation-based.

## 11. Confirmed design decisions and remaining tuning

| Decision | Confirmed design |
|---|---|
| Battle movement | Keep native BOF3 formations, camera and native attack movement. No free arena movement or invented/shipped combatant animation assets. |
| Shortcut capacity | Three visible slots × two banks; six configurable assignments. |
| Weapon combo | One regular Attack shortcut with up to three timed strikes. Native BOF3 skills/spells supply stronger alternatives. |
| Cooldowns and Agility | Individual ability cooldowns and actor recovery. Agility modifies recovery only, never the ability cooldown clock. |
| Target HP display | The focused enemy or ally receives a health bar with exact current/max HP. Non-focused ally bars are compact and unnumbered; no persistent enemy bars. Ordinary BOF3 combat mechanics are retained. |
| Full battle lists | R1 opens the native battle menu; no dedicated Select spell shortcut. |
| HUD design | Approved BOF3 combat HUD mockup: local/ally status upper-left, focused target lower-left, Triangle/Square/Cross actions with cooldown and combo feedback lower-right, L1 bank and R1 menu footer. |

### Implementation tuning and collaborative playtest

- Verify the L1 bank-switch gesture, D-pad focus group navigation, native menu confirm/cancel, and the exact quick-remap interaction during controller playtests. Use the approved HUD as the visual baseline.
- Cooldown duration by actual ability, combo timing windows and damage/accuracy scaling, Agility recovery curve, and the real-time ticking policy for status effects.
- Native special mechanics (including transformations, scripted/boss encounters and Examine/learning) and network edge cases as the system is validated.

These are tuning and implementation details, not reasons to reopen the approved core design. Proceed through phases B–F when development is explicitly initiated; show actual gameplay and targeted test results at review points.

## References

- Approved BOF3 visual design: `BOF3-Real-Time-Combat-HUD-Mockup.png` (attached alongside this specification; concept only).
- Chris's supplied PSO HUD screenshot: layout reference, upper-left party status, lower-left focused target, lower-right action shortcuts.
- PSO research document, `PSO-COMBAT-SPEC.md` (local research reference), including original GameCube source/manual references.
- Local BOF3 project design: `godot/ONLINE-BATTLE-JOIN.md` (current shared encounter/join concept), `godot/ONLINE-MULTIPLAYER.md` (native client/server integration), `godot/ONLINE-ACCOUNTS-AND-SAVES.md` (reward and save ownership), `godot/ONLINE-CHARACTER-SELECT.md` (character identity).
- Public [BOF3 Decomp repository](https://github.com/chrisorist-collab/bof3-decomp) and [PSO GameCube decompilation](https://github.com/zeroz41/pso-decomp).

**Status:** final design specification v1.0. Core combat mechanics and HUD composition approved by Chris. Timing, balance and control refinements will be validated during implementation. This specification does not alter the project source, game/server build, map editor, account data or original assets.

## Implementation scope for protocol 93

- Regular ONLINE random encounters, one native character per account and up to two
  participants, use live independent action clocks; all offline battles retain the
  original turn flow and art. Cross/Square/Triangle, L1, R1 and persistent D-pad
  focus are available through the production Godot keyboard/controller mapping.
- Existing native animations, effect routines, hit and cost rules, formation
  positioning and result presentation are retained. The shared mutable native EMI
  selection archive has one effect-resource lease: different actors can accept
  actions independently and physical actions continue, but distinct archive-backed
  cast effects acquire that resource in sequence. This is not a global turn barrier.
- Initial tuning is 120 native ticks for periodic status effects, native poison and
  passive equipment rules, timed stances, original reprisal/escape/learning rolls,
  and independent account-owned costs and learned abilities.
- A saved per-character field MENU / R1 Combat Mapping **Style** selection chooses
  Real time or Native turns before the encounter. The encounter host's mode governs
  joining peers. Accession, dragon fusion, larger party combinations and exceptional
  story/scripted variants remain on the native path pending their own real-time
  scope/qualification; this release does not claim every special ability or boss is
  individually verified in real time.
- Enemy choices are resolved by the host using the original native AI and transmitted
  with the accepted action frames, rather than independently re-rolling targets on each
  client. Actual late-join qualification compares combatants, items and learned skills.
- Account cards and original disc files retain their existing formats. The matched
  client/server wire protocol is 93; do not mix with protocol 92. The original
  launch paths remain valid.

