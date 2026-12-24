#!/usr/bin/env python3
"""Static integrity checks for WASTELAND's Unreal project.

This is not an UnrealBuildTool compile and must never be reported as one.
"""
import json
from pathlib import Path

root = Path(__file__).resolve().parents[1]
project = root / "WastelandUE.uproject"
data = json.loads(project.read_text(encoding="utf-8"))
assert data["EngineAssociation"] == "5.9", "Project must target the documented UE 5.9 toolchain"
modules = data.get("Modules", [])
assert any(m.get("Name") == "WastelandUE" and m.get("Type") == "Runtime" for m in modules)

required = [
    "Source/WastelandUE.Target.cs",
    "Source/WastelandUEEditor.Target.cs",
    "Source/WastelandUE/WastelandUE.Build.cs",
    "Source/WastelandUE/WastelandUE.cpp",
    "Source/WastelandUE/Player/WastelandCharacter.h",
    "Source/WastelandUE/Player/WastelandCharacter.cpp",
    "Source/WastelandUE/Game/WastelandGameMode.h",
    "Source/WastelandUE/Game/WastelandGameMode.cpp",
    "Source/WastelandUE/AI/WastelandRaider.h",
    "Source/WastelandUE/AI/WastelandRaider.cpp",
]
missing = [p for p in required if not (root / p).is_file()]
assert not missing, f"Missing Unreal source files: {missing}"

build_cs = (root / "Source/WastelandUE/WastelandUE.Build.cs").read_text()
for module in ("Core", "CoreUObject", "Engine", "InputCore"):
    assert f'"{module}"' in build_cs, f"Missing module dependency: {module}"

character = (root / "Source/WastelandUE/Player/WastelandCharacter.cpp").read_text()
for feature in ("MoveForward", "MoveRight", "StartSprint", "Attack", "RestoreHunger", "RestoreThirst"):
    assert feature in character, f"Expected player feature missing: {feature}"

raider = (root / "Source/WastelandUE/AI/WastelandRaider.cpp").read_text()
for feature in ("DetectionRange", "TryAttack", "TakeDamage", "Destroy"):
    assert feature in raider, f"Expected raider behavior missing: {feature}"

game_mode = (root / "Source/WastelandUE/Game/WastelandGameMode.cpp").read_text()
assert "SpawnActor<AWastelandRaider>" in game_mode, "First encounter is not wired into game mode"

print("WASTELAND Unreal source integrity checks passed.")
print("NOTE: This validates project structure and expected source symbols only; it does not compile or launch Unreal Engine.")
