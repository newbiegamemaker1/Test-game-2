#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "WastelandGameMode.generated.h"

UCLASS()
class WASTELANDUE_API AWastelandGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AWastelandGameMode();
    virtual void StartPlay() override;

private:
    void BuildGreyboxOutpost(UWorld* World);
};