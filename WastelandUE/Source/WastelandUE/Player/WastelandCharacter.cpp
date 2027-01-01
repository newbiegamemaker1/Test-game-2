#include "WastelandCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputCoreTypes.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"
#include "UObject/ConstructorHelpers.h"
#include "World/WastelandSupplyCache.h"

AWastelandCharacter::AWastelandCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    GetCapsuleComponent()->InitCapsuleSize(38.0f, 92.0f);
    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 360.0f;
    CameraBoom->SetRelativeLocation(FVector(0.0f, 0.0f, 65.0f));
    CameraBoom->bUsePawnControlRotation = true;
    CameraBoom->bDoCollisionTest = true;
    CameraBoom->ProbeSize = 12.0f;
    FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
    FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
    FollowCamera->bUsePawnControlRotation = false;

    BodyVisual = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PrototypeBody"));
    BodyVisual->SetupAttachment(GetCapsuleComponent());
    BodyVisual->SetRelativeLocation(FVector(0.0f, 0.0f, -12.0f));
    BodyVisual->SetRelativeScale3D(FVector(0.52f, 0.34f, 0.78f));
    BodyVisual->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    HeadVisual = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PrototypeHead"));
    HeadVisual->SetupAttachment(BodyVisual);
    HeadVisual->SetRelativeLocation(FVector(0.0f, 0.0f, 1.18f));
    HeadVisual->SetRelativeScale3D(FVector(0.42f));
    HeadVisual->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    WeaponVisual = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PrototypeWeapon"));
    WeaponVisual->SetupAttachment(BodyVisual);
    WeaponVisual->SetRelativeLocation(FVector(0.0f, 0.55f, 0.32f));
    WeaponVisual->SetRelativeRotation(FRotator(0.0f, 0.0f, 12.0f));
    WeaponVisual->SetRelativeScale3D(FVector(0.12f, 0.12f, 0.75f));
    WeaponVisual->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    if (CubeMesh.Succeeded()) { BodyVisual->SetStaticMesh(CubeMesh.Object); WeaponVisual->SetStaticMesh(CubeMesh.Object); }
    if (SphereMesh.Succeeded()) HeadVisual->SetStaticMesh(SphereMesh.Object);
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.0f, 540.0f, 0.0f);
    bUseControllerRotationYaw = false;
}
void AWastelandCharacter::BeginPlay() { Super::BeginPlay(); GetCharacterMovement()->MaxWalkSpeed = WalkSpeed; }
void AWastelandCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    Hunger = FMath::Clamp(Hunger - HungerDrainPerSecond * DeltaSeconds, 0.0f, 100.0f);
    Thirst = FMath::Clamp(Thirst - ThirstDrainPerSecond * DeltaSeconds, 0.0f, 100.0f);
    if (Hunger <= 0.0f || Thirst <= 0.0f) Health = FMath::Max(0.0f, Health - 0.8f * DeltaSeconds);
}
void AWastelandCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
    check(PlayerInputComponent);
    PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &AWastelandCharacter::MoveForward);
    PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &AWastelandCharacter::MoveRight);
    PlayerInputComponent->BindAxis(TEXT("Turn"), this, &AWastelandCharacter::Turn);
    PlayerInputComponent->BindAxis(TEXT("LookUp"), this, &AWastelandCharacter::LookUp);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Pressed, this, &ACharacter::Jump);
    PlayerInputComponent->BindAction(TEXT("Jump"), IE_Released, this, &ACharacter::StopJumping);
    PlayerInputComponent->BindAction(TEXT("Sprint"), IE_Pressed, this, &AWastelandCharacter::StartSprint);
    PlayerInputComponent->BindAction(TEXT("Sprint"), IE_Released, this, &AWastelandCharacter::StopSprint);
    PlayerInputComponent->BindAction(TEXT("Attack"), IE_Pressed, this, &AWastelandCharacter::Attack);
    PlayerInputComponent->BindAction(TEXT("Interact"), IE_Pressed, this, &AWastelandCharacter::Interact);
}
void AWastelandCharacter::MoveForward(float Value)
{
    if (Controller && FMath::Abs(Value) > KINDA_SMALL_NUMBER) {
        const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
        AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X), Value);
    }
}
void AWastelandCharacter::MoveRight(float Value)
{
    if (Controller && FMath::Abs(Value) > KINDA_SMALL_NUMBER) {
        const FRotator YawRotation(0.0f, Controller->GetControlRotation().Yaw, 0.0f);
        AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y), Value);
    }
}
void AWastelandCharacter::Turn(float Value) { AddControllerYawInput(Value); }
void AWastelandCharacter::LookUp(float Value) { AddControllerPitchInput(Value); }
void AWastelandCharacter::StartSprint() { GetCharacterMovement()->MaxWalkSpeed = SprintSpeed; }
void AWastelandCharacter::StopSprint() { GetCharacterMovement()->MaxWalkSpeed = WalkSpeed; }
void AWastelandCharacter::Attack()
{
    if (bIsAttacking || !GetWorld()) return;
    bIsAttacking = true;
    const FRotator AimRotation = Controller ? FRotator(0.0f, Controller->GetControlRotation().Yaw, 0.0f) : GetActorRotation();
    const FVector Start = GetActorLocation() + FVector(0.0f, 0.0f, 55.0f);
    const FVector End = Start + AimRotation.Vector() * AttackRange;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(WastelandMelee), false, this);
    FHitResult Hit;
    if (GetWorld()->SweepSingleByChannel(Hit, Start, End, FQuat::Identity, ECC_Pawn, FCollisionShape::MakeSphere(58.0f), Params)) {
        if (AActor* HitActor = Hit.GetActor()) UGameplayStatics::ApplyDamage(HitActor, AttackDamage, GetController(), this, UDamageType::StaticClass());
    }
    GetWorldTimerManager().SetTimer(AttackTimerHandle, this, &AWastelandCharacter::FinishAttack, 0.48f, false);
}
void AWastelandCharacter::Interact()
{
    if (!GetWorld()) return;
    FVector ViewLocation = GetActorLocation() + FVector(0.0f, 0.0f, 55.0f);
    FRotator ViewRotation = GetActorRotation();
    if (Controller) Controller->GetPlayerViewPoint(ViewLocation, ViewRotation);
    const FVector Start = ViewLocation;
    const FVector End = Start + ViewRotation.Vector() * InteractionRange;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(WastelandInteract), false, this);
    FHitResult Hit;
    if (GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params))
    {
        if (AWastelandSupplyCache* Cache = Cast<AWastelandSupplyCache>(Hit.GetActor())) Cache->Collect();
    }
}
void AWastelandCharacter::FinishAttack() { bIsAttacking = false; }
void AWastelandCharacter::RestoreHunger(float Amount) { Hunger = FMath::Clamp(Hunger + FMath::Max(0.0f, Amount), 0.0f, 100.0f); }
void AWastelandCharacter::RestoreThirst(float Amount) { Thirst = FMath::Clamp(Thirst + FMath::Max(0.0f, Amount), 0.0f, 100.0f); }
void AWastelandCharacter::ApplyDamage(float Amount) { Health = FMath::Clamp(Health - FMath::Max(0.0f, Amount), 0.0f, 100.0f); }
void AWastelandCharacter::AddScrap(int32 Amount) { Scrap = FMath::Max(0, Scrap + FMath::Max(0, Amount)); }