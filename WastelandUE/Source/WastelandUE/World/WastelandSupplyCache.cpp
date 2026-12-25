#include "WastelandSupplyCache.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Player/WastelandCharacter.h"
#include "UObject/ConstructorHelpers.h"

AWastelandSupplyCache::AWastelandSupplyCache()
{
    PrimaryActorTick.bCanEverTick = false;
    InteractionVolume = CreateDefaultSubobject<USphereComponent>(TEXT("InteractionVolume"));
    SetRootComponent(InteractionVolume);
    InteractionVolume->InitSphereRadius(125.0f);
    InteractionVolume->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
    InteractionVolume->SetCollisionResponseToAllChannels(ECR_Ignore);
    InteractionVolume->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

    CacheVisual = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("CacheVisual"));
    CacheVisual->SetupAttachment(InteractionVolume);
    CacheVisual->SetRelativeScale3D(FVector(0.9f, 0.65f, 0.55f));
    CacheVisual->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
    if (CubeMesh.Succeeded()) CacheVisual->SetStaticMesh(CubeMesh.Object);
}

void AWastelandSupplyCache::Collect()
{
    if (bCollected) return;
    bCollected = true;
    if (UWorld* World = GetWorld())
    {
        if (APlayerController* Controller = World->GetFirstPlayerController())
        {
            if (AWastelandCharacter* Player = Cast<AWastelandCharacter>(Controller->GetPawn()))
            {
                Player->AddScrap(ScrapReward);
                Player->RestoreHunger(FoodReward);
                Player->RestoreThirst(WaterReward);
            }
        }
    }
    Destroy();
}