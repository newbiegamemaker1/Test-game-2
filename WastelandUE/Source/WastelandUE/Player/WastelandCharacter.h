#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "WastelandCharacter.generated.h"
class USpringArmComponent;
class UCameraComponent;
class UStaticMeshComponent;
UCLASS()
class WASTELANDUE_API AWastelandCharacter : public ACharacter
{
    GENERATED_BODY()
public:
    AWastelandCharacter();
    virtual void Tick(float DeltaSeconds) override;
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
    UFUNCTION(BlueprintCallable, Category="Survival") void RestoreHunger(float Amount);
    UFUNCTION(BlueprintCallable, Category="Survival") void RestoreThirst(float Amount);
    UFUNCTION(BlueprintCallable, Category="Survival") void ApplyDamage(float Amount);
    UFUNCTION(BlueprintCallable, Category="Inventory") void AddScrap(int32 Amount);
protected:
    virtual void BeginPlay() override;
    void MoveForward(float Value);
    void MoveRight(float Value);
    void Turn(float Value);
    void LookUp(float Value);
    void StartSprint();
    void StopSprint();
    void Attack();
    void Interact();
    void FinishAttack();
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera") TObjectPtr<USpringArmComponent> CameraBoom;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera") TObjectPtr<UCameraComponent> FollowCamera;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Prototype Visuals") TObjectPtr<UStaticMeshComponent> BodyVisual;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Prototype Visuals") TObjectPtr<UStaticMeshComponent> HeadVisual;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Prototype Visuals") TObjectPtr<UStaticMeshComponent> WeaponVisual;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Movement") float WalkSpeed = 420.0f;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Movement") float SprintSpeed = 680.0f;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat") float AttackDamage = 25.0f;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Combat") float AttackRange = 185.0f;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Interaction") float InteractionRange = 300.0f;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Survival") float HungerDrainPerSecond = 0.035f;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Survival") float ThirstDrainPerSecond = 0.055f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Survival") float Health = 100.0f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Survival") float Hunger = 100.0f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Survival") float Thirst = 100.0f;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Inventory") int32 Scrap = 0;
    bool bIsAttacking = false;
    FTimerHandle AttackTimerHandle;
};