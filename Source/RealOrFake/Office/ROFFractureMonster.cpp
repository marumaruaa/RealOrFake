#include "ROFFractureMonster.h"
#include "ROFThirdPersonCharacter.h"
#include "ROFFractureGameMode.h"
#include "AIController.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimSequence.h"
#include "Navigation/PathFollowingComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/SkeletalMesh.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "UObject/ConstructorHelpers.h"

AROFFractureMonster::AROFFractureMonster()
{
    PrimaryActorTick.bCanEverTick = true;
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
    AIControllerClass = AAIController::StaticClass();
    AttackDamage = 10;
    Strikes.SetNum(1);
    Strikes[0].Clip = ConstructorHelpers::FObjectFinder<UAnimSequence>(TEXT("/Game/RealOrFake/Combat/MM_ChargedAttack")).Object;
    Strikes[0].ContactStart = 1.04f;
    Strikes[0].ContactEnd = 1.29f;
    Strikes[0].Rate = 1.2f;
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
    if (!AI || !Target || Action != EROFCombatAction::Ready) return;
    const FVector Offset = Target->GetActorLocation() - GetActorLocation();
    if (Target->Health <= 0 || Offset.Size() > 1500 || !AI->LineOfSightTo(Target))
    {
        AI->StopMovement();
        return;
    }
    if (Offset.Size() > AttackReach)
    {
        if (AI->GetMoveStatus() == EPathFollowingStatus::Idle)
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
    SetLifeSpan(DeathClip ? FMath::Max(.25f,DeathClip->GetPlayLength()-.12f) : 1.f);
}
