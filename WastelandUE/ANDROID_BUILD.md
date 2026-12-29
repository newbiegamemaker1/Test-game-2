# WASTELAND Android build notes

## Target
- Initial device target: Samsung Galaxy Note 20 Ultra.
- Package architecture: ARM64.
- Minimum Android API: 26 in the project configuration; verify the final SDK/NDK/JDK combination against the selected UE 5.9 installation before packaging.
- Touch input currently enables Unreal default virtual joysticks. This is only a temporary movement control; custom combat, interaction and inventory touch UI still need to be authored.

## Rendering strategy
The Android profile deliberately avoids assuming desktop Lumen/Nanite support. Use the mobile renderer, mobile-compatible materials, baked/static lighting where practical, reduced shadow distance, texture streaming and scalable effects. Keep high-end desktop lighting and assets in a separate PC quality tier.

## Required local packaging steps
1. Install UE 5.9 and its Android platform support through Epic Games Launcher / Turnkey.
2. Install the Android SDK, NDK and JDK versions explicitly requested by that engine installation. Do not substitute arbitrary newer versions.
3. Open WastelandUE.uproject, allow project files to generate, and compile the Development Editor target.
4. Fix all compile and asset validation errors before packaging.
5. In Project Settings, configure Android signing for distribution; never commit private keystores or passwords.
6. Package an ARM64 Development APK first, install it on the physical Note 20 Ultra, and record startup, frame pacing, thermals, input, memory and crash results.
7. Only after device testing, produce a Shipping APK and publish its checksum.

## Current limitation
The repository contains C++ source and configuration, not a compiled Unreal project or APK. Static GitHub checks do not compile Unreal code. No Android device is attached to GitHub Actions, so physical-device performance and compatibility remain unverified.
