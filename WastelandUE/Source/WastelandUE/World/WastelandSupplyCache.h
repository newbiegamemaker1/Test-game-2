#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WastelandSupplyCache.generated.h"

class USphereComponent;
class UStaticMeshComponent;

UCLASS()
class WASTELANDUE_API AWastelandSupplyCache : public AActor
{
    GENERATED_BODY()

public:
    AWastelandSupplyCache();
    void Collect();

protected:
    UPROPERTY(VisibleAnywhere, Category="Cache")
    TObjectPtr<USphereComponent> InteractionVolume;

    UPROPERTY(VisibleAnywhere, Category="Cache")
    TObjectPtr<UStaticMeshComponent> CacheVisual;

    UPROPERTY(EditDefaultsOnly, Category="Loot")
    int32 ScrapReward = 5;

    UPROPERTY(EditDefaultsOnly, Category="Loot")
    float FoodReward = 18.0f;

    UPROPERTY(EditDefaultsOnly, Category="Loot")
    float WaterReward = 22.0f;

    bool bCollected = false;
};