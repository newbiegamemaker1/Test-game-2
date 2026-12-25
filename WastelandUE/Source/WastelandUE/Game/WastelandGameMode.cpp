#include "WastelandGameMode.h"
#include "Player/WastelandCharacter.h"
#include "AI/WastelandRaider.h"
#include "World/WastelandSupplyCache.h"
#include "Engine/World.h"

AWastelandGameMode::AWastelandGameMode()
{
    DefaultPawnClass = AWastelandCharacter::StaticClass();
}

void AWastelandGameMode::StartPlay()
{
    Super::StartPlay();
    if (!GetWorld()) return;

    const FVector RaiderSpawns[] = {
        FVector(760.0f, 180.0f, 100.0f),
        FVector(920.0f, -260.0f, 100.0f),
        FVector(1180.0f, 80.0f, 100.0f)
    };
    for (const FVector& Location : RaiderSpawns)
    {
        FActorSpawnParameters Params;
        Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
        GetWorld()->SpawnActor<AWastelandRaider>(AWastelandRaider::StaticClass(), Location, FRotator::ZeroRotator, Params);
    }

    const FVector CacheSpawns[] = {
        FVector(320.0f, 220.0f, 70.0f),
        FVector(480.0f, -180.0f, 70.0f),
        FVector(620.0f, 260.0f, 70.0f)
    };
    for (const FVector& Location : CacheSpawns)
    {
        FActorSpawnParameters Params;
        Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
        GetWorld()->SpawnActor<AWastelandSupplyCache>(AWastelandSupplyCache::StaticClass(), Location, FRotator::ZeroRotator, Params);
    }
}