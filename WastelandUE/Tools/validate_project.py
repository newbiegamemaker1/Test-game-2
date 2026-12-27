#!/usr/bin/env python3
"""Static integrity checks for WASTELAND's Unreal project. Not an Unreal compile."""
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
]
missing = [p for p in required if not (root / p).is_file()]
assert not missing, f"Missing source files: {missing}"

character = (root / "Source/WastelandUE/Player/WastelandCharacter.cpp").read_text()
for symbol in ("MoveForward", "MoveRight", "StartSprint", "Attack", "Interact", "AddScrap", "RestoreHunger", "RestoreThirst"):
    assert symbol in character, f"Missing player behavior: {symbol}"

raider = (root / "Source/WastelandUE/AI/WastelandRaider.cpp").read_text()
for symbol in ("DetectionRange", "TryAttack", "TakeDamage", "Destroy", "PlacedInWorldOrSpawned"):
    assert symbol in raider, f"Missing raider behavior: {symbol}"

cache = (root / "Source/WastelandUE/World/WastelandSupplyCache.cpp").read_text()
for symbol in ("Collect", "AddScrap", "RestoreHunger", "RestoreThirst"):
    assert symbol in cache, f"Missing supply-cache behavior: {symbol}"

game_mode = (root / "Source/WastelandUE/Game/WastelandGameMode.cpp").read_text()
assert "SpawnActor<AWastelandRaider>" in game_mode
assert "SpawnActor<AWastelandSupplyCache>" in game_mode
assert "BuildGreyboxOutpost(World)" in game_mode
assert "FObjectFinder<UStaticMesh>" in game_mode
assert "CubeMesh = Cube.Object" in game_mode
assert "SpawnBlock(World" in game_mode
assert "ADirectionalLight" in game_mode and "AExponentialHeightFog" in game_mode
assert not re.search(r"\bSpawnBlock\(World,\s*Cube\s*,", game_mode), "Undefined Cube mesh reference"
assert not re.search(r"\bCube\.Object", game_mode), "Stale local Cube reference"
assert not re.search(r"\bCylinder\.Object", game_mode), "Stale local Cylinder reference"
game_mode_header = (root / "Source/WastelandUE/Game/WastelandGameMode.h").read_text()
assert game_mode_header.index("class UStaticMesh;") < game_mode_header.index("UCLASS()"), "UStaticMesh forward declaration must precede UCLASS"

input_config = (root / "Config/DefaultInput.ini").read_text()
assert 'ActionName="Interact",Key=E' in input_config
print("WASTELAND Unreal source integrity checks passed.")
print("NOTE: static validation only; no Unreal compilation or runtime test was performed.")
