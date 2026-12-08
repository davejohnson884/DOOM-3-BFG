# Reach Combat — working rules

Read this and `PROGRESS.md` first; open only the subsystem notes needed. Do not reload the old chat or recursively dump assets/logs. Keep startup files concise, with links to detailed evidence. Update progress after releases and meaningful stopping points.

## Project and path aliases

Halo: Reach weapons, Spartan first-person arms and Noble Six replace Doom 3 BFG campaign presentation. Preserve host inventory/progression while adapting Reach behavior to Doom corridors. Target a **custom RBDOOM-3-BFG C++ engine**, not arbitrary stock Doom 3/idTech 4. Scripts use Doom's script language.

| Alias | Exact location |
| --- | --- |
| `R` | `C:/Users/Fyke/Documents/Codex/2026-10-27/hey-spining-up-a-new-convo` |
| `B` | `R/outputs/Reach-Clean-Baseline` — canonical build |
| `A` | `B/assets` — paths relative to A become PK4 members |
| `N` | `B/source/native` — current integration helpers |
| `G` | `E:/SteamLibrary/steamapps/common/DOOM 3 BFG Edition` |

**R is not a Git checkout.** Code repository: [davejohnson884/DOOM-3-BFG](https://github.com/davejohnson884/DOOM-3-BFG), branch `reach-combat`; remote native recipes live in `tools/reach/native` and can lag local source. Do not initialize R and upload the workspace. Owned donor media, authored assets and private saves stay local. Publishing this handoff does not publish newer local native code.

## Directory and naming contracts

| Location | Contract |
| --- | --- |
| `A/def` | `.def` entity/model declarations. Preserve stock slot filenames/IDs; additional projectiles use established `reach_*.def` files. |
| `A/script/weapon_machinegun.script` | Shared firearm/Sword state machine, despite its historical name. |
| `A/script/reach_controls.script` | Retained controls; actual V/G actions use native input commands. |
| `A/materials` | `.mtr` materials/tables; normally `reach_<weapon>.mtr` plus named FX files. Existing declaration names are runtime interfaces. |
| `A/sound` | `reach_<weapon>.sndshd`, `reach_melee_impact.sndshd`; descriptive samples beneath `sound/reach`. Keep shader names and variation order. |
| `A/models/md5/weapons` | FP `.md5mesh`/`.md5anim`. See exact active paths in progress. |
| `A/models/reach` | Held-world meshes, pickup/collision `.obj` and projectiles. Early ports use the `world` subdirectory. |
| `A/textures/reach`, `A/particles`, `A/fx`, `A/skins` | Maps, `.prt`, `.fx`, skins. Historical suffixes may be compatibility names. |
| `A/guis/assets/hud/icons/reach_energy_sword.tga` | Sword HUD icon. Other HUD/icon references can resolve from base archives; there is no packaged replacement HUD `.gui`. |
| `A/generated`, `A/renderprogs2` | Cooked image caches and matching DXIL/SPIR-V shader binaries. Regenerate affected caches; do not ship stale loose overrides. |
| `B/source/engine`, `N` | Exact canonical compiler-input overlay; native application/build recipes. |
| `B/source/weapons` | Current recipe directories: `energy_sword`, `frag`, `fuelrod`, `needle_rifle`, `shared`, `soulcube`. Do not invent folders for other ports. |
| `B/source/characters/noble_six` | Master Blender model and FP shoulder configuration. |
| `B/config`, `B/dist`, `B/runtime` | Launch configuration; `reach.pk4` + `reach-package.json`; matching `ReachRBDoom3BFG.exe`. |
| `B/metadata/baseline.json` | Reviewed asset/source hashes and engine identity; historical reports in `B/metadata/provenance`. |
| `R/work`, `R/outputs`, `R/donor` | Working tools/builds; revision overlays/reports/backups; local conversion inputs. No reports inside runtime assets. |

PK4 paths use forward slashes and must be unique case-insensitively. Audit callers/saves before renaming declarations or removing assets. Base archives may reference character/cinematic overrides absent from local callers. Retain `A/materials/reach_save_compatibility.mtr` and `A/materials/reach_needle_rifle_save_compat.mtr` while supporting old saves.

## Architecture

- Preserve host weapon/ammo/pickup/drop IDs and public save/demo layouts. Reach changes are opt-in and single-player; leave unrelated stock/NPC/multiplayer behavior intact. Additional saved timers/latches use existing spawnArgs. Commit melee contact before damage to prevent duplicate restored hits.
- Shared `weapon_machinegun` states: `Raise`, `Lower`, `Idle`, `Fire`, `Reload`, `Sprint`, `SprintExit`, `Quick`, `Grenade`, `EnterCinematic`, `ExitCinematic`. Native adapters select per-weapon policies/presentation aliases. Shared initialization's AR model is deliberately redirected; do not replace that design with duplicated scripts.
- Preserve saved script interfaces. Native events: `reachGrenadesAvailable`, `reachThrowFrag`, `reachQuickAction`. Never shadow native event names with script variables. V=`reachMelee`, G=`reachGrenade`; use native commands, not cheat triggers or external key polling.
- Clip/reserve are authoritative. Reload fills once at `reach_reload_fill_time`, handles interruptions and full/empty variants. Shotgun uses native per-shell filling, not its intentionally unreachable generic fill time. Needle refill starts at insertion and replaces only missing crystals.
- `ReachPrepareRound`/`createProjectile` prepare the same round subsequently used by `launchProjectiles`; never spawn an extra round. High-speed bullets remain `idProjectile` paths, not a blanket hitscan rewrite. Sword is trace-based melee. Needle wall reflection is bounded visual ricochet without secondary damage. Clean projectile lights/beams/FX on detonation, fizzle and restore.
- Sync sounds to model animation frames and FX to native action/projectile age. Sword swing/lunge/quick = BODY3 (5), impact = BODY2 (4), hum = BODY (3). Sharing hum and swing channels previously cut off attack sounds.
- Distinguish view, held-world, pickup and collision models/attachments. Preserve physical tracks, weights, joint indices and animation-ID order; append aliases. Recompute skinned bounds after geometry changes. Keep legacy definitions for guarded save migration.
- Camera accents use `camera_control` tracks with bounded native smoothing: punchy removal/insertion/seating, recoil and recovery, quiet endpoints. Presentation must not steer aim. Change per-weapon pose/projection policy, not global FOV or all weapons' `g_gun*`. Definition offsets include shared-root compensation; console values are not interchangeable.
- FP projection is owner-view-only. Preserve shader parameter contracts: FP eligibility uses parameter6; other slots are subsystem-specific. Fuel Rod optics use an isolated green-filtered live subview, with static world/pickup glass.

## Materials and renderer pitfalls

- Follow accepted ports: source masks, packed RMAO, angle-dependent Covenant hex response, separate emissive core/halo. Reach tags guide recreation; they are not drop-in Doom shaders. Compare timed sequences under different lighting.
- Layer moving FX with independent opacity/blending, depth softening and lifetimes. Avoid solid pink/white sheets, broad fork waves, repeated seed trails and orphan lights. Precache custom resources before first-shot rendering; Needle previously crashed on the first shot after loading.
- `textures/reach/m319/fx/r6/` selects **linear BC7** sampling. `reach/m319/r6/` and `reach_m319_surface_r6` select native depth/particle behavior. These names are ABI. Keep both DX12/Vulkan binaries matching source.
- GPU-skinned `idDrawVert` color bytes hold bone indices: never overwrite them for overlay fade. The r13 draft CPU-skins a tiny temporary buffer only for its two cut materials; leave ordinary overlay paths unchanged.
- Clip procedural decal UVs and negligible coverage or projection can produce giant white polygons. Guard zero-width/power math; isolate new shaders rather than replacing built-ins. Enemy cuts need animated overlays; world surfaces need world decals. Respect `g_decals`, independently of normal blood's `g_bloodEffects`.

## Build, verification and Git

1. Read current manifests/progress. Iterate small overlays and preserve accepted resources outside scope. Analyze reference footage/source before inventing FX. Portable Python recipes verify owned inputs; current interpreter `C:/Python310/python.exe`, with NumPy/Pillow where required.
2. Native upstream is **`ba39ba67df049dcf16c7b31f6613f72959be2c21`**, recursive checkout. `N/apply_rbdoom.py` rejects wrong/dirty/already-patched trees. Keep exact anchors, helper recipes and actual compiler inputs synchronized.
3. `N/build-local.ps1` takes `Source`, `Dependencies`, `CMakeBin`, `Python`, `VSInstallation`. Working toolchain: VS18 BuildTools/MSVC19.52, Windows SDK10.0.26100, **CMake3.31.6**, Ninja Multi-Config Release, `/MP2`, target `RBDoom3BFG`, parallel4. Dependencies pinned in `N/build-dependencies.json`. Apply `N/local-ninja.patch`; retain `USE_PRECOMPILED_HEADERS=ON`, `CMAKE_NINJA_CMCLDEPS_RC=OFF`. Avoid the failed VS18/CMake4 generator route. Do not install system GPU drivers for builds.
4. `B/tools/build.py` packages deterministically only from reviewed manifests. `B/tools/verify.py` checks assets/source/executable/ZIP; `B/tools/verify_installed.py` checks G read-only. Refresh exact shader/source provenance. Historical checks with hard-coded compiler-file sets need review when adding renderer files.
5. Test the exact candidate executable/PK4 in private native fixtures with copied saves/settings: cold first shot, switching, partial/empty reload and interruption, melee/quick frag, impact/miss, light cleanup, relevant CPU/GPU skinning, old/new save restore and a campaign scene. Sword also needs interrupted draw, collision-gated lunge and mid-swing restore. Hash owner saves/settings before/after. Hidden process-local testing is authorized; avoid foreground/global input or computer-control takeover. Rendering may require an awake attached monitor.
6. Functional assertions do not replace visual review; loose diagnostic overrides invalidate final presentation proof. Record targeted coverage honestly. Install/promote via guarded transaction only after checks; preserve rollback, update canonical recipes/manifests/progress. `local-source:<hash>` is a manifest identity, not a Git commit.
7. Established code branch is `reach-combat`; use a scoped working branch for new work unless continuing an authorized direct update. Commits use concise imperative behavior descriptions; no mandatory Conventional Commits format was established. Stage explicit files, never blanket-add R or force-push. Inspect new remote head before retrying a rejected lease. Publish only specifically authorized material: this handoff authorizes the two root Markdown files, not newer source/assets.

## Storage — mandatory

- Keep current canonical build plus **two complete predecessors**. Preserve owner-pinned `R/outputs/Reach-M37-Preserved`, current source, owned inputs, tools and compatibility saves.
- Before full copies, check copy/build/test space plus **10 GiB reserve**. Prefer small overlays, not full packages/engines/baselines per prototype.
- After verified promotion remove disposable runtimes/save copies, dependency archives and redundant captures. Keep compact logs/identities/representative frames/final preview. Retire versions beyond three only after verifying survivors; document rollback floor. See progress and `R/outputs/Disk-Cleanup-2026-12-06/README.md`.
- Resolve cleanup targets inside the named workspace; reject unexpected reparse points. Never traverse a fixture's `runtime/base` junction into G. Detach verified junction with `os.rmdir` before recursive deletion. Never delete installed game, owner saves/settings, unrelated projects or the M37 pin as cleanup.
