# BOF3 Godot — repository and build consolidation plan

**Status:** Proposed, 2026-12-24 18:35 EST. Milestone 5 paused at accepted v5 / ONLINE protocol 22. This is an infrastructure and integration task, not a new gameplay milestone. No deletion, staging, commit, merge or publication has been performed during this review.

## 1. Verified starting point

- Existing local Git checkout: `bof3-decomp` inside the BOF3 Decomp - Godot project folder; origin is `https://github.com/chrisorist-collab/bof3-decomp.git`. Do not initialize a second repository or clone every prior build.
- Local branch `feat/godot-platform-connections`, HEAD `9983285735024b96163570a532ccdec715b1a7a9`, one commit ahead of remote `godot`. There are 54 modified tracked paths and 95 new nonignored paths, containing the local milestone implementations and tests.
- GitHub repository is public, default branch `main` at `69d40d77393504da17c8bf8ca8eae3d0d58139df`. Remote `godot` at `a50c5b98913af19374376fffdac0b99e2f121f89` is 38 commits ahead and zero behind main. Recheck before merging.
- `godot/build/` contains **131 directories, 8,906 files and 9.74 GiB**. Accepted v5 directory alone is 0.36 GiB; the other build directories account for approximately 9.38 GiB. Root `build/` is 0.27 GiB and the separate pinned Classic dependency build is 0.92 GiB. These are reusable build caches rather than version archives.
- `godot/build/dot-m5-integrated-v5` contains the accepted matching editor and native runtime. Ordinary `godot/project/bin` still has older DLLs. It must not be mistaken for the current accepted game.
- Same BOF3 native executable already contains the server; `--headless -- --online-server` selects server mode. Do not create a third compiled application or duplicate the game DLLs.

### Accepted baseline (SHA-256)
| File under v5 | SHA-256 |
|---|---|
| BOF3-Area-Editor-Preview.exe | 3653205BD1E6E1C105556FB8CCE92E65E15B39488AB649C8F490C9FFEA443465 |
| runtime/BOF3-Online-Playtest.exe | 6CDBCF1A2332B4FFB58CC394E1CEF77A2845B980B8E4D1AEE885F26331461FAE |
| runtime/bof3_host.release.dll | E49B2846D20B49F6679B70F12C0C6A78633CA6E04C82ED405897D32B163B49A3 |
| runtime/bin/bof3_runtime.dll | 1A6830DAEEFA70B748F21EFEAA49D2436B7A34065E06FC617E20F07892214FEF |
| runtime/bin/bof3_game_hosted.dll | 9A426736A5294DD713DDE47257E24E8D80F3C657C0728B31999E061A34ED5799 |
| runtime/bin/libcrypto-3-x64.dll | BCF29FAFE56248C4A20AA721F496243FF3FDD21624D297D6D4D2D227E8A5B576 |

## 2. Target layout

Keep **one project source repository**, with Git retaining code history, not historical binaries. Generate all three entry points from a single matching source revision.

```text
bof3-decomp/                         # the existing local Git checkout
  src/ include/ config/             # canonical decomp and native hooks (tracked)
  godot/
    bridge/ runtime/                # C/C++ GDExtension and provider (tracked)
    project/                        # native client + ONLINE server (tracked)
    area-editor/                    # standalone editor (tracked)
    scripts/                        # build/test/package/launch tooling (tracked)
    HANDOFF.md
    AREA-EDITOR-HANDOFF.md
    REPOSITORY-CONSOLIDATION.md
    build/                          # ignored: bounded generated outputs
      current/
        BOF3-Area-Editor-Preview.exe
        runtime/
          BOF3-Online-Playtest.exe  # game AND --online-server
          bof3_host.release.dll
          bin/                      # native game/runtime/OpenSSL DLLs, once
        Play BOF3.bat
        Start ONLINE Server.bat
        QUICKSTART.txt
        build-manifest.json         # source commit, protocol, dependencies, hashes
        licenses/
      staging/                      # one disposable candidate, reused
      test-work/                    # one disposable, isolated test workspace
  build/                            # ignored: stable incremental compiler caches
```

Keep the existing executable name because the editor resolves `runtime/BOF3-Online-Playtest.exe` relative to itself. A launcher can use a friendly name without copying the binary. Use relative launcher paths so moving the checkout does not break it. Run the game and server from the same package and preserve Godot application names, save paths and existing credentials. An ONLINE world with overrides needs the selected compatible mod files and user-owned media locally.

Do not track `current/`, `staging/`, or compiler caches; GitHub contains source, reproducible build recipes, tests and versioned documentation. If downloadable binaries are wanted later, use a GitHub release artifact, with the appropriate dependency license notices, not executable blobs in Git history. Do not require an additional project repository.

## 3. Consolidation sequence

### Phase A — Preserve the accepted state and control the change set
1. Keep map-editor feature work frozen. Verify the current native release, editor, shared protocol, matching source and all baseline hashes against the accepted v5 handoff. Reconfirm the local and remote refs.
2. Take one local recoverable source checkpoint by making a consolidation branch from the existing working checkout (not a second checkout full of builds). Review tracked edits and new files explicitly, including the Godot source modifications and native C hooks; add only reviewed sources, tests, shared format metadata and docs. Existing upstream decomp history stays intact.
3. Inventory non-generated authored maps, locally necessary tools and genuine account/save files before cleanup. Retain owner-authored reference-only mods in a durable local location outside disposable output; preserve normal offline cards and ONLINE data, server certificate/key and recent-account configuration in existing user data locations. Test accounts/keys and source media never go in Git. Keep compact test receipts and a single known-good runtime package; no full prior builds.

### Phase B — Make a reproducible current build
1. Move the **verified six-file** v5 runtime/editor set into the stable current layout by copy-and-verify before removing anything; include quickstart and required license notices. Keep it available as rollback until the replacement passes. Verify that editor, ordinary game and server entry points use it. Compare the three runtime DLLs in source-project bin to the v5/current build; update the local development DLLs from the matching debug/release build, not stale M4 binaries.
2. Track the standalone editor export preset (today it exists only in a generated staging project) and sanitize export configuration. Preserve the client preset's JSON dependency filters and test-script exclusions. Use paths relative to the checkout and discover/parameterize installed tools; no absolute owner paths in committed files.
3. Add a single root build/verify command and simple entry-point launchers. Reuse compiler folders rather than version folder after version folder; build into staging and replace current only after tests pass. Do not overwrite running binaries; close only the relevant processes gracefully before promotion. Keep no permanent rollback copies of builds once promotion and clean rebuild are proven.
4. Pin the existing clean Classic dependency at `95718672cd36eeeb10e1e570a7255a75f9558ba4`, Godot 4.8 stable and godot-cpp at `7d69bf214ce5f4bd2a75ce9047f606bdd536e679`. Classic is a reproducible external dependency, not a separate development branch for this project's game/server/editor. Reuse its existing checkout/cache. Pin and verify OpenSSL 3.2+ and toolchain prerequisites. The Windows Godot export template currently lives in historical `dot-m2-audit-20261223-204625`; move or install it into the standard Godot export-template/tool cache BEFORE deleting that directory. No bulk duplication of SDKs.
5. Generate a small build manifest linking all three components to one Git revision and protocol version. Sync shared editor/game AREA codec scripts using `godot/sync-area-library.ps1` and enforce `-Check` before export.

### Phase C — Validate and merge
1. Run a clean or independently configured build from the committed source and pinned dependencies. Verify package boot and actual user launch entry points: game (offline), headless ONLINE server, two matching clients, standalone editor and private playtest. Regenerate outputs from sources; verify no staging path dependencies. Verify same current path works after a second incremental build.
2. Run the known v5 acceptance subset: all 200 archive codecs, editor save/reopen/undo/redo, three supported replacement areas and native rendering, Mount Glaus native traversal, slope/solid and search condition receipts, server manifest mismatch rejected before account creation, shared battle, offline original map/card isolation. Compare original media and save fingerprints; use generated test accounts only. Do not claim Milestone 5 complete.
3. Audit the staged tree and the exact commit diff before publication. The remote is public: no proprietary disc files, screenshots containing raw game resources, extracted assets, account data, keys/certificates, recall tokens, generated binaries, build caches, local environment paths, native runtime dump, or third-party dependency source copies added. Maintain project license/notice obligations. Review changed CI workflows; do not require quota-consuming artifacts for each development build.
4. Commit the latest source state in the consolidation branch. Fetch and compare remote refs at execution time. Push the reviewed integration branch to the existing GitHub origin and open an integration PR targeting `main`; because remote `godot` is already ahead with no divergence as of this audit, it can be included through the existing branch ancestry. Preserve the 38 committed upstream integration commits, use a normal reviewed merge (or squash the latest local milestone changes as one clean source checkpoint), not a force push or history rewrite. Ensure both `main` and `godot` have the intended merged source or explicitly select main as the canonical continuation branch. Verify GitHub's main head, fetch locally, select its matching local branch and verify clean status. No unrelated branch reset/deletion.

### Phase D — Remove clutter only after the above is verified
1. Classify each existing generated directory using the exact resolved workspace path. Save short audit summaries for meaningful prior results, not every frame, export or log folder. Preserve non-generated documents and genuine user files, and the Godot template identified above.
2. Remove only confirmed obsolete generated folders and test workspaces after the current package and clean source rebuild pass. No recursive delete of an unverified path; if file ownership is uncertain, leave that file until classified. Keep one current package, one reusable staging directory, the necessary incremental build caches and a bounded test workspace. Preserve production save/account/cert data and user-authored mods separately.
3. Audit actual disk usage after cleanup. Target recovery is roughly 9 GiB from old Godot build output alone, not a guarantee until inventory and removal. Document final current launch path, merged SHA, size reclaimed, and resume point.
4. Resume Milestone 5 only after Chris confirms consolidation is resolved; next target remains native exit editing, then blank maps and cross-area asset placement.

### Phase E — GitHub Desktop synchronization (owner addition)

- In GitHub Desktop use **File → Add local repository** (or existing repository selector) and choose the existing `bof3-decomp` checkout at `<existing BOF3 Decomp - Godot checkout>/bof3-decomp`. Do not clone a second copy or add a generated build directory as a repository.
- Verify Repository → Show in Explorer opens that exact checkout and Repository Settings identifies origin `chrisorist-collab/bof3-decomp`. Desktop must display the same local branch and pending changes as Git CLI before integration. The existing branch is currently `feat/godot-platform-connections`; do not switch or discard its changes as part of Desktop registration.
- After the approved consolidation branch has been merged to remote `main`, fetch origin, select local `main` in GitHub Desktop and pull the merged revision (or create the local tracking branch without discarding any changes). Verify Desktop shows `main`, origin is correct, no pending changes, no commits ahead/behind, and `git rev-parse HEAD` equals GitHub's merged main SHA. Use GitHub Desktop for subsequent fetch/pull/publish operations on this same checkout if desired.
- Completion is not merely launching Desktop: confirm its repository path, branch and actual synchronization. Do not stage, commit, push or pull the current unmerged development work solely to register the repository.
## 4. Ongoing development rule
- Develop in the same checkout. One branch for a feature or milestone, compact commits containing source and tests, no version-specific build folders.
- All three programs built together from the same revision. A failing build remains in the reusable staging area; the tested current build is untouched.
- Keep only essential evidence (small logs, test result summary and user-requested visuals outside tracked tree). Reuse or rotate generated playtest workspaces; avoid unlimited GUID-based folders in editor user data while preserving actual accounts and documents.
- Publish source through normal GitHub integration and update current only from the validated revision. A previous implementation can be rebuilt by selecting its Git commit; there is no need to store every EXE.
- Avoid unnecessary rollout gates; this is one practical clean-build and merge workflow, with one running package.

**Completion definition:** existing local repository is up to date with GitHub main, includes the latest game/server/editor source and reproducible build scripts, the three launch entry points work from a single current local package, all existing saves/media remain intact, previous build copies have been removed after verification, and the verified remaining size is reported. Map-editor development remains paused until this milestone-independent operation is accepted.
