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
    GetCharacterMovement()->bUseRVOAvoidance = true;
    GetCharacterMovement()->AvoidanceConsiderationRadius = 240.f;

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


void AROFFractureMonster::AssignPost(int32 Zone, int32 Seat)
{
    ZoneIndex = Zone;
    FormationSide = Seat==0 ? -1 : 1;
    Home = GetActorLocation();
    NextDecision = GetWorld()->GetTimeSeconds()+Seat*.11f;
    Strikes[0].Rate += Seat*.06f;
}

void AROFFractureMonster::WalkTo(AAIController& AI, FVector Goal)
{
    if (FVector::DistSquared2D(Goal,LastGoal)<FMath::Square(45.f) && AI.GetMoveStatus()==EPathFollowingStatus::Moving) return;
    LastGoal = Goal;
    AI.MoveToLocation(Goal,15.f,false,true,true,false,nullptr,false);
}

void AROFFractureMonster::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (Health<=0 || ZoneIndex==INDEX_NONE) return;
    auto* Mode = GetWorld()->GetAuthGameMode<AROFFractureGameMode>();
    if (!Mode) return;
    const float Now = GetWorld()->GetTimeSeconds();
    if (bWasAttacking && Action!=EROFCombatAction::Attack)
    {
        Mode->AttackEnded();
        NextPersonalAttack = Now+1.65f+.20f*FormationSide;
        bWasAttacking = false;
    }
    if (Action!=EROFCombatAction::Ready || Now<NextDecision) return;
    NextDecision = Now+.18f;
    auto* AI = Cast<AAIController>(GetController());
    auto* Player = Cast<AROFThirdPersonCharacter>(UGameplayStatics::GetPlayerPawn(this,0));
    if (!AI || !Player) return;
    const FVector Offset = Player->GetActorLocation()-GetActorLocation();
    const bool InRoom = Player->Health>0 && Mode->ZoneAt(Player->GetActorLocation())==ZoneIndex;
    const bool Visible = InRoom && Offset.SizeSquared()<FMath::Square(bEngaged?1550.f:1050.f) && AI->LineOfSightTo(Player);
    if (!Visible)
    {
        if (bEngaged && Now-LastSight<1.6f)
        {
            AI->StopMovement();
            return;
        }
        bEngaged = false;
        if (FVector::Dist2D(GetActorLocation(),Home)>40.f) WalkTo(*AI,Home);
        else if (AI->GetMoveStatus()!=EPathFollowingStatus::Idle) AI->StopMovement();
        return;
    }
    if (!bEngaged) NextPersonalAttack = Now+.25f+.12f*FormationSide;
    bEngaged = true;
    LastSight = Now;
    const bool CanClose = Now>=NextPersonalAttack && Mode->CanAttack();
    if (CanClose && Offset.Size()<AttackReach)
    {
        AI->StopMovement();
        Strike(Offset.GetSafeNormal2D(),AROFThirdPersonCharacter::StaticClass());
        bWasAttacking = Action==EROFCombatAction::Attack;
        return;
    }
    // Each member of a pair takes a different lane. Waiting guards leave the striking lane open.
    const FVector Flank = FVector(-.55f,FormationSide*.835f,0);
    const FVector Goal = Player->GetActorLocation()+Flank*(CanClose?90.f:260.f);
    if (FVector::Dist2D(GetActorLocation(),Goal)>30.f) WalkTo(*AI,Goal);
    else
    {
        AI->StopMovement();
        SetActorRotation(FMath::RInterpConstantTo(GetActorRotation(),Offset.GetSafeNormal2D().Rotation(),.18f,300.f));
    }
}

void AROFFractureMonster::OnDefeated()
{
    Super::OnDefeated();
    bEngaged = false;
    if (auto* Mode = GetWorld()->GetAuthGameMode<AROFFractureGameMode>())
    {
        if (bWasAttacking) Mode->AttackEnded();
        Mode->GuardDefeated(this);
    }
    SetLifeSpan(DeathClip ? FMath::Max(.25f,DeathClip->GetPlayLength()-.12f) : 1.f);
}
