# Reach Combat — handoff, verified 2026-12-07

Read `AGENTS.md` for aliases/workflow. **Resume Sword r13 cooling burns; do not restart completed ports.** This table covers the entire project weapon set and unresolved Doom slot, not every unused weapon in Halo's armory.

## Current identities

| State | Exact location / identity |
| --- | --- |
| Installed/canonical **Sword r12** | `B/dist/reach.pk4`, `B/runtime/ReachRBDoom3BFG.exe`; match `G/reach/reach.pk4`, `G/ReachRBDoom3BFG.exe` and installed manifest/config. 1,835 runtime entries. |
| r12 PK4 SHA-256 | `9502ce629e432a346fb41174314a7e4136a9430fca485b1f687519b03469672a` |
| r12 executable SHA-256 | `1235e5477b45b543ea6def30bb50cec368d68d684f6a0a6494853de8bd4eebc4` |
| r12 local source manifest identity | `local-source:69552a2e6bc0fab5a560cde2eac6f51d885fc1740f0f64bcbb694a4d04267f02` — not a Git commit. Exact overlay `B/source/engine`. |
| **Uninstalled r13 preview** | `O13 = R/outputs/Reach-Energy-Sword-r13`; `W13 = R/work/energy-sword-r13`; `S13 = W13/build-src`. No sealed candidate exists. |
| r13 working PK4 SHA-256 | `e79df2bb9299cb710825a45420fdf81089102e30b7f4f9d948ff7ac736984f6c` (1,839 entries) |
| r13 working executable SHA-256 | `b6d0fd8b76307b461c119924c45a621d4ca7385a813b1173222479ed2ff7da90` — not release-approved. |
| Remote native base before this docs commit | `reach-combat` at `eefdb51fba091e303047780e4f449518f76662af` (Sword emitter reveal). Newer local r12/r13 native changes/assets are not on GitHub. |

Rollback: r12 → `R/outputs/Reach-Energy-Sword-r12/backup/baseline` (r11) → `R/outputs/Reach-Energy-Sword-r11/backup/baseline` (r10). **Stop at r10.** Guarded check/undo tool: `R/outputs/Reach-Energy-Sword-r12/manage_update.py`, then r11 equivalent. Older architecture/build notes contain superseded hashes; current manifests and this state take precedence.

## Weapon status and exact runtime paths

Done = integrated/accepted for current scope, with targeted validation, not full campaign certification. All firearms and Sword use `A/script/weapon_machinegun.script`. Soul Cube retains base-game script object `weapon_soulcube`.

| Port / host entity | Status | Main definition; material; sound shader |
| --- | --- | --- |
| MA37 AR / `weapon_machinegun` | Done | `A/def/weapon_machinegun.def`; `A/materials/reach_ar_surfaces.mtr`; `A/sound/reach_ar.sndshd` |
| M6G Magnum / `weapon_pistol` | Done | `A/def/weapon_pistol.def`; `A/materials/reach_magnum.mtr`; `A/sound/reach_magnum.sndshd` |
| Reach shotgun / `weapon_shotgun` | Done | `A/def/weapon_shotgun.def`; `A/materials/reach_shotgun.mtr`; `A/sound/reach_shotgun.sndshd` |
| Needle Rifle / `weapon_chaingun` | Done | `A/def/weapon_chaingun.def`; `A/materials/reach_needle_rifle.mtr`; `A/sound/reach_needle_rifle.sndshd` |
| M319 GL / `weapon_handgrenade` | Done | `A/def/weapon_handgrenade.def`; `A/materials/reach_m319.mtr`; `A/sound/reach_m319.sndshd` |
| M41 SPNKr / `weapon_rocketlauncher` | Done | `A/def/weapon_rocketlauncher.def`; `A/materials/reach_rocket.mtr`; `A/sound/reach_rocket.sndshd` |
| Fuel Rod Gun / `weapon_bfg` | Done | `A/def/weapon_bfg.def`; `A/materials/reach_fuelrod.mtr`; `A/sound/reach_fuelrod.sndshd` |
| Energy Sword / `weapon_chainsaw` | **In Progress**: accepted blade/draw, contact revision unfinished | `A/def/weapon_chainsaw.def`; `A/def/reach_energy_sword.def`; `A/materials/reach_energy_sword.mtr`; `A/materials/reach_energy_sword_fx.mtr`; `A/sound/reach_energy_sword.sndshd` |
| Quick-thrown Reach frag / G action, separate from M319 | Done | `A/def/reach_frag.def`; `A/materials/reach_frag_effects.mtr`; `A/materials/reach_frag_flight.mtr`; `A/sound/reach_frag.sndshd` |
| Soul Cube with Reach FP glove (Doom artifact) | Done | `A/def/weapon_soulcube.def`; existing shared arm materials/base-game Soul Cube audio/gameplay |
| Plasma-gun replacement | **Not Started**, undecided | No local plasmagun definition override; stock base-game slot. Plasma Rifle/Repeater, Needler, Concussion Rifle and other unused Reach weapons have no committed port/slot/runtime paths. |
| Earlier custom M37 LMG | Done, **retired from active slot** | Compatibility payload in `A/def/weapon_chaingun.def`, `A/materials/reach_m37.mtr`, `A/sound/reach_m37.sndshd`; full owner pin `R/outputs/Reach-M37-Preserved/baseline`. Do not replace active Needle Rifle accidentally. |

### Model/animation and projectile map

FP paths below are exact meshes; their parent directories contain `.md5anim` clips, except AR uses its `r15` subdirectory. Runtime model names/aliases are declared in the weapon defs; AR's active appearance alias is in `A/def/reach_presentation.def`.

| Port | FP mesh | Held-world mesh | Projectile entity / additional def |
| --- | --- | --- | --- |
| AR | `A/models/md5/weapons/reach_ar/view_appearance_r15.md5mesh` | `A/models/reach/world/ar/held.md5mesh` | `projectile_reach_ar`, weapon def |
| Magnum | `A/models/md5/weapons/reach_magnum/view.md5mesh` | `A/models/reach/world/magnum/held.md5mesh` | `projectile_reach_magnum`, weapon def |
| Shotgun | `A/models/md5/weapons/reach_shotgun/view.md5mesh` | `A/models/reach/world/shotgun/held.md5mesh` | `projectile_reach_shotgun`, weapon def |
| Needle | `A/models/md5/weapons/reach_needle_rifle/view.md5mesh` | `A/models/reach/needle_rifle/held.md5mesh` | `projectile_reach_needle_rifle`, `A/def/reach_needle_rifle_projectile.def` |
| M319 | `A/models/md5/weapons/reach_m319/view.md5mesh` | `A/models/reach/m319/held.md5mesh` | `projectile_reach_m319`, `A/def/reach_m319_projectile.def` |
| Rocket | `A/models/md5/weapons/reach_rocket/view.md5mesh` | `A/models/reach/rocket/held.md5mesh` | `projectile_reach_rocket`, `A/def/reach_rocket_projectile.def` |
| Fuel Rod | `A/models/md5/weapons/reach_fuelrod/view.md5mesh` | `A/models/reach/fuelrod/held.md5mesh` | `projectile_reach_fuelrod`, `A/def/reach_fuelrod_projectile.def` |
| Sword | `A/models/md5/weapons/reach_energy_sword/view.md5mesh` | `A/models/reach/energy_sword/held.md5mesh` | No projectile; `damage_reach_energy_sword` melee |
| Soul Cube | `A/models/md5/weapons/reach_soulcube/view.md5mesh` | Base-game `worldmodel_soulcube` | Base-game `projectile_soulblast` |
| Quick frag | Uses current weapon's throw clip | Mesh in frag def | `projectile_reach_frag`, `A/def/reach_frag.def` |

### Accepted state to preserve

- Clips: AR32, Magnum8, shotgun6 (per-shell), Needle21, GL1, rocket2, Fuel Rod5. Host ammo respectively `ammo_clip`, `ammo_bullets`, `ammo_shells`, `ammo_belt`, `ammo_grenades`, `ammo_rockets`, `ammo_bfg`.
- Needle: 4Hz, 2x, **five** embedded needles within4s for Doom-adapted combine; corpses supported; harmless long reflected tracer on hard surfaces. Reload insertion frame48/30Hz replaces only missing crystals within at most5 frames. Ammo indicators transition blue-violet→red; pink chamber, hex shell and layered muzzle/combine accepted. Definition offset `0 -1 -2`, FP54°, camera-left yaw2°. Preserve the first-shot crash fix.
- Rocket console preference X-2/Z-1 corresponds to definition offset `-3 0 -1` with shared/global X compensation. Do not “correct” the raw difference. Flight glow/light, explosion lighting cleanup and scorch accepted.
- M319: explosive only, no EMP; hold/release timing including long-hold fix; restrained bounce, hot flight orb/fine sparks and layered detonation. Quick frag has accepted explosion, gold/yellow tracer gain6/5/2.8, gravity600, speed1200, bounded6° lift and dissipative rounded-proxy bounce. These are Doom feel adaptations.
- Fuel Rod: gold/hex shell, green energy/cartridge and live green-filtered512²/2x scope accepted. Expanded flight stage begins100ms after launch for Doom corridors; do not revert to slow source timing.
- Stronger removal/insertion/seating cameras for GL/Needle/rocket and modest extra Needle fire kick accepted. Profiles `B/source/weapons/shared/reload_camera`; notes `B/docs/reload-cameras.md`.
- Noble Six accepted: EOD/gold visor, Mk V shoulders, TACPAD, FJ/PARA knees, Assault/Sapper chest. Preserve colors/materials. Centered Mk V FP plates/TACPAD remain across ports. Master `B/source/characters/noble_six/NobleSix_Doom3_Master.blend`; configuration `B/source/characters/noble_six/mk_v_shoulders_fp.json`. Further finger/body deformation polish is deferred.
- Soul Cube anatomically retargets the stock performance onto the Reach glove, preserving artifact/helper tracks and gameplay; adjusted palm/placement/camera accepted. This is not a new Bungie animation. See `B/docs/soulcube.md`.

## Exact unfinished work: Sword r13

Latest request: **remove directional blood; use regular Doom 3 blood. Add a narrow burn slash to enemies/walls/floors, starting hot then cooling.** Installed r12 still has the rejected directional blood. Its removal exists only in unfinished r13.

Preserve accepted Sword: initial inspection draw on every equip; uninterrupted ignition at800ms, extension400ms; early attack intentionally interrupts inspection. Blue/cyan body, sparse thin fork arcs, cap-edge radial ignition sparks (36/cap), polished spark color/fade and separated audio channels accepted. Damage200, recovery1334ms, reach80, lunge acquisition168, collision-gated horizontal lunge capped340ms. No dismemberment.

### Preview changes already implemented

- `O13/native/SwordImpact.cpp`: normal `AddDamageEffect` restored; custom directional blood retired. Aligned `decals/reach_sword_cut_char` / `decals/reach_sword_cut_heat` use animated `ProjectOverlay` for actors and clipped size28/depth5 world projection. Existing contact flashes/sparks/audio/camera/light retained.
- `W13/author_impacts.py`, `W13/author_burns.py`: generate overlay. `O13/assets/materials/reach_sword_burns.mtr`: char40s +8s fade, heat35ms hold +850ms cooling. Retired runtime particle: `particles/reach_sword_cut_blood.prt` (still present in canonical r12).
- `O13/native/sword_burn_support.py`: changes `neo/renderer/ModelOverlay.cpp`, `ModelOverlay.h`, `ModelDecal.cpp`, `neo/shaders/shaders.cfg` inside S13. `O13/native/SwordBurnOverlay.h` becomes `S13/neo/renderer/ReachSwordBurnOverlay.h`; only the owned cuts get temporary CPU-skinned color fade.
- `O13/native/reach_sword_cut_r1.vs.hlsl`, `O13/native/reach_sword_cut_r1.ps.hlsl`: four new DXIL/SPIR-V binaries. UV/coverage clipping fixed giant white projection polygons; procedural taper removed barcode-like source banding. Preserve those fixes.

### Blocker and next actions, in order

1. **Wall heat is absent.** Actors/floor have hot/cooling cuts; wall has char only. Latest `O13/validation/burn-create-diagnostic/native.log`: `[SwordWorldCreate]` time7683 creates only char for wall; time9383 creates char+heat for floor, followed by `[SwordWorldHeat]` draws. Trace missing world heat creation/deferred queue before tweaking brightness. This diagnostic was the last active check.
2. Resume using `W13/resume_ninja.ps1`, synchronizing helper and generated compiler files. Latest compile log `W13/native-build.log`. No game process was observed at handoff.
3. `W13/burn_probe.py` covers actor/wall/floor and blood/decal toggles, but **assertions do not detect missing wall heat**. Review hot/warm/cold captures with GPU and CPU skinning. Diagnostic variants may contain loose overrides and cannot certify final presentation. Floor-look fixture forces private pitch limits because `player.setAngles` did not set pitch; never copy those limits into owner config.
4. Re-run exact final-pair burn/combat/draw/mid-swing restore and copied campaign checks. Older `burn-final-gpu`, `combat-release`, `draw-release`, `restore-mid-swing` used earlier shaders/binaries and cannot certify current preview.
5. **Fix draft `W13/seal_release.py` before running.** Its compiler list omits latest `neo/renderer/ModelDecal.cpp`; source-change assertions and `O13/local-build-report.json` are stale. Include all actual inputs,14 matching custom shader binaries, fresh proof identities, portable rebuild and retired blood-asset handling. Expected future proof names: `burn-final-gpu`, `burn-final-cpu`, `combat-final`, `restore-mid-swing-final`, `draw-final`; they are not all completed evidence.
6. Only then seal candidate, compare unrelated resources byte-exact, create guarded transaction, install/promote and verify B/G. Advance retention to r13/r12/r11 only after success. Do not prematurely prune r10, active r13 sources or required fixtures.

## Evidence and selective reading

- Handoff checks passed: `C:/Python310/python.exe outputs/Reach-Clean-Baseline/tools/verify.py` and `C:/Python310/python.exe outputs/Reach-Clean-Baseline/tools/verify_installed.py` from R. Documentation made no gameplay changes.
- r12 installed report: `R/outputs/Reach-Energy-Sword-r12/report.json`; build provenance `R/outputs/Reach-Energy-Sword-r12/local-build-report.json`; source audit `R/outputs/Reach-Energy-Sword-r12/source-audit.json`. Private contact/combat/draw/mid-swing/campaign checks passed; owner saves/settings unchanged. That does not override the subsequent rejection of directional blood.
- Sword details `B/docs/energy-sword.md`, `B/docs/energy-sword-plasma.md`; portable `B/source/weapons/energy_sword/rebuild.py` currently rebuilds r12. r13 changes still need promotion into it.
- Other systems: `B/docs/needle-rifle.md`, `B/docs/rocket-launcher.md`, `B/docs/fuelrod.md`, `B/docs/frag-effects.md`, `B/docs/frag-flight.md`, `B/docs/explosion-decals.md`. Historical numbers can be superseded by definitions/native code/release manifests.
- `R/work/handoff/inventory.json` records parsed entity/model references and pair hashes. Only the two root Markdown files are authorized for this GitHub publication; no new native source, media, previews or saves are included.
