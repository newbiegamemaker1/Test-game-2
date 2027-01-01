#include "WastelandRaider.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "AIController.h"
#include "Kismet/GameplayStatics.h"
#include "Player/WastelandCharacter.h"
#include "UObject/ConstructorHelpers.h"

AWastelandRaider::AWastelandRaider()
{
    PrimaryActorTick.bCanEverTick = true;
    GetCapsuleComponent()->InitCapsuleSize(38.0f, 88.0f);
    GetCharacterMovement()->MaxWalkSpeed = MoveSpeed;
    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.0f, 420.0f, 0.0f);
    bUseControllerRotationYaw = false;
    AIControllerClass = AAIController::StaticClass();
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

    RaiderBody = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RaiderBody"));
    RaiderBody->SetupAttachment(GetCapsuleComponent());
    RaiderBody->SetRelativeLocation(FVector(0.0f, 0.0f, -8.0f));
    RaiderBody->SetRelativeScale3D(FVector(0.48f, 0.38f, 0.72f));
    RaiderBody->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    RaiderHead = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RaiderHead"));
    RaiderHead->SetupAttachment(RaiderBody);
    RaiderHead->SetRelativeLocation(FVector(0.0f, 0.0f, 1.15f));
    RaiderHead->SetRelativeScale3D(FVector(0.4f));
    RaiderHead->SetCollisionEnabled(ECollisionEnabled::NoCollision);

    static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    if (CubeMesh.Succeeded()) RaiderBody->SetStaticMesh(CubeMesh.Object);
    if (SphereMesh.Succeeded()) RaiderHead->SetStaticMesh(SphereMesh.Object);
}

void AWastelandRaider::BeginPlay()
{
    Super::BeginPlay();
    CurrentHealth = MaxHealth;
    GetCharacterMovement()->MaxWalkSpeed = MoveSpeed;
}

void AWastelandRaider::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    AttackCooldownRemaining = FMath::Max(0.0f, AttackCooldownRemaining - DeltaSeconds);

    AWastelandCharacter* Player = Cast<AWastelandCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
    if (!IsValid(Player) || Player->Health <= 0.0f) return;

    const FVector ToPlayer = Player->GetActorLocation() - GetActorLocation();
    const float Distance = ToPlayer.Size2D();
    if (Distance > DetectionRange) return;

    if (Distance > AttackRange)
    {
        AddMovementInput(ToPlayer.GetSafeNormal2D(), 1.0f);
    }
    else if (AttackCooldownRemaining <= 0.0f)
    {
        TryAttack();
    }
}

void AWastelandRaider::TryAttack()
{
    AttackCooldownRemaining = AttackCooldown;
    if (AWastelandCharacter* Player = Cast<AWastelandCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0)))
    {
        Player->ApplyDamage(AttackDamage);
    }
}

float AWastelandRaider::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent,
    AController* EventInstigator, AActor* DamageCauser)
{
    const float AppliedDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
    if (AppliedDamage <= 0.0f || IsActorBeingDestroyed()) return 0.0f;

    CurrentHealth = FMath::Max(0.0f, CurrentHealth - AppliedDamage);
    if (CurrentHealth <= 0.0f) Destroy();
    return AppliedDamage;
}
