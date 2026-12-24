#include "WastelandGameMode.h"
#include "Player/WastelandCharacter.h"
#include "AI/WastelandRaider.h"
#include "Engine/World.h"

AWastelandGameMode::AWastelandGameMode()
{
    DefaultPawnClass = AWastelandCharacter::StaticClass();
}

void AWastelandGameMode::StartPlay()
{
    Super::StartPlay();
    if (!GetWorld()) return;

    // Temporary first-encounter placements; replace with authored level spawn points.
    const FVector SpawnOffsets[] = {
        FVector(760.0f, 180.0f, 100.0f),
        FVector(920.0f, -260.0f, 100.0f),
        FVector(1180.0f, 80.0f, 100.0f)
    };

    for (const FVector& Offset : SpawnOffsets)
    {
        FActorSpawnParameters Params;
        Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
        GetWorld()->SpawnActor<AWastelandRaider>(
            AWastelandRaider::StaticClass(), Offset, FRotator::ZeroRotator, Params);
    }
}