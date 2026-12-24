# WASTELAND — Unreal Engine 5.9 foundation

Separate Unreal C++ project on branch `unreal/ue5-foundation`. The browser prototype remains unchanged on `main`.

## Current source foundation

- UE 5.9 project descriptor and C++ game/editor targets.
- Third-person Character with spring-arm camera and collision probe.
- Camera-relative movement, mouse look, jump and sprint.
- Basic melee sweep and damage dispatch.
- Hunger, thirst and health values with starvation/dehydration damage.
- First hostile encounter: three greybox raiders spawn from the game mode, pursue the player within a detection radius, attack at close range, receive melee damage and are destroyed at zero health.
- Primitive greybox body/head/weapon visuals only; no production character or enemy art yet.
- Static source-integrity CI checks validate project structure and expected symbols. These checks are not an Unreal compile.

## Verification status — read before assuming this is playable

This source has **not** been compiled or launched in Unreal Editor. The available GitHub connection does not provide an Unreal Engine installation, Windows build host or attached Android device. No packaged PC build or APK is claimed. The prototype still uses primitive meshes, has no authored desert outpost map, no animation blueprint, no weapon inventory/fire/reload system, no navmesh/pathfinding, no NPC dialogue, no loot loop, no save system and no production HUD.

## Local setup

1. Install Unreal Engine 5.9 through the Epic Games Launcher.
2. Install Visual Studio with Desktop development with C++ and Game development with C++ workloads.
3. Clone the repository and check out `unreal/ue5-foundation`.
4. Open `WastelandUE/WastelandUE.uproject` and allow project files to generate.
5. Build the Development Editor target, then launch the project.
6. Read `ASSET_PIPELINE.md` before importing art.

## Controls in current source

- WASD: move; mouse: look; Space: jump; Left Shift: sprint; left mouse: melee.

## Android direction

Install the Android SDK/NDK/JDK versions required by the UE 5.9 toolchain through Turnkey/SDK Manager. Start with the mobile renderer, reduced material complexity, texture sizes and particle counts. Do not assume desktop Lumen/Nanite settings translate to the phone. Profile an actual APK on the user's Galaxy Note 20 Ultra before making performance claims.

## Next milestones

1. Compile and validate controller and raider encounter in UE 5.9 editor.
2. Replace primitives with licensed/original survivor and weapon assets; wire animation blueprint and sockets.
3. Build greybox desert outpost with loot, cover, navigation and first hostile encounter.
4. Add AI perception/state behavior, weapon equip/fire/reload, damage feedback and enemy death.
5. Add inventory, consumables, save/load, objective progression and HUD.
6. Add touch controls, package Android, and profile on the physical phone.

See `ASSET_PIPELINE.md` for visual requirements and import process.
