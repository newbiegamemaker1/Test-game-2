#!/usr/bin/env python3
"""Static integrity checks for WASTELAND UE source/config. Not an Unreal compile."""
import json
import re
from pathlib import Path

root = Path(__file__).resolve().parents[1]
data = json.loads((root / "WastelandUE.uproject").read_text(encoding="utf-8"))
assert data["EngineAssociation"] == "5.9"
assert any(m.get("Name") == "WastelandUE" and m.get("Type") == "Runtime" for m in data.get("Modules", []))

required = [
    "Source/WastelandUE.Target.cs", "Source/WastelandUEEditor.Target.cs",
    "Source/WastelandUE/WastelandUE.Build.cs", "Source/WastelandUE/WastelandUE.cpp",
    "Source/WastelandUE/Player/WastelandCharacter.h", "Source/WastelandUE/Player/WastelandCharacter.cpp",
    "Source/WastelandUE/Game/WastelandGameMode.h", "Source/WastelandUE/Game/WastelandGameMode.cpp",
    "Source/WastelandUE/AI/WastelandRaider.h", "Source/WastelandUE/AI/WastelandRaider.cpp",
    "Source/WastelandUE/World/WastelandSupplyCache.h", "Source/WastelandUE/World/WastelandSupplyCache.cpp",
    "Config/DefaultEngine.ini", "Config/DefaultInput.ini",
    "Config/DefaultDeviceProfiles.ini", "Config/DefaultScalability.ini", "ANDROID_BUILD.md",
]
missing = [p for p in required if not (root / p).is_file()]
assert not missing, f"Missing project files: {missing}"

character = (root / "Source/WastelandUE/Player/WastelandCharacter.cpp").read_text()
for symbol in ("MoveForward", "MoveRight", "StartSprint", "Attack", "Interact", "AddScrap", "RestoreHunger", "RestoreThirst", "Controller->GetControlRotation().Yaw", "Controller->GetPlayerViewPoint"):
    assert symbol in character, f"Missing player behavior: {symbol}"

raider = (root / "Source/WastelandUE/AI/WastelandRaider.cpp").read_text()
for symbol in ("DetectionRange", "TryAttack", "TakeDamage", "Destroy", "AIControllerClass = AAIController::StaticClass()", "PlacedInWorldOrSpawned"):
    assert symbol in raider, f"Missing raider behavior: {symbol}"

cache = (root / "Source/WastelandUE/World/WastelandSupplyCache.cpp").read_text()
for symbol in ("Collect", "AddScrap", "RestoreHunger", "RestoreThirst"):
    assert symbol in cache, f"Missing supply-cache behavior: {symbol}"

game_mode = (root / "Source/WastelandUE/Game/WastelandGameMode.cpp").read_text()
assert "SpawnActor<AWastelandRaider>" in game_mode
assert "SpawnActor<AWastelandSupplyCache>" in game_mode
assert "BuildGreyboxOutpost(World)" in game_mode
assert "GetFirstPlayerController()" in game_mode
assert "SpawnLocation.Z = 92.0f" in game_mode
assert "ETeleportType::TeleportPhysics" in game_mode
assert "FObjectFinder<UStaticMesh>" in game_mode
assert "CubeMesh = Cube.Object" in game_mode
assert "SpawnBlock(World" in game_mode
assert "ADirectionalLight" in game_mode and "AExponentialHeightFog" in game_mode
assert not re.search(r"\bSpawnBlock\(World,\s*Cube\s*,", game_mode), "Undefined Cube mesh reference"
game_mode_header = (root / "Source/WastelandUE/Game/WastelandGameMode.h").read_text()
assert game_mode_header.index("class UStaticMesh;") < game_mode_header.index("UCLASS()"), "UStaticMesh forward declaration must precede UCLASS"

engine = (root / "Config/DefaultEngine.ini").read_text()
assert "bAlwaysShowTouchInterface=True" in engine
assert "DefaultVirtualJoysticks" in engine
assert "bBuildForArm64=True" in engine
assert "MinSDKVersion=26" in engine
profiles = (root / "Config/DefaultDeviceProfiles.ini").read_text()
for profile in ("Android_Low", "Android_Mid", "Android_High"):
    assert f"[{profile} DeviceProfile]" in profiles, f"Missing {profile} quality tier"
scalability = (root / "Config/DefaultScalability.ini").read_text()
for group in ("ViewDistanceQuality", "ShadowQuality", "EffectsQuality", "TextureQuality"):
    assert f"[{group}@0]" in scalability and f"[{group}@3]" in scalability

input_config = (root / "Config/DefaultInput.ini").read_text()
assert 'ActionName="Interact",Key=E' in input_config
print("WASTELAND Unreal source/config integrity checks passed.")
print("NOTE: static validation only; no Unreal compilation, editor launch, APK packaging, or physical-device test was performed.")
