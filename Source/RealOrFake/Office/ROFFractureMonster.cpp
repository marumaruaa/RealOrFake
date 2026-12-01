#include "ROFFractureMonster.h"
#include "ROFThirdPersonCharacter.h"
#include "ROFFractureGameMode.h"
#include "AIController.h"
#include "Animation/AnimInstance.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/SkeletalMesh.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "UObject/ConstructorHelpers.h"

AROFFractureMonster::AROFFractureMonster()
{
    PrimaryActorTick.bCanEverTick = true;
    PrimaryActorTick.TickInterval = .2f;
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
    AIControllerClass = AAIController::StaticClass();
    AttackDamage = 10;
    AttackInterval = 1.25f;
    GetCharacterMovement()->MaxWalkSpeed = 290;
    GetCharacterMovement()->bOrientRotationToMovement = true;
    static ConstructorHelpers::FObjectFinder<USkeletalMesh> Body(TEXT("/Game/Characters/Mannequins/Meshes/SKM_Manny_Simple"));
    static ConstructorHelpers::FClassFinder<UAnimInstance> Anim(TEXT("/Game/Characters/Mannequins/Anims/Unarmed/ABP_Unarmed"));
    GetMesh()->SetSkeletalMesh(Body.Object);
    GetMesh()->SetRelativeLocation(FVector(0,0,-88));
    GetMesh()->SetRelativeRotation(FRotator(0,-90,0));
    GetMesh()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    GetMesh()->SetAnimInstanceClass(Anim.Class);
}

void AROFFractureMonster::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    auto* AI = Cast<AAIController>(GetController());
    auto* Target = Cast<AROFThirdPersonCharacter>(UGameplayStatics::GetPlayerPawn(this, 0));
    if (!AI || !Target || Health <= 0) return;
    const FVector Offset = Target->GetActorLocation() - GetActorLocation();
    if (Target->Health <= 0 || Offset.Size() > 1500 || !AI->LineOfSightTo(Target))
    {
        AI->StopMovement();
        return;
    }
    if (Offset.Size() > AttackReach)
    {
        AI->MoveToActor(Target, 35.f, false);
        return;
    }
    AI->StopMovement();
    Strike(Offset.GetSafeNormal2D(), AROFThirdPersonCharacter::StaticClass());
}

void AROFFractureMonster::OnDefeated()
{
    Super::OnDefeated();
    if (auto* Mode = GetWorld()->GetAuthGameMode<AROFFractureGameMode>()) Mode->bEncounterCleared = true;
    Destroy();
}
