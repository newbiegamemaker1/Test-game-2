#include "WastelandGameMode.h"
#include "Player/WastelandCharacter.h"
#include "AI/WastelandRaider.h"
#include "World/WastelandSupplyCache.h"
#include "Engine/World.h"
#include "Engine/StaticMesh.h"
#include "Engine/StaticMeshActor.h"
#include "Engine/DirectionalLight.h"
#include "Engine/ExponentialHeightFog.h"
#include "Engine/SkyAtmosphere.h"
#include "Engine/SkyLight.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "Components/StaticMeshComponent.h"
#include "Components/DirectionalLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Components/SkyLightComponent.h"
#include "UObject/ConstructorHelpers.h"

namespace
{
    void SpawnBlock(UWorld* World, UStaticMesh* Mesh, const FVector& Location,
        const FVector& Scale, const FRotator& Rotation = FRotator::ZeroRotator)
    {
        if (!World || !Mesh) return;
        FActorSpawnParameters Params;
        Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
        AStaticMeshActor* Actor = World->SpawnActor<AStaticMeshActor>(Location, Rotation, Params);
        if (!Actor) return;
        UStaticMeshComponent* Component = Actor->GetStaticMeshComponent();
        Component->SetStaticMesh(Mesh);
        Component->SetMobility(EComponentMobility::Static);
        Component->SetWorldScale3D(Scale);
        Component->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
    }
}

AWastelandGameMode::AWastelandGameMode()
{
    DefaultPawnClass = AWastelandCharacter::StaticClass();
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cube(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cylinder(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cone(TEXT("/Engine/BasicShapes/Cone.Cone"));
    if (Cube.Succeeded()) CubeMesh = Cube.Object;
    if (Cylinder.Succeeded()) CylinderMesh = Cylinder.Object;
    if (Cone.Succeeded()) ConeMesh = Cone.Object;
}

void AWastelandGameMode::StartPlay()
{
    Super::StartPlay();
    UWorld* World = GetWorld();
    if (!World) return;

    BuildGreyboxOutpost(World);

    // The first greybox pass has no authored PlayerStart/map asset. Place the
    // already-spawned default pawn on the generated slab instead of leaving
    // its capsule intersecting the floor at the world origin.
    if (APlayerController* PlayerController = World->GetFirstPlayerController())
    {
        if (APawn* PlayerPawn = PlayerController->GetPawn())
        {
            FVector SpawnLocation = PlayerPawn->GetActorLocation();
            SpawnLocation.Z = 92.0f; // matches the 92 cm capsule half-height
            PlayerPawn->SetActorLocation(SpawnLocation, false, nullptr, ETeleportType::TeleportPhysics);
            PlayerPawn->SetActorRotation(FRotator(0.0f, 0.0f, 0.0f));
        }
    }

    const FVector RaiderSpawns[] = {
        FVector(760.0f, 180.0f, 100.0f),
        FVector(920.0f, -260.0f, 100.0f),
        FVector(1180.0f, 80.0f, 100.0f)
    };
    for (const FVector& Location : RaiderSpawns)
    {
        FActorSpawnParameters Params;
        Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
        World->SpawnActor<AWastelandRaider>(AWastelandRaider::StaticClass(), Location, FRotator::ZeroRotator, Params);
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
        World->SpawnActor<AWastelandSupplyCache>(AWastelandSupplyCache::StaticClass(), Location, FRotator::ZeroRotator, Params);
    }
}

void AWastelandGameMode::BuildGreyboxOutpost(UWorld* World)
{
    if (!World || !CubeMesh || !CylinderMesh || !ConeMesh) return;

    // A solid slab provides reliable collision for the first greybox pass.
    SpawnBlock(World, CubeMesh, FVector(500.0f, 0.0f, -50.0f), FVector(28.0f, 22.0f, 0.5f));
    SpawnBlock(World, CubeMesh, FVector(500.0f, 0.0f, -3.0f), FVector(11.0f, 2.2f, 0.12f));

    // Scrap-metal perimeter shelters and market stalls.
    const FVector ShelterBases[] = {
        FVector(180.0f, 520.0f, 105.0f), FVector(520.0f, 540.0f, 105.0f),
        FVector(900.0f, 480.0f, 105.0f), FVector(250.0f, -520.0f, 105.0f),
        FVector(680.0f, -540.0f, 105.0f)
    };
    for (int32 i = 0; i < UE_ARRAY_COUNT(ShelterBases); ++i)
    {
        const FVector P = ShelterBases[i];
        SpawnBlock(World, CubeMesh, P, FVector(2.8f, 2.0f, 1.05f), FRotator(0.0f, i * 13.0f, 0.0f));
        SpawnBlock(World, CubeMesh, P + FVector(0.0f, 0.0f, 225.0f), FVector(3.0f, 2.2f, 0.12f), FRotator(0.0f, i * 13.0f, 0.0f));
        SpawnBlock(World, CubeMesh, P + FVector(0.0f, 185.0f, 110.0f), FVector(2.8f, 0.12f, 1.1f));
        SpawnBlock(World, CubeMesh, P + FVector(0.0f, -185.0f, 110.0f), FVector(2.8f, 0.12f, 1.1f));
    }

    // Landmark watchtower, water tanks, barricades and cargo.
    SpawnBlock(World, CubeMesh, FVector(1110.0f, 430.0f, 280.0f), FVector(0.65f, 0.65f, 2.8f));
    SpawnBlock(World, CubeMesh, FVector(1110.0f, 430.0f, 560.0f), FVector(2.0f, 2.0f, 0.18f));
    SpawnBlock(World, CubeMesh, FVector(1110.0f, 430.0f, 650.0f), FVector(1.8f, 1.8f, 0.08f));
    SpawnBlock(World, CylinderMesh, FVector(1050.0f, -400.0f, 90.0f), FVector(1.5f, 1.5f, 1.8f));
    SpawnBlock(World, CylinderMesh, FVector(1170.0f, -410.0f, 90.0f), FVector(1.2f, 1.2f, 1.8f));
    for (int32 i = 0; i < 7; ++i)
    {
        SpawnBlock(World, CubeMesh, FVector(80.0f + i * 125.0f, -90.0f, 48.0f),
            FVector(0.8f, 0.45f, 0.48f), FRotator(0.0f, i % 2 ? 8.0f : -8.0f, 0.0f));
    }
    SpawnBlock(World, ConeMesh, FVector(1320.0f, 620.0f, 100.0f), FVector(3.5f, 3.5f, 2.2f));

    // Warm directional sunlight and atmospheric haze. Art-direction values are
    // deliberately conservative so the scene remains usable on midrange PCs.
    FActorSpawnParameters LightParams;
    LightParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
    if (ADirectionalLight* Sun = World->SpawnActor<ADirectionalLight>(
        FVector::ZeroVector, FRotator(-28.0f, -32.0f, 0.0f), LightParams))
    {
        if (UDirectionalLightComponent* Light = Sun->GetLightComponent())
        {
            Light->SetIntensity(65000.0f);
            Light->SetLightColor(FLinearColor(1.0f, 0.78f, 0.57f));
        }
    }
    if (ASkyAtmosphere* Atmosphere = World->SpawnActor<ASkyAtmosphere>(FVector::ZeroVector, FRotator::ZeroRotator, LightParams))
    {
        Atmosphere->GetComponent()->SetMobility(EComponentMobility::Movable);
    }
    if (AExponentialHeightFog* Fog = World->SpawnActor<AExponentialHeightFog>(FVector::ZeroVector, FRotator::ZeroRotator, LightParams))
    {
        Fog->GetComponent()->FogDensity = 0.012f;
        Fog->GetComponent()->FogHeightFalloff = 0.18f;
        Fog->GetComponent()->StartDistance = 900.0f;
    }
    if (ASkyLight* Sky = World->SpawnActor<ASkyLight>(FVector::ZeroVector, FRotator::ZeroRotator, LightParams))
    {
        Sky->GetLightComponent()->SetMobility(EComponentMobility::Movable);
        Sky->GetLightComponent()->SetIntensity(0.8f);
        Sky->GetLightComponent()->bRealTimeCapture = true;
    }
}
