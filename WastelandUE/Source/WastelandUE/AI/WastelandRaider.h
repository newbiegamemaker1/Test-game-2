#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "WastelandRaider.generated.h"

class UStaticMeshComponent;

UCLASS()
class WASTELANDUE_API AWastelandRaider : public ACharacter
{
    GENERATED_BODY()

public:
    AWastelandRaider();
    virtual void Tick(float DeltaSeconds) override;
    virtual float TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,
        AController* EventInstigator, AActor* DamageCauser) override;

protected:
    virtual void BeginPlay() override;
    void TryAttack();

    UPROPERTY(VisibleAnywhere, Category="Prototype Visuals")
    TObjectPtr<UStaticMeshComponent> RaiderBody;

    UPROPERTY(VisibleAnywhere, Category="Prototype Visuals")
    TObjectPtr<UStaticMeshComponent> RaiderHead;

    UPROPERTY(EditDefaultsOnly, Category="AI")
    float DetectionRange = 1800.0f;

    UPROPERTY(EditDefaultsOnly, Category="AI")
    float AttackRange = 145.0f;

    UPROPERTY(EditDefaultsOnly, Category="AI")
    float MoveSpeed = 250.0f;

    UPROPERTY(EditDefaultsOnly, Category="Combat")
    float AttackDamage = 8.0f;

    UPROPERTY(EditDefaultsOnly, Category="Combat")
    float AttackCooldown = 1.4f;

    UPROPERTY(EditDefaultsOnly, Category="Combat")
    float MaxHealth = 60.0f;

    float CurrentHealth = 60.0f;
    float AttackCooldownRemaining = 0.0f;
};