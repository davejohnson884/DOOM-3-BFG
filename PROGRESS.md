# Reach Combat handoff — MA37 textures and current campaign build

## Resume here

The latest request was to identify the MA37 assault rifle diffuse and display maps. The texture export is complete. The installed weapon uses a 2048 × 2048 body diffuse. The extracted Reach donor is 1024 × 1024. Both are available locally for comparison. The owner has not requested an MA37 material change yet.

Start with `AGENTS.md` in the canonical workspace. In its path table, `R` is the October 27 project and `B` is its clean baseline. The recent work and exports live in the separate session folder `C:/Users/Fyke/Documents/Codex/2026-12-20/hey`.

### MA37 texture files

Open `outputs/MA37 Assault Rifle textures/` in the December 20 session folder.

| File | Use |
| --- | --- |
| `assault_rifle_diffuse_Reach_original.png` | Decoded 1024 × 1024 Reach donor diffuse for an original-resolution starting point. |
| `assault_rifle_metal_diffuse.png` | Installed 2048 × 2048 diffuse shared by the composite and metal body finishes. |
| `assault_rifle_rubber_diffuse.png` | Installed 2048 × 2048 rubber diffuse. |
| `display_plate_self_illum.png` | Installed 128 × 512 emissive display plate. |
| `rb_digits.png` | Separate 640 × 64 digit atlas used by the live ammo counter. |
| `bullet_plate_self_illum.png`, `compass_self_illum.png` | Additional display layers. |

Original DDS under `R/work/needle-rifle/donor-projectile-effects/effect-bitmaps/objects_weapons_rifle_assault_rifle_bitmaps_assault_rifle_diffuse_000.dds`. The installed maps are under `textures/reach/ar/` inside the live PK4. Check `B/assets/materials/reach_ar_surfaces.mtr` for surface bindings and digit stages. The PNG export did not require a deployment.

### Installed build and verification

The latest installed release is `R/outputs/Reach-Needle-Rifle-Live`. Its report records canonical promotion, runtime validation and unchanged owner saves/settings. The installed files were hashed again for this handoff.

| Installed file | SHA-256 |
| --- | --- |
| `G/reach/reach.pk4` | `55508cf406758c5edc561e446ab32ba08ca7856500f00f77dc07988972e04c97` |
| `G/ReachRBDoom3BFG.exe` | `275f0162a76478af1b612b6817a1e93258b351616871916c3f092e4be2f4ca92` |

The release folder contains `report.json`, `validation/` and `Restore-before-Rifle-Live.cmd`. Its local source identity is `local-source:30bc56a90bbba13734b3b3b3aa57ac2d6378ede457058bbf145dd38ae6701c47`. The canonical engine overlay and assets are local. GitHub holds the project handoff.

### Recent gameplay and presentation decisions

- The Needler wall impact uses animated plasma strips with soft depth contact. Its quills have a socket-to-tip pulse, individual lights tied to visible ammo, and an independent spatial supercombine sound. The Needle Rifle now has the same live treatment, with twelve localized lights, rolling instrument emission and a charged/depleted display. See `work/needle-rifle-live` in the December session and `R/outputs/Reach-Needler-Socket-Lights`.
- The wheel pairs Magnum/ODST Automag, Needle Rifle/DMR, Plasma Repeater/Needler, Grenade Launcher/Concussion Rifle and Rocket Launcher/Fuel Rod. The heavy pairing frees the BFG slot for a future Spartan Laser. Wheel open uses the Y-button sound, moving between segments uses cursor vertical, and scrolling to an alternate within a segment plays confirm A.
- The M319 is the slower, harder direct hit. The Concussion Rifle handles groups with broader splash and its distinctive knockback/stun. Keep its selected lavender-white to hot-pink impact palette, layered discharge and restrained camera shake.
- The Automag uses ODST animations and audio, remade body and add-on finishes, green rear sights, smoke-only fire and a red aiming laser. The Magnum and Automag use 190 ms and 200 ms minimum shot intervals respectively.
- F controls the flashlight. The Magnum, Automag, shotgun and AR use their modeled lamps. Other weapons use the left EOD helmet module, with a faint first-person beam. VISR has its own binding. **Halo Controls** sits directly below **Spartan Armory**.
- Use standard Doom 3 campaign maps such as `game/admin` for comparisons. Keep tests muted, windowed and in the background so the owner can work. Preserve the Fuel Rod's layered-effects approach when judging other Covenant effects.

## Earlier GitHub handoff


### Previous DMR checkpoint

The installed campaign runs the DMR material/HUD pass and the subsequent first-person offset revision. The owner rejected the **framing** after comparing the entire rifle against Reach. The offset pass is a rollback point. The visual correction is still open.

- **Confirmed in source.** `assets/def/reach_dmr.def` selects `models/md5/weapons/reach_dmr/view.md5mesh`. The canonical renderer's `ReachWeaponProjection.h` omits that exact path from `ReachProjection::Eligible`. In `tr_frontend_addmodels.cpp`, eligibility gates the custom projection. The current DMR mesh therefore misses the owner-view correction used by the other rifles. No fix has been built or playtested at this handoff.
- **Installed state.** Package SHA-256 `f902bdb08314aba5b42784d2c1a785217507333029b0b61c9135c85535e0d2c5`. Runtime SHA-256 `75717afbf14ace8d94ec3973e491c1dc5bd2ed144efb979d8b14f8324290d790`. Both were independently hashed in the canonical build and Steam install. Launch with `Play-Reach-projection.cmd`. The current DMR presentation offset is `(-2, -4, -1.3)`.
- **Reproduce.** Hold B at the precision slot, scroll up for DMR or down for Needle Rifle, release to equip. They share the chaingun-slot unlock and `ammo_belt`. Benchmark against the Administration capture at `outputs/Reach-DMR-Framing/validation/final/precision_dmr.png`. The prior test proved switching and ammo conservation. Its visual check matched the rear lens center only. The guarded rollback for that offset revision is `outputs/Reach-DMR-Framing/Restore-previous-framing.cmd`.
- **Reference.** Use the M392 idle at **2:44** in `work/reach-reticle-behavior/reference.mp4`. At 16:9, compare the scope center and diameter, front sight, ammo display, barrel tip, rear receiver crop and support forearm against the same frame. Then inspect firing, reload and return from scope. [Reach reference at 2:44](https://www.youtube.com/watch?v=GsX9VbNyURA&t=164s)
- **First experiment.** Record a fixed-pose baseline at two world FOVs. Trace FP tagging, depth hack, allowed view ID and actual mesh/flash names. Enable the DMR owner-view path in a private build and repeat at the same two FOVs with a fixed weapon lens. Verify the rifle stays registered to its flash while the world changes. Fit position and orientation after this test. Compare at 16:9 and the owner's 3440×1440, then test scope, reload, wheel return and first shot in a campaign room. The best DMR lens and offset remain unknown.

## How to take a Reach weapon through this mod

Paths below refer to the local mod workspace. `B` is `outputs/Reach-Clean-Baseline`; `A` is `B/assets`. Read local `AGENTS.md` for the full paths and build setup. The newer compiled runtime, donor inputs, generated art, saves and validation captures live locally. The GitHub handoff records how to find and use them.

### 1. Establish the inputs and the control

Identify the active FP mesh, presentation alias, held mesh, pickup, collision shape, shader slots, markers, source animation variants and HUD bindings. Follow the game's equipped model through inherited definitions. The AR, for example, loads `view_appearance_r15.md5mesh`. Capture the current package in a campaign room and time-stamp the source footage for idle, fire, reload and the weapon's special action. For the DMR, start in `outputs/Reach-Eight-Weapon-Source-Assets`, `outputs/Reach-Eight-Weapon-HUD/DMR` and `work/dmr-quality/inspect_assets.py`.

### 2. Restore surface detail in the original UV layout

- Use an owner-approved redrawn diffuse when available. For donor restoration, compare a plain resample with a detail-preserving reconstruction on the same crop. Keep lettering, wear boundaries, UV islands and source alpha registered. The Magnum pilots compared Lanczos, HDCube Compact and Real-ESRGAN. The DMR used x4plus on a 1K source, reduced the result to 2K and blended a bounded luminance-detail delta into the original color. Its recipe clips that delta to ±20 on an 8-bit scale and applies 80%. Those values belong to the DMR recipe. See `work/dmr-quality/reconstruction.py`.
- Inspect the donor shader for channel meanings and detail tiling. Decode the tangent normal, filter fine detail at the destination texel size, combine it with the base and renormalize. The DMR uses 120× donor tiling on hard surfaces and 60× on rubber. Shared UVs can still need separate normal strength and finish by material.
- Pack **linear R = roughness, G = metalness, B = ambient occlusion** and bind with `rmaomap`. Use distinct ranges for coated metal, exposed steel, brass, composite and rubber. Keep intact paint dielectric and AO white unless a matching bake justifies darkening it. The Magnum uses shared 2K color/normal and three 1K finish maps. The shotgun masks the red shell hull separately from brass. Use the actual slot recipes in `work/weapon-materials` and `work/dmr-quality/surfaces.py`.
- Keep decal ink, emissive displays, glass and optics in dedicated stages. The AR counter should remain readable under a moving light without a glossy reflection. The DMR counter samples the actual tens and ones. Keep the source colors in the approved DMR build. Audit bindings for FP, held and dropped geometry with `work/magnum-material-pilot/audit_materials.py`. Inspect freshly cooked mip chains and confirm ordinary packed finish maps have usage 12, linear BC1 and the intended dimensions. Judge highlights and grip detail in matched grazing light **and** a real campaign room. Full guide: `docs/weapon-materials.md`.

### 3. Fit the model and keep aim, hands and effects aligned

Use `B/source/engine/neo/renderer/ReachWeaponProjection.h` for the active owner-view projection and `B/source/native/WeaponProjection.h` for its recipe counterpart. The lens convention is horizontal FOV at 4:3. Read the requested per-model value as well as the fallback. The Plasma Repeater's documented fit used a 55° lens and 5.3° downward pitch. Its recipe uses two known camera offsets to estimate landmark depths, then fits translation, pitch, yaw, roll and focal length against 11 points across the receiver. Adapt `work/plasma-repeater-framing/fit.py` with the new weapon's landmarks. Account for the shared gun-root offset when converting console adjustments into definition values.

Apply FP projection only to the owner's tagged depth-hacked viewmodel and attached FP effects. Keep mirrors, held models, pickups and scope subviews on their intended camera. The Repeater maps its apparent muzzle back into world space for the bolt start and muzzle light. Gameplay aim, spread and the eye-to-muzzle obstruction sweep stay authoritative. Check a nearby wall, both screen aspects and transitions where the muzzle or support hand travels farthest.

### 4. Preserve animation, gameplay and sound timing

- Preserve donor weights, joint indices, marker tracks and animation ID order. Append presentation aliases and recompute skinned bounds. Keep trigger-hand and support-hand tests separate. On the third-person MA37, the rifle follows the right-hand socket and a weighted left wrist goal follows torso blending, releasing during reload. Inspect strafing, pitch extremes, recoil and hand release frame by frame. The shotgun pump follows its hand target, with the muzzle and ejection markers held fixed. Local precedents: `outputs/Reach-MA37-Foregrip`, `outputs/Reach-Shotgun-Grip`, `outputs/Reach-Native-Spartan`.
- Use the shared `A/script/weapon_machinegun.script` state machine and the per-weapon native adapters. Feed camera accents from `camera_control`: define removal, insertion and seating beats, preserve quiet endpoints, and keep the reticle on aim. See `B/docs/reload-cameras.md`. Check fire, equip, partial and empty reload, interruption, melee, frag, sprint entry/exit and landing. For third person, review body, weapon and moving props in motion as well as the FP capture.
- Let real ammo/heat drive gameplay and presentation. Fill once at the insertion event. Shotgun fills per shell. Needle reload restores only the missing crystals starting at frame 48 at 30 Hz. Repeater fires from its cell and vents on Reload, with vent interruption supported. The DMR has a 15-round magazine and fires once on a held trigger. Wheel swaps must conserve the total across clip and reserve and survive a save/load.
- Cue audio on the matching animation or projectile event. Separate loops, impacts and one-shots when they overlap. The sword runs hum on BODY, swing/lunge on BODY3 and impact on BODY2. Check interruption, switch-away, restored games and simultaneous sounds for cuts or doubled cues.

### 5. Build FX in timed layers

| Port | What gives it its character | Where to inspect it locally |
| --- | --- | --- |
| Plasma Repeater | The blue pilot stays between the barrels at idle. Alternating flashes use their own ports. During venting, short filaments move among chamber contacts, with low-opacity vapor behind them. Tie cooling and intensity to the live vent state. | `work/plasma-repeater-vent-final`, `B/docs/plasma-repeater.md` |
| Fuel Rod | Green cartridge and live green-filtered optic. The projectile ignites after 100 ms for Doom's corridors, then sheds sparks under gravity. The impact opens yellow-white, resolves to lime and clears the flight light immediately, including at a close wall. | `B/docs/fuelrod.md`, `B/source/native/FuelRodFlight.cpp` |
| M41 rocket | A short initial flash gives way to world-up gold streaks, rolling orange fire and gray smoke. Compare floor and wall impacts to check streak orientation, light lifetime and scorch. | `B/docs/rocket-launcher.md`, `B/docs/explosion-decals.md` |
| Needle Rifle | Separate the muzzle flash, broken flight wake, hard-surface glint, embed flash and combine. Five eligible attachments drive one combine. The optical pulse follows the saved deadline and the original projectile owns damage and the single bank. Test the first shot after loading. | `B/docs/needle-rifle.md`, `outputs/Reach-Needle-Rifle-r16` through `r19` |
| M319 and Sword | M319 uses independent flight sparks, hot core and layered detonation. Preserve the M319 r6 path selectors for linear BC7 and native depth behavior. Sword needs a moving emitter, separate core/halo, a contact-gated hit and cooling cuts attached to animated targets. | `B/source/native/M319Think.cpp`, `B/docs/energy-sword-plasma.md`, `B/docs/energy-sword.md` |

Capture the first flash, flight, contact, decay and a frame after cleanup. Tune opacity, depth softening, palette and lifetime independently. Precache resources before the first action. Check smoke against geometry, lit and unlit backgrounds, close walls and moving targets. Give scorch and blade decals bounded UVs and coverage. For skinned overlays, vertex color bytes can contain bone indices. Keep overlay changes local to the effect. Retain shader source, matching DXIL/SPIR-V and applicable MSAA variants.

### 6. Connect the HUD and validate the installed candidate

Use each weapon's icon, meter, reticle layers and display bindings. Drive the curved upper-right cluster from the equipped weapon. Keep the aiming reticle centered. Magnum's outer ring stays fixed. Needle's inner circle expands only to the outer ring. Static reticles stay static through reload and dynamic reticles keep updating. Check enemy-red aim during fire, low/empty warning until insertion and reserve vs. heat. Repeater heat lights complete sections right-to-left. See `B/docs/campaign-hud.md`, `work/reach-reticle-behavior` and `work/reach-needle-reticle-pulse`.

Build a small overlay and verify the candidate package and runtime match their manifests. Use private copies of owner settings/saves. Exercise cold equip/first shot, switching, partial/empty/interrupted reload, repeated input, effect cleanup, campaign save/restore, owner and third-person views. Use the QA input build for event timing and the production executable for final visual proof. Keep diagnostic overrides out of the final capture. For shader changes exercise both renderer backends and relevant MSAA paths. Record what actually ran and any coverage gaps. `B/tools/verify.py` checks the canonical package and `B/tools/verify_installed.py` checks the installation. Back up the predecessor before promotion, retain the guarded rollback, and hash the installed files. The DMR's working examples are `work/dmr-quality/campaign_check.py`, `work/dmr-framing/capture.py` and `outputs/Reach-DMR-Quality`.

## Archived repository handoff

The following December 7 snapshot is retained for its historical implementation notes. Its active task and build IDs have been superseded by the handoff above.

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
