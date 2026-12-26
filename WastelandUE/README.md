# WASTELAND — Unreal Engine 5.9 foundation

Separate Unreal C++ project on branch `unreal/ue5-foundation`. The browser prototype remains unchanged on `main`.

## Current source foundation

- UE 5.9 project descriptor and C++ game/editor targets.
- Third-person Character with spring-arm camera and collision probe.
- Camera-relative movement, mouse look, jump and sprint.
- Basic melee sweep and damage dispatch.
- Hunger, thirst and health values with starvation/dehydration damage.
- Three greybox raiders pursue and attack the player; melee damage can destroy them.
- Three supply caches can be targeted with E to award scrap and restore hunger/thirst.
- Primitive greybox visuals only; these are gameplay placeholders, not production art.
- Static source-integrity CI checks validate project structure and expected symbols. These checks are not an Unreal compile.

## Verification status

The generated outpost and gameplay code remain greybox source only. This source has **not** been compiled or launched in Unreal Editor. The GitHub connection does not provide an Unreal Engine installation, Windows build host or attached Android device. No packaged PC build or APK is claimed. There is no authored production-art desert outpost map, animation blueprint, firearm inventory/fire/reload system, navmesh/pathfinding, NPC dialogue, save system or production HUD. The runtime outpost uses engine primitive meshes and is not visually close to the cinematic concept reference yet.

## Local setup

1. Install Unreal Engine 5.9 through the Epic Games Launcher.
2. Install Visual Studio with Desktop development with C++ and Game development with C++ workloads.
3. Clone the repository and check out `unreal/ue5-foundation`.
4. Open `WastelandUE/WastelandUE.uproject` and allow project files to generate.
5. Build the Development Editor target, then launch the project.
6. Read `ASSET_PIPELINE.md` before importing art.

## Controls

- WASD: move; mouse: look; Space: jump; Left Shift: sprint; left mouse: melee; E: collect a supply cache when facing it.

## Android direction

Use the Android SDK/NDK/JDK versions required by UE 5.9 through Turnkey/SDK Manager. Start with the mobile renderer, reduced material complexity, texture sizes and particle counts. Do not assume desktop Lumen/Nanite settings translate to the phone. Profile an actual APK on the user's Galaxy Note 20 Ultra before making performance claims.

## Next milestones

1. Compile and validate controller, raider encounter and supply cache interaction in UE 5.9 editor.
2. Replace primitives with licensed/original survivor, enemy and weapon assets; wire animation blueprints and sockets.
3. Build a greybox desert outpost with cover, navigation and hostile encounter lanes.
4. Add AI perception/state behavior, firearm equip/fire/reload, damage feedback and enemy death.
5. Add inventory UI, save/load, objective progression and HUD.
6. Add touch controls, package Android, and profile on the physical phone.

See `ASSET_PIPELINE.md` for visual requirements and import process.
