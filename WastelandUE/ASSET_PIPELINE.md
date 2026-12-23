# WASTELAND asset pipeline and visual target

The cinematic outpost reference is a quality and composition target, not an included game asset. The current C++ character uses primitive engine meshes only to make the first controller visible during greybox testing.

## First environment slice
Create a compact, traversable desert outpost with a central arrival lane, landmark watchtower, modular scrap-metal stalls, corrugated shelters, cable runs, barriers, water tanks, distant mesas, a crashed industrial hull, sand, rock, dust and a hostile approach route.

Use Nanite selectively for suitable desktop environment meshes. Use conventional LODs and simplified collision for mobile. Treat Lumen as a desktop quality option, not an Android baseline. Use a supported mobile lighting path for the phone target. Reduce Niagara spawn counts and overdraw on mobile.

## Required production assets
- Survivor: licensed/original humanoid skeletal mesh, skeleton, locomotion, idle, run, jump, attack and reload animations.
- Weapons: rifle and machete meshes, sockets, reload and recoil animations.
- Enemies: skeletal mesh, patrol/chase/attack/hit/death animation set.
- Outpost: modular structures, terrain, rock formations, props, collision and LODs.
- Materials: sand, weathered steel, painted fabric, leather, skin, foliage and decals.
- Audio: footsteps, wind, weapon handling, impacts, enemy cues and ambience.
- UI: health, hunger, thirst, ammo, interaction prompt, inventory and objective panel.

## Import and licensing
1. Prefer original assets or Fab assets whose license permits use in the project.
2. Record title, creator, source URL, license, version and import date in ASSET_CREDITS.md.
3. Do not commit purchased binaries or redistribute assets unless the license explicitly permits it.
4. Validate collision, LODs, shaders, memory, frame pacing and thermal behavior on actual hardware.
5. Keep desktop and mobile material/texture quality tiers separate.

## Quality gates
- No primitive placeholders in a milestone presented as art-complete.
- No visual claim based solely on concept images.
- Capture actual editor/game screenshots and a recorded gameplay run.
- Profile desktop and Android separately; record device, resolution and frame-time data.
