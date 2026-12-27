#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "WastelandGameMode.generated.h"

class UStaticMesh;

UCLASS()
class WASTELANDUE_API AWastelandGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AWastelandGameMode();
    virtual void StartPlay() override;

private:
    void BuildGreyboxOutpost(UWorld* World);

    UPROPERTY()
    TObjectPtr<UStaticMesh> CubeMesh;

    UPROPERTY()
    TObjectPtr<UStaticMesh> CylinderMesh;

    UPROPERTY()
    TObjectPtr<UStaticMesh> ConeMesh;
};
