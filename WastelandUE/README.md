# WASTELAND — Unreal Engine 5.9 foundation

This is the separate Unreal C++ project foundation. The existing Three.js browser prototype remains on `main`; this work lives on `unreal/ue5-foundation`.

## Current status

- Unreal project descriptor and C++ game/editor targets are present.
- Enhanced Input is enabled as a project plugin and module dependency.
- **Not yet compiled or launched in Unreal Editor.** This repository/CI environment does not itself prove an Unreal Engine installation.
- No playable Unreal level, imported art, packaged PC build, or Android APK is claimed at this stage.

## Open locally

1. Install Unreal Engine 5.9 through the Epic Games Launcher.
2. Install Visual Studio 2026 with Desktop development with C++ and Game development with C++ workloads.
3. Install the Android platform components through Epic's Android setup documentation only when preparing the phone build.
4. Open `WastelandUE.uproject`, allow project files to generate, then build the Development Editor target.

## Visual and platform direction

The supplied cinematic outpost image is the art-direction reference, not an in-game asset. Build the PC environment first with authored or properly licensed meshes, materials, skeletal characters, animation assets, lighting and VFX. Keep mobile scalability separate: do not assume desktop Lumen/Nanite settings will run on the phone. Profile on the actual target device before selecting Android quality defaults.

## Planned vertical slice

1. Third-person survivor movement, camera and animation.
2. Outpost greybox with traversal boundaries and interactable loot.
3. Weapon equip, aiming, melee/firearm combat and enemy damage.
4. Survival stats, inventory, consumables and save/load.
5. Android touch controls, packaging and device profiling.

## Asset provenance

Only add assets with documented source and license. Keep purchased/marketplace assets out of Git unless their license explicitly permits redistribution.