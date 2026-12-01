#include "ROFCombatCharacter.h"
#include "Animation/AnimInstance.h"
#include "Animation/AnimSequence.h"
#include "Components/SkeletalMeshComponent.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "UObject/ConstructorHelpers.h"

AROFCombatCharacter::AROFCombatCharacter()
{
    static ConstructorHelpers::FObjectFinder<UAnimSequence> Clip(TEXT("/Game/Characters/Mannequins/Anims/Unarmed/Attack/MM_Attack_01"));
    AttackAnimation = Clip.Object;
}

void AROFCombatCharacter::Strike(FVector Direction, TSubclassOf<AROFCombatCharacter> TargetClass)
{
    const float Now = GetWorld()->GetTimeSeconds();
    if (Health <= 0 || Now < NextAttack) return;
    NextAttack = Now + AttackInterval;
    SetActorRotation(Direction.Rotation());
    if (auto* Anim = GetMesh()->GetAnimInstance(); Anim && AttackAnimation)
        Anim->PlaySlotAnimationAsDynamicMontage(AttackAnimation, TEXT("DefaultSlot"), .05f, .12f, 1.4f);

    const FVector Start = GetActorLocation();
    FHitResult Hit;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(ROFMelee), false, this);
    if (GetWorld()->SweepSingleByChannel(Hit, Start, Start + Direction * AttackReach, FQuat::Identity,
        ECC_Pawn, FCollisionShape::MakeSphere(22.f), Params) && Hit.GetActor() && Hit.GetActor()->IsA(TargetClass))
        UGameplayStatics::ApplyDamage(Hit.GetActor(), AttackDamage, GetController(), this, nullptr);
}

float AROFCombatCharacter::TakeDamage(float Amount, FDamageEvent const& Event, AController* InstigatorController, AActor* Source)
{
    if (Health <= 0 || Amount <= 0) return 0;
    const float Applied = FMath::Clamp(Super::TakeDamage(Amount, Event, InstigatorController, Source), 0.f, Health);
    if (Applied > 0)
    {
        Health -= Applied;
        LastHitTime = GetWorld()->GetTimeSeconds();
        if (Health <= 0) OnDefeated();
    }
    return Applied;
}

void AROFCombatCharacter::OnDefeated()
{
    GetCharacterMovement()->DisableMovement();
    SetActorEnableCollision(false);
}
