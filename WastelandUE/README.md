# WASTELAND — Unreal Engine 5.9 foundation

Separate Unreal C++ project on branch unreal/ue5-foundation. The browser prototype remains unchanged on main.

## Implemented in source
- UE 5.9 project descriptor and C++ game/editor targets.
- Third-person Character with spring-arm camera and collision probe.
- Camera-relative WASD movement, mouse look, jump and sprint.
- Basic melee sweep and damage dispatch.
- Hunger, thirst and health values with starvation/dehydration damage.
- Visible primitive greybox body/head/weapon pending final art.
- Game mode selecting the WASTELAND character.
- Starter keyboard input mappings.

## Verification status
This source has not been compiled or launched in Unreal Editor. The available GitHub connection does not provide an Unreal Engine installation, Windows build host or attached Android device. No packaged PC build or APK is claimed. The primitive character is a greybox placeholder, not the final cinematic survivor. No playable outpost level or production art assets are included.

## Local setup
1. Install Unreal Engine 5.9 through the Epic Games Launcher.
2. Install Visual Studio with Desktop development with C++ and Game development with C++ workloads.
3. Clone the repository and check out unreal/ue5-foundation.
4. Open WastelandUE/WastelandUE.uproject and allow project files to generate.
5. Build the Development Editor target, then launch the project.
6. Read ASSET_PIPELINE.md before importing art.

## Controls in current source
- WASD: move; mouse: look; Space: jump; Left Shift: sprint; left mouse: melee.

## Android direction
Install the Android SDK/NDK/JDK versions required by the UE 5.9 toolchain through Turnkey/SDK Manager. Start with the mobile renderer, reduced material complexity, texture sizes and particle counts. Do not assume desktop Lumen/Nanite settings translate to the phone. Profile an actual APK on the user's Galaxy Note 20 Ultra before making performance claims.

## Next milestones
1. Compile and validate controller in UE 5.9 editor.
2. Replace primitives with licensed/original survivor and weapon assets; wire animation blueprint and sockets.
3. Build greybox desert outpost with loot, cover, navigation and first hostile encounter.
4. Add AI perception/state behavior, weapon equip/fire/reload, damage feedback and enemy death.
5. Add inventory, consumables, save/load, objective progression and HUD.
6. Add touch controls, package Android, and profile on the physical phone.

See ASSET_PIPELINE.md for visual requirements and import process.
